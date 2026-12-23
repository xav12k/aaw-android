# Changelog

## v0.2.1 (Action Arcade Wrestling)
- Mali phones: shaders no longer ask for clip / cull distances and wireframe where the GPU has none. A Mali-G720 driver crashed at the first picture of our Fire Pro app, which uses the same graphics layer.

## v0.2.0 (Action Arcade Wrestling)
- Updates: the launcher looks for a newer GitHub release at each start and shows a pop-up with what's new, "Update now" and "Later" (`Updater.java`). It checks the size, SHA-256, package name and signing key before Android's installer opens. After an update the first start shows what's new.
- 540p starts: the game refuses screens smaller than its limit ("The current resolution is too low to run this game"), so 540p now lowers only the 3D picture; menus stay sharp.
- Speed: the game's threads stay on the fast cores, the system gets clock hints for each frame, and Adreno GPUs are kept out of their slow state (`android_perf.c`, `gpu_boost.c`, from BelmanteGu's USF4 port, used with permission).
- Mali, PowerVR and Exynos phones: features the GPU lacks no longer end the game, and PC textures (BC1-BC7) are converted to ETC2 / EAC where the GPU has no BC formats (`gfx/dxvk/hp_bcemu.cpp`). Not tested on such a phone yet.
- New installs start with 60 FPS; phones with fewer than 4 fast cores or up to 6 GB of memory start with 540p and the low preset.
- Releases (`v…`) are signed with one permanent key, so updates install over the old version. `build-N` test builds still use a throw-away key.

## v0.1.1 (Clean-Room Lazy JIT — `PUSHF`/`POPF` + Runtime Hardening)
- **JIT `PUSHF` (`0x66 0x9C`, `mnemonic_id=642`) & `POPF` (`0x66 0x9D`) support (`jit/src/lower.rs`, #1):** Implemented 16-bit operand-size flag stack push/pop including Trap Flag (`TF=0x100`) single-step handling matching `POPFQ`, fixing the immediate `se64_jit_unsupported_stop (mnemonic_id=642)` startup crash inside `Disrupt_b64.dll` `DllMain` on alternate retail PC builds.
- **UCRT `_aligned_realloc(p, 0, align)` stack fix (`runtime/src/ue5_compat.c`):** Fixed a double `RET` stack-pop bug when `_aligned_realloc` is invoked with `size == 0`.

## v0.1.0 (Initial Release — Clean-Room Lazy JIT + Self-Build AOT)
- Initial clean-room Android ARM64 port of **Watch_Dogs** (PC Win64, Disrupt Engine, DirectX 11), hardware-verified on Samsung Galaxy Tab S8 Ultra (`SM-X900`, Snapdragon 8 Gen 1 / Adreno 730, Android 16) through Ubisoft intro, Title Screen, 3D Main Menu, New Game, opening cinematics, real-time 3D May Stadium gameplay (`Shoot Maurice.`), save-and-Continue reload, and clean restart without Force-Stop.
- Clean-room DXBC SM5.0 shader reflection (`runtime/src/d3d_reflect.c`: `D3DReflect`, `ID3D11ShaderReflection`, `ConstantBuffer`, `Variable`, `Type`, `RD11` stride offsets, HLSL basic type fallback) enabling all 4,600+ Disrupt vertex/pixel/compute shaders to bind constant buffers, SRVs, UAVs, and samplers cleanly.
- Architectural x86-64 `POPFQ` Trap Flag (`TF=0x100`) single-step SEH support + Windows x64 `__C_specific_handler` scope-table dispatcher (`eh64.c`) + relocatable 32-byte synthetic PE stubs with lexicographically sorted Export Directory for clean-room runtime initialization of `Disrupt_b64.dll`.
- MSVC 2010 ABI compatibility: `MSVCP100.dll` `basic_streambuf` `+8`-byte `_Mylock` layout (`ue5_compat.c`) + full `MSVCR100.dll` case-insensitive string/wide-string comparison, conversion, and formatting suite (`_stricmp`, `_strnicmp`, `_wcsicmp`, `_wcsnicmp`, `_strtol_l`, `sscanf`, `_itoa`, `_msize`, etc.).
- Clean-room offline Ubisoft Connect (`uplay_r1_loader64.dll`) layer (`runtime/src/uplay_r1.c`) with ABI-exact `void**` `UPLAY_SAVE_Read`/`UPLAY_SAVE_Write` and 32-bit `UPLAY_SAVE_Handle`, writing and reloading real Disrupt `FCbn` saves in `Android/media/com.aaw.volvisionmods/saves/`.
- Mobile DXGI adapter identity normalization (`gfx/hp_d3d11.cpp`) for `systemdetection64.dll` so non-PC mobile Vulkan vendors (Adreno/Mali/PowerVR/Xclipse) register cleanly on New Game telemetry without triggering NVIDIA NVAPI paths.
- DXVK-Native 1.9.2b D3D11 → Vulkan with hardware `robustBufferAccess`/`robustness2`, full render-pass barriers & store ops (`HP_DXVK_RP_OPT=0`, `HP_DXVK_TBDR_OPT=0`, `HP_DXVK_NO_INVPOS=0`), `d3d11.floatControls = False`, and `Auto` Vulkan driver selection (bundled Mesa Turnip on Adreno 6xx, System Vulkan on Adreno 7xx/8xx & Mali, plus Custom `.zip`/`.so` import).
- Bilingual English + German Android launcher (`com.aaw.volvisionmods`), SAF Folder + ZIP/ZIP64 + SD-card importer, `GamerProfile.xml` preset/resolution seeding, Watch_Dogs touch gamepad with dedicated right analog stick + gamepad auto-hide, first-boot JIT compilation overlay, 1-Tap Copy Log + Export Log for GitHub, ARMv8.0-A baseline (`-march=armv8-a -moutline-atomics`), 16-KiB ELF alignment, and v2+v3 APK signing.
