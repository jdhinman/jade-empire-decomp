// Function: je_crt_006dfe90
// Address:  0x006dfe90 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:34.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfe90
/*
 * Notes:
 * InitDefaultRenderDevice (0x006dfe90, 11 B) is a CRT dynamic initializer stub that initializes a global pointer from an engine factory/getter call at process startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table and invoked by `_initterm` before `WinMain`. Calls the zero-argument helper at 0x005d8990 and stores its returned 32-bit pointer/handle into the global variable at 0x0079bb88.
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Writes global `g_pDefaultRenderDevice` at VA 0x0079bb88.
 * 
 * Algorithm & Side Effects:
 * 1. Calls 0x005d8990 (`GetDefaultRenderDevice`).
 * 2. Stores `eax` directly into `[0x0079bb88]`.
 * 3. Returns to `_initterm`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a 3-instruction dynamic initializer thunk (`call`, `mov [addr], eax`, `ret`) with zero stack usage and no `atexit` registration since the initialized object is a plain scalar/pointer.
 */

extern "C" void* GetDefaultRenderDevice();
void* g_pDefaultRenderDevice;

void InitDefaultRenderDevice() {
    g_pDefaultRenderDevice = GetDefaultRenderDevice();
}
