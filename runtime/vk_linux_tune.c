// Two Linux tunings around the Vulkan device for AMD GPUs (vk_linux_tune.h), both added by this fork after
// measurements in LaküenRecomp (elkarbeenus/LakuenRecompBuilder), which took them from the Longshot and HeyListen
// forks of Hookshot. The code here is written for this runtime against the kernel's and Mesa's documented interfaces.
//
// Mesa's submit thread (MESA_VK_ENABLE_SUBMIT_THREAD): with it, RADV hands each vkQueueSubmit to a thread of its own,
// so the kernel submission leaves the thread that replays the game's commands. Mesa reads the variable while the
// device is created, so it is set only around vkCreateDevice and removed after. On by default from 12 logical
// processors (the 5800X3D this fork is made for has 16); below that, as on the Steam Deck's and the Legion Go S's 8,
// its wake-ups take a core the game's own threads need. A MESA_VK_ENABLE_SUBMIT_THREAD the player set wins.
//
// amdgpu's peak power state on the Steam Deck: the Deck's automatic clocks hold its GPU near 1040 of its 1600 MHz
// while the frame waits for the GPU. An amdgpu context on the device's render node may ask for a stable power state,
// as profilers do, with no privilege beyond the render node every user can open; the peak state holds 1300 MHz there
// (LaküenRecomp measured +19 to +46 % on the OLED, +8 to +20 % on the LCD, about 4 W more where the APU was below its
// 15 W cap). The file stays open until the process ends; the driver then frees the context and returns the level it
// found, after a crash too. Only on the Deck's own APU and only while its level is auto, so that a level the player or
// SteamOS chose stays. Elsewhere nothing is opened unless DKB_GPU_CLOCK asks for it.
#include "vk_linux_tune.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

int vk_tune_submit_thread_decide(int radv, const char *mesa_env, const char *setting, unsigned cpus, const char **why) {
    const char *w;
    int on = 0;
    if (!radv) w = "not RADV";
    else if (mesa_env) w = "MESA_VK_ENABLE_SUBMIT_THREAD set by the player";
    else if (setting && !strcmp(setting, "0")) w = "DKB_RADV_SUBMIT_THREAD=0";
    else if (setting && !strcmp(setting, "1")) w = "DKB_RADV_SUBMIT_THREAD=1", on = 1;
    else if (cpus < 12) w = "fewer than 12 logical processors (DKB_RADV_SUBMIT_THREAD=1 turns it on)";
    else w = "12 or more logical processors (DKB_RADV_SUBMIT_THREAD=0 turns it off)", on = 1;
    if (why) *why = w;
    return on;
}

int vk_tune_deck_apu(const char *name) {
    return name && (strstr(name, "Custom GPU 0405") || strstr(name, "Custom GPU 0932"));
}

int vk_tune_gpu_clock_decide(int amd, int deck_apu, const char *level, const char *setting, const char **why) {
    const char *w;
    int p = VK_TUNE_PSTATE_NONE;
    int is_auto = !setting || !*setting || !strcasecmp(setting, "auto");
    if (setting && (!strcmp(setting, "0") || !strcasecmp(setting, "off"))) w = "DKB_GPU_CLOCK=0";
    else if (!amd) w = "not an AMD GPU";
    else if (setting && !strcasecmp(setting, "peak")) w = "DKB_GPU_CLOCK=peak", p = VK_TUNE_PSTATE_PEAK;
    else if (setting && !strcasecmp(setting, "standard")) w = "DKB_GPU_CLOCK=standard", p = VK_TUNE_PSTATE_STANDARD;
    else if (!is_auto) w = "DKB_GPU_CLOCK is not auto, 0, peak or standard";
    else if (!deck_apu) w = "measured on the Steam Deck only (DKB_GPU_CLOCK=peak asks for it here)";
    else if (!level) w = "the GPU's power level could not be read";
    else if (strcmp(level, "auto")) w = "the GPU's power level was chosen by hand or by SteamOS: it stays";
    else w = "the default on the Steam Deck's APU (DKB_GPU_CLOCK=0 leaves the clocks to the driver)", p = VK_TUNE_PSTATE_PEAK;
    if (why) *why = w;
    return p;
}

