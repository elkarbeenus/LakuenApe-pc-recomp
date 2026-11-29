// Two Linux tunings around the Vulkan device, for AMD GPUs (vk_linux_tune.c): Mesa's submit thread on RADV for PCs
// with many processors, and amdgpu's peak power state on the Steam Deck. The decisions are pure functions, so
// tests/linux_tune_test.py checks them without a GPU.
#pragma once

// DKB_RADV_SUBMIT_THREAD (auto, 0 or 1) and the facts it depends on: whether the device runs on RADV, the player's own
// MESA_VK_ENABLE_SUBMIT_THREAD (NULL: unset) and the logical processors. Returns 1 when Mesa's submit thread is to be
// turned on for vkCreateDevice; why (optional) gets the reason for the log.
int vk_tune_submit_thread_decide(int radv, const char *mesa_env, const char *setting, unsigned cpus, const char **why);

// amdgpu's stable power states (the kernel's AMDGPU_CTX_STABLE_PSTATE_*)
enum { VK_TUNE_PSTATE_NONE = 0, VK_TUNE_PSTATE_STANDARD = 1, VK_TUNE_PSTATE_PEAK = 4 };

// DKB_GPU_CLOCK (auto, 0, peak or standard) and the facts it depends on: an AMD GPU, the Steam Deck's own APU (by the
// Vulkan device name), the device's power_dpm_force_performance_level (NULL: not readable). Returns the state to ask
// for; why (optional) gets the reason for the log.
int vk_tune_gpu_clock_decide(int amd, int deck_apu, const char *level, const char *setting, const char **why);

// The Steam Deck's APU by its Vulkan device name: LCD (Custom GPU 0405) or OLED (Custom GPU 0932).
int vk_tune_deck_apu(const char *device_name);

// Called by vk_device.c around vkCreateDevice, after with the chosen device's PCI vendor and device id and its name.
// Both do nothing outside Linux.
void vk_tune_before_device(void);
void vk_tune_after_device(unsigned vendor, unsigned device_id, const char *name);
