"""The Linux tunings of runtime/vk_linux_tune.c without a GPU: when Mesa's submit thread is turned on and when the
Steam Deck's GPU is held at amdgpu's peak power state. Where the system has the kernel's amdgpu_drm.h, the ioctl
layout written out in the file is checked against it at compile time.

Usage: python tests/linux_tune_test.py [--cc /path/to/clang]
"""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

src = Path(__file__).resolve().parents[1]
ap = argparse.ArgumentParser(description=__doc__)
ap.add_argument('--cc', default=os.environ.get('CC') or shutil.which('clang'))
args = ap.parse_args()
if not args.cc:
    ap.error('pass --cc with the project Clang executable')
if os.name == 'nt':
    print('SKIP: the tunings are for Linux')
    sys.exit(0)
out = src / 'build' / 'tests' / 'linux-tune'
out.mkdir(parents=True, exist_ok=True)

HARNESS = r'''
#include <stdio.h>
#include <string.h>
#include "vk_linux_tune.h"
static int failed;
#define CHECK(e) do { if (!(e)) { printf("FAIL line %d: %s\n", __LINE__, #e); failed++; } } while (0)
int main(void) {
    // Mesa's submit thread: RADV with 12 or more logical processors, unless the player says otherwise
    CHECK(vk_tune_submit_thread_decide(1, NULL, "auto", 16, NULL) == 1);   // the 5800X3D
    CHECK(vk_tune_submit_thread_decide(1, NULL, NULL, 12, NULL) == 1);
    CHECK(vk_tune_submit_thread_decide(1, NULL, "auto", 8, NULL) == 0);    // Steam Deck, Legion Go S
    CHECK(vk_tune_submit_thread_decide(1, NULL, "1", 8, NULL) == 1);
    CHECK(vk_tune_submit_thread_decide(1, NULL, "0", 16, NULL) == 0);
    CHECK(vk_tune_submit_thread_decide(1, "0", "1", 16, NULL) == 0);       // the player's Mesa variable wins
    CHECK(vk_tune_submit_thread_decide(0, NULL, "1", 16, NULL) == 0);      // not RADV
    // The GPU clock: the Deck's APU at auto level by default, by name anywhere on AMD, never off AMD
    CHECK(vk_tune_deck_apu("AMD Custom GPU 0405 (RADV VANGOGH)") && vk_tune_deck_apu("AMD Custom GPU 0932 (RADV VANGOGH)"));
    CHECK(!vk_tune_deck_apu("AMD Radeon RX 6600 XT (RADV NAVI23)") && !vk_tune_deck_apu(NULL));
    CHECK(vk_tune_gpu_clock_decide(1, 1, "auto", "auto", NULL) == VK_TUNE_PSTATE_PEAK);
    CHECK(vk_tune_gpu_clock_decide(1, 1, "auto", NULL, NULL) == VK_TUNE_PSTATE_PEAK);
    CHECK(vk_tune_gpu_clock_decide(1, 1, "manual", "auto", NULL) == VK_TUNE_PSTATE_NONE);   // chosen by SteamOS
    CHECK(vk_tune_gpu_clock_decide(1, 1, NULL, "auto", NULL) == VK_TUNE_PSTATE_NONE);       // unreadable
    CHECK(vk_tune_gpu_clock_decide(1, 1, "auto", "0", NULL) == VK_TUNE_PSTATE_NONE);
    CHECK(vk_tune_gpu_clock_decide(1, 0, "auto", "auto", NULL) == VK_TUNE_PSTATE_NONE);     // the RX 6600 XT
    CHECK(vk_tune_gpu_clock_decide(1, 0, "manual", "peak", NULL) == VK_TUNE_PSTATE_PEAK);
    CHECK(vk_tune_gpu_clock_decide(1, 0, NULL, "standard", NULL) == VK_TUNE_PSTATE_STANDARD);
    CHECK(vk_tune_gpu_clock_decide(0, 0, "auto", "peak", NULL) == VK_TUNE_PSTATE_NONE);     // not AMD
    CHECK(vk_tune_gpu_clock_decide(1, 1, "auto", "fast", NULL) == VK_TUNE_PSTATE_NONE);     // unknown value
    const char *why = NULL;
    vk_tune_gpu_clock_decide(1, 1, "auto", "auto", &why);
    CHECK(why && strstr(why, "Steam Deck"));
    if (!failed) printf("PASS\n");
    return failed != 0;
}
'''
(out / 'harness.c').write_text(HARNESS)
exe = out / 'harness'
flags = ['-O1', '-Wall', '-Werror', '-DVK_TUNE_NO_DEVICE', '-I', str(src / 'runtime')]
if Path('/usr/include/drm/amdgpu_drm.h').is_file():
    flags.append('-DVK_TUNE_LAYOUT_CHECK')
else:
    print('note: no /usr/include/drm/amdgpu_drm.h here, the ioctl layout is not compared')
r = subprocess.run([args.cc, *flags, str(out / 'harness.c'), str(src / 'runtime' / 'vk_linux_tune.c'), '-o', str(exe)],
                   capture_output=True, text=True)
if r.returncode:
    sys.exit(f'compile failed:\n{r.stderr[-4000:]}')
r = subprocess.run([str(exe)], capture_output=True, text=True)
print(r.stdout.strip())
sys.exit(r.returncode)