#ifdef __linux__
#include <fcntl.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <unistd.h>


// The amdgpu context ioctl as the kernel's include/uapi/drm/amdgpu_drm.h defines it (union drm_amdgpu_ctx,
// DRM_IOCTL_AMDGPU_CTX), written out so the build needs neither libdrm nor the kernel's headers;
// tests/linux_tune_test.py compares the layout with the system's header where there is one.
struct tune_ctx_in {
    uint32_t op, flags, ctx_id;
    int32_t priority;
};
union tune_ctx_out {
    struct { uint32_t ctx_id, pad; } alloc;
    struct { uint64_t flags; uint32_t hangs, reset_status; } state;
    struct { uint32_t flags, pad; } pstate;
};
union tune_ctx {
    struct tune_ctx_in in;
    union tune_ctx_out out;
};
_Static_assert(sizeof(union tune_ctx) == 16, "union drm_amdgpu_ctx is 16 bytes");
#define TUNE_CTX_OP_ALLOC 1          // AMDGPU_CTX_OP_ALLOC_CTX
#define TUNE_CTX_OP_SET_PSTATE 6     // AMDGPU_CTX_OP_SET_STABLE_PSTATE
// DRM_IOWR(DRM_COMMAND_BASE + DRM_AMDGPU_CTX, union drm_amdgpu_ctx): DRM_IOCTL_BASE 'd', DRM_COMMAND_BASE 0x40,
// DRM_AMDGPU_CTX 0x02
#define TUNE_IOCTL_AMDGPU_CTX _IOWR('d', 0x40 + 0x02, union tune_ctx)

#ifdef VK_TUNE_LAYOUT_CHECK   // tests/linux_tune_test.py: the layout against the system's header
#include <drm/amdgpu_drm.h>
_Static_assert(sizeof(union drm_amdgpu_ctx) == sizeof(union tune_ctx), "size");
_Static_assert(DRM_IOCTL_AMDGPU_CTX == TUNE_IOCTL_AMDGPU_CTX, "ioctl number");
_Static_assert(AMDGPU_CTX_OP_ALLOC_CTX == TUNE_CTX_OP_ALLOC && AMDGPU_CTX_OP_SET_STABLE_PSTATE == TUNE_CTX_OP_SET_PSTATE, "ops");
_Static_assert(AMDGPU_CTX_STABLE_PSTATE_PEAK == VK_TUNE_PSTATE_PEAK && AMDGPU_CTX_STABLE_PSTATE_STANDARD == VK_TUNE_PSTATE_STANDARD, "states");
#endif
#endif

#if defined(__linux__) && !defined(VK_TUNE_NO_DEVICE)   // the device part; the tests build the decisions alone
#include "cfg.h"
#include "host.h"
#include "platform/platform.h"
#include "vk.h"   // vk_caps

static int submit_thread_set;   // MESA_VK_ENABLE_SUBMIT_THREAD set by vk_tune_before_device, removed after
static int clock_fd = -1;       // the render node holding the stable power state, open until the process ends

void vk_tune_before_device(void) {
    const char *why;
    if (!vk_caps.radv) return;
    if (vk_tune_submit_thread_decide(vk_caps.radv, getenv("MESA_VK_ENABLE_SUBMIT_THREAD"),
                                     cfg_get("DKB_RADV_SUBMIT_THREAD"), plat_cpu_count(), &why))
        submit_thread_set = setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0) == 0;
    rt_log("vk: RADV: Mesa submit thread %s: %s", submit_thread_set ? "on" : "left at Mesa's default", why);
}

static int read_first_line(const char *path, char *out, size_t n) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    int ok = fgets(out, (int)n, f) != NULL;
    fclose(f);
    out[ok ? strcspn(out, "\r\n") : 0] = 0;
    return ok;
}

