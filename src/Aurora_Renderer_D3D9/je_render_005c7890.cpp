// Function: je_render_005c7890
// Address:  0x005c7890 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:57:05.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7890
/*
 * Notes:
 * MatrixStackTranslateLocal applies a local translation `(fX, fY, fZ)` to whichever D3DX matrix stack corresponds to the Aurora D3D9 renderer's currently active matrix mode (`g_nCurrentMatrixMode` at `0x75d3c8`).
 * 
 * Parameters and global state:
 * - `fX`, `fY`, `fZ` (`float`, `__cdecl` stack args at `[esp+0x4]`, `[esp+0x8]`, `[esp+0xC]`): translation offsets along the local X, Y, and Z axes.
 * - `g_nCurrentMatrixMode` (`uint32_t`, `0x75d3c8`): active matrix-stack selector (`0..3`).
 * - Global `ID3DXMatrixStack*` pointers:
 *   - `case 0`: `g_pWorldMatrixStack` (`0x76f614`)
 *   - `case 2`: `g_pViewMatrixStack` (`0x76f4fc`)
 *   - `case 1`: `g_pProjectionMatrixStack` (`0x76f71c`)
 *   - `case 3`: `g_pTextureMatrixStack` (`0x76f718`)
 * 
 * Algorithm and side effects:
 * - Performs an unsigned range check (`g_nCurrentMatrixMode <= 3`) and indexes the 4-entry direct jump table at `0x5c7910`.
 * - Each valid branch invokes the COM `__stdcall` method `ID3DXMatrixStack::TranslateLocal(fX, fY, fZ)` at vtable offset `+0x40` on the selected matrix stack, post-multiplying its top matrix by the translation matrix. Out-of-range mode values return immediately without side effects.
 * 
 * Compiler codegen notes:
 * - Ordering the cases as `0, 2, 1, 3` reproduces the exact jump-table layout and block order (`0x5c78a1`, `0x5c78bc`, `0x5c78d7`, `0x5c78f2`).
 * - Because the three `float` arguments are forwarded directly from the incoming stack frame without arithmetic, MSVC 7.1 transfers all three as 32-bit integers via `mov edx, DWORD PTR [esp+0xc]; push edx` without touching the x87 FPU stack.
 */

typedef unsigned int uint32_t;
typedef long HRESULT;

struct ID3DXMatrixStack {
    virtual HRESULT __stdcall QueryInterface(void* riid, void** ppv) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual HRESULT __stdcall Pop() = 0;
    virtual HRESULT __stdcall Push() = 0;
    virtual HRESULT __stdcall LoadIdentity() = 0;
    virtual HRESULT __stdcall LoadMatrix(const void* pM) = 0;
    virtual HRESULT __stdcall MultMatrix(const void* pM) = 0;
    virtual HRESULT __stdcall MultMatrixLocal(const void* pM) = 0;
    virtual HRESULT __stdcall RotateAxis(const void* pV, float fAngle) = 0;
    virtual HRESULT __stdcall RotateAxisLocal(const void* pV, float fAngle) = 0;
    virtual HRESULT __stdcall RotateYawPitchRoll(float fYaw, float fPitch, float fRoll) = 0;
    virtual HRESULT __stdcall RotateYawPitchRollLocal(float fYaw, float fPitch, float fRoll) = 0;
    virtual HRESULT __stdcall Scale(float x, float y, float z) = 0;
    virtual HRESULT __stdcall ScaleLocal(float x, float y, float z) = 0;
    virtual HRESULT __stdcall Translate(float x, float y, float z) = 0;
    virtual HRESULT __stdcall TranslateLocal(float x, float y, float z) = 0;
};

extern uint32_t g_nCurrentMatrixMode;
extern ID3DXMatrixStack* g_pWorldMatrixStack;
extern ID3DXMatrixStack* g_pViewMatrixStack;
extern ID3DXMatrixStack* g_pProjectionMatrixStack;
extern ID3DXMatrixStack* g_pTextureMatrixStack;

void __cdecl MatrixStackTranslateLocal(float fX, float fY, float fZ) {
    switch (g_nCurrentMatrixMode) {
    case 0:
        g_pWorldMatrixStack->TranslateLocal(fX, fY, fZ);
        break;
    case 2:
        g_pViewMatrixStack->TranslateLocal(fX, fY, fZ);
        break;
    case 1:
        g_pProjectionMatrixStack->TranslateLocal(fX, fY, fZ);
        break;
    case 3:
        g_pTextureMatrixStack->TranslateLocal(fX, fY, fZ);
        break;
    }
}
