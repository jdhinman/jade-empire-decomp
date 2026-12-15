// Function: je_render_0063e660
// Address:  0x0063e660 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:46:41.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e660
/*
 * Notes:
 * SetAmbientLightShaderConstant(float fR, float fG, float fB, float fA) (0x0063e660, 63 B) uploads a four-component floating-point vector to Direct3D 9 vertex shader constant register c94 (0x5E) in the Aurora D3D9 rendering subsystem.
 * 
 * Parameters & Globals:
 * - `fR`, `fG`, `fB`, `fA` (`[esp+0x4]..[esp+0x10]` before frame allocation; `__stdcall` or `__thiscall` ignoring ECX, `ret 0x10`): Four 32-bit IEEE 754 float components copied into a local `float aConstant[4]` stack buffer.
 * - `g_pD3DDevice` (0x76f4f8): Global `IDirect3DDevice9*` COM interface pointer.
 * - `IDirect3DDevice9::SetVertexShaderConstantF` (COM vtable offset `+0x178`, slot 94): Called via `__stdcall` with `(g_pD3DDevice, 0x5E, aConstant, 1)`.
 * 
 * Algorithm & Side Effects:
 * - Allocates a 16-byte stack array (`sub esp, 0x10`), stores the four float arguments into `aConstant[0..3]`, and passes the array pointer to `g_pD3DDevice->SetVertexShaderConstantF(0x5E, aConstant, 1)`.
 * - No null check is performed on `g_pD3DDevice`; callers (render passes in 0x5c8740..0x5e5800) assume an active D3D9 device.
 * 
 * Compiler Codegen:
 * - Because the floats are merely copied without arithmetic, MSVC 7.1 `/O2 /Oy` copies them through integer registers (`eax`, `ecx`, `edx`) instead of the x87 FPU.
 * - Interleaves stores to `aConstant[1]` (`[esp+0x10]` after 3 pushes) and `aConstant[3]` (`[esp+0x14]` after 2 pushes) with the COM call argument pushes (`push 1; push &aConstant; push 0x5e; push g_pD3DDevice; call [ecx+0x178]`), releasing the 16-byte local frame before `ret 0x10`.
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual long __stdcall V00(); virtual long __stdcall V01(); virtual long __stdcall V02(); virtual long __stdcall V03();
    virtual long __stdcall V04(); virtual long __stdcall V05(); virtual long __stdcall V06(); virtual long __stdcall V07();
    virtual long __stdcall V08(); virtual long __stdcall V09(); virtual long __stdcall V10(); virtual long __stdcall V11();
    virtual long __stdcall V12(); virtual long __stdcall V13(); virtual long __stdcall V14(); virtual long __stdcall V15();
    virtual long __stdcall V16(); virtual long __stdcall V17(); virtual long __stdcall V18(); virtual long __stdcall V19();
    virtual long __stdcall V20(); virtual long __stdcall V21(); virtual long __stdcall V22(); virtual long __stdcall V23();
    virtual long __stdcall V24(); virtual long __stdcall V25(); virtual long __stdcall V26(); virtual long __stdcall V27();
    virtual long __stdcall V28(); virtual long __stdcall V29(); virtual long __stdcall V30(); virtual long __stdcall V31();
    virtual long __stdcall V32(); virtual long __stdcall V33(); virtual long __stdcall V34(); virtual long __stdcall V35();
    virtual long __stdcall V36(); virtual long __stdcall V37(); virtual long __stdcall V38(); virtual long __stdcall V39();
    virtual long __stdcall V40(); virtual long __stdcall V41(); virtual long __stdcall V42(); virtual long __stdcall V43();
    virtual long __stdcall V44(); virtual long __stdcall V45(); virtual long __stdcall V46(); virtual long __stdcall V47();
    virtual long __stdcall V48(); virtual long __stdcall V49(); virtual long __stdcall V50(); virtual long __stdcall V51();
    virtual long __stdcall V52(); virtual long __stdcall V53(); virtual long __stdcall V54(); virtual long __stdcall V55();
    virtual long __stdcall V56(); virtual long __stdcall V57(); virtual long __stdcall V58(); virtual long __stdcall V59();
    virtual long __stdcall V60(); virtual long __stdcall V61(); virtual long __stdcall V62(); virtual long __stdcall V63();
    virtual long __stdcall V64(); virtual long __stdcall V65(); virtual long __stdcall V66(); virtual long __stdcall V67();
    virtual long __stdcall V68(); virtual long __stdcall V69(); virtual long __stdcall V70(); virtual long __stdcall V71();
    virtual long __stdcall V72(); virtual long __stdcall V73(); virtual long __stdcall V74(); virtual long __stdcall V75();
    virtual long __stdcall V76(); virtual long __stdcall V77(); virtual long __stdcall V78(); virtual long __stdcall V79();
    virtual long __stdcall V80(); virtual long __stdcall V81(); virtual long __stdcall V82(); virtual long __stdcall V83();
    virtual long __stdcall V84(); virtual long __stdcall V85(); virtual long __stdcall V86(); virtual long __stdcall V87();
    virtual long __stdcall V88(); virtual long __stdcall V89(); virtual long __stdcall V90(); virtual long __stdcall V91();
    virtual long __stdcall V92(); virtual long __stdcall V93();
    virtual long __stdcall SetVertexShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount);
};

extern IDirect3DDevice9* g_pD3DDevice;

void __stdcall SetAmbientLightShaderConstant(float fR, float fG, float fB, float fA) {
    float aConstant[4];
    aConstant[0] = fR;
    aConstant[1] = fG;
    aConstant[2] = fB;
    aConstant[3] = fA;
    g_pD3DDevice->SetVertexShaderConstantF(0x5E, aConstant, 1);
}