// The render node of the device Vulkan picked: the AMD node whose PCI device id is the Vulkan device's. The Deck has
// a single GPU; on a PC with two AMD GPUs of one model the first node is taken.
static int find_render_node(unsigned device_id, char *node, size_t n, char *level, size_t ln, int *have_level) {
    *have_level = 0;
    for (int i = 128; i < 192; i++) {
        char path[96], value[32];
        snprintf(path, sizeof path, "/sys/class/drm/renderD%d/device/vendor", i);
        if (!read_first_line(path, value, sizeof value) || strcmp(value, "0x1002")) continue;
        snprintf(path, sizeof path, "/sys/class/drm/renderD%d/device/device", i);
        if (!read_first_line(path, value, sizeof value) || strtoul(value, NULL, 16) != device_id) continue;
        snprintf(node, n, "/dev/dri/renderD%d", i);
        snprintf(path, sizeof path, "/sys/class/drm/renderD%d/device/power_dpm_force_performance_level", i);
        *have_level = read_first_line(path, level, ln);
        return 1;
    }
    return 0;
}

void vk_tune_after_device(unsigned vendor, unsigned device_id, const char *name) {
    if (submit_thread_set) unsetenv("MESA_VK_ENABLE_SUBMIT_THREAD"), submit_thread_set = 0;

    const char *setting = cfg_get("DKB_GPU_CLOCK");
    int amd = vendor == 0x1002, deck = vk_tune_deck_apu(name);
    int is_auto = !setting || !*setting || !strcasecmp(setting, "auto");
    if (!amd || (is_auto && !deck) || clock_fd >= 0) return;   // elsewhere, unset: nothing read, nothing logged
    char node[48] = "", level[32] = "";
    int have_level = 0;
    if (!find_render_node(device_id, node, sizeof node, level, sizeof level, &have_level)) {
        rt_log("vk: GPU clock: no render node for device 0x%04x, clocks left to the driver", device_id);
        return;
    }
    const char *why;
    int pstate = vk_tune_gpu_clock_decide(amd, deck, have_level ? level : NULL, setting, &why);
    if (pstate == VK_TUNE_PSTATE_NONE) {
        rt_log("vk: GPU clock: the driver's own (%s)", why);
        return;
    }
    int fd = open(node, O_RDWR | O_CLOEXEC);
    if (fd < 0) {
        rt_log("vk: GPU clock: cannot open %s, clocks left to the driver", node);
        return;
    }
    union tune_ctx c;
    memset(&c, 0, sizeof c);
    c.in.op = TUNE_CTX_OP_ALLOC;
    if (ioctl(fd, TUNE_IOCTL_AMDGPU_CTX, &c)) {
        rt_log("vk: GPU clock: amdgpu refused a context on %s, clocks left to the driver", node);
        close(fd);
        return;
    }
    uint32_t ctx = c.out.alloc.ctx_id;
    memset(&c, 0, sizeof c);
    c.in.op = TUNE_CTX_OP_SET_PSTATE;
    c.in.ctx_id = ctx;
    c.in.flags = (uint32_t)pstate;
    if (ioctl(fd, TUNE_IOCTL_AMDGPU_CTX, &c)) {   // an older kernel (before 5.18) or another program holding a state
        rt_log("vk: GPU clock: amdgpu refused the %s power state, clocks left to the driver",
               pstate == VK_TUNE_PSTATE_PEAK ? "peak" : "standard");
        close(fd);
        return;
    }
    clock_fd = fd;   // kept open: closing it gives the level back
    rt_log("vk: GPU clock: amdgpu %s power state held while the game runs (%s)",
           pstate == VK_TUNE_PSTATE_PEAK ? "peak" : "standard", why);
}
#elif !defined(VK_TUNE_NO_DEVICE)
void vk_tune_before_device(void) {}
void vk_tune_after_device(unsigned vendor, unsigned device_id, const char *name) { (void)vendor, (void)device_id, (void)name; }
#endif
