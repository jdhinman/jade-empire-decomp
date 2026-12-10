// Function: je_render_005c79b0
// Address:  0x005c79b0 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:04:02.267Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c79b0
/*
 * Notes:
 * Subsystem & Role:
 * `ScaleCurrentMatrix` (0x005c79b0, 200 bytes) is a cdecl Direct3D 9 transform-stack wrapper in `Aurora_Renderer_D3D9.cpp` (called by scene and model rendering routines at 0x005cfda0, 0x005d05f0, 0x005daed0, 0x005fa100, 0x005fb1b0, and 0x005fb320). It mirrors OpenGL `glScalef` semantics by multiplying a non-identity 3D scale onto whichever `ID3DXMatrixStack` is currently active.
 * 
 * Parameters & Key Globals:
 * - `fScaleX` (`float`, `[esp+0x4]`): X-axis scale factor.
 * - `fScaleY` (`float`, `[esp+0x8]`): Y-axis scale factor.
 * - `fScaleZ` (`float`, `[esp+0xc]`): Z-axis scale factor.
 * - `g_nMatrixMode` (`uint32_t`, 0x0075d3c8): Active matrix stack selector (`0..3`).
 * - Global `ID3DXMatrixStack*` pointers (COM vtable `+0x38` / slot 14 = `__stdcall ScaleLocal(float, float, float)`):
 *   - `case 2`: `g_pModelViewMatrixStack` (0x0076f4fc)
 *   - `case 1`: `g_pProjectionMatrixStack` (0x0076f71c)
 *   - `case 3`: `g_pTextureMatrixStack` (0x0076f718)
 *   - `case 0`: `g_pWorldMatrixStack` (0x0076f614)
 * 
 * Algorithm & Side Effects:
 * 1. Fast-paths out immediately if `fScaleX == 1.0f && fScaleY == 1.0f && fScaleZ == 1.0f`, avoiding unnecessary matrix multiplication.
 * 2. Otherwise dispatches on `g_nMatrixMode` via a 4-entry dense jump table (0x005c7a68) and invokes `ScaleLocal(fScaleX, fScaleY, fScaleZ)` on the selected `ID3DXMatrixStack`.
 * 3. Modes outside `0..3` are ignored (`ja` directly to `ret`).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Because IEEE-754 comparisons use `fucompp` / `fnstsw ax` / `test ah, 0x44`, NaN scale arguments evaluate `!= 1.0f` as true (`jp`) and enter the switch, while exact `(1.0f, 1.0f, 1.0f)` exits cleanly via `jnp`.
 * - Ordering the `switch` cases as `2, 1, 3, 0` reproduces the exact basic-block layout and jump-table entries in `Aurora_Renderer_D3D9.cpp`, with each COM `__stdcall` vcall followed by an inline `ret` (`66/66` instructions, `stack_delta = 0`).
 */

class ID3DXMatrixStack {
public:
    virtual void __stdcall Slot00(); virtual void __stdcall Slot01();
    virtual void __stdcall Slot02(); virtual void __stdcall Slot03();
    virtual void __stdcall Slot04(); virtual void __stdcall Slot05();
    virtual void __stdcall Slot06(); virtual void __stdcall Slot07();
    virtual void __stdcall Slot08(); virtual void __stdcall Slot09();
    virtual void __stdcall Slot10(); virtual void __stdcall Slot11();
    virtual void __stdcall Slot12(); virtual void __stdcall Slot13();
    virtual int32_t __stdcall ScaleLocal(float fScaleX, float fScaleY, float fScaleZ);
};

extern uint32_t g_nMatrixMode;
extern ID3DXMatrixStack* g_pWorldMatrixStack;
extern ID3DXMatrixStack* g_pProjectionMatrixStack;
extern ID3DXMatrixStack* g_pModelViewMatrixStack;
extern ID3DXMatrixStack* g_pTextureMatrixStack;

void ScaleCurrentMatrix(float fScaleX, float fScaleY, float fScaleZ) {
    if (fScaleX != 1.0f || fScaleY != 1.0f || fScaleZ != 1.0f) {
        switch (g_nMatrixMode) {
        case 2:
            g_pModelViewMatrixStack->ScaleLocal(fScaleX, fScaleY, fScaleZ);
            break;
        case 1:
            g_pProjectionMatrixStack->ScaleLocal(fScaleX, fScaleY, fScaleZ);
            break;
        case 3:
            g_pTextureMatrixStack->ScaleLocal(fScaleX, fScaleY, fScaleZ);
            break;
        case 0:
            g_pWorldMatrixStack->ScaleLocal(fScaleX, fScaleY, fScaleZ);
            break;
        }
    }
}
