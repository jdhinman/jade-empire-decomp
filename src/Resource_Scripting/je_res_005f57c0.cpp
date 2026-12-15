// Function: je_res_005f57c0
// Address:  0x005f57c0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:50:52.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f57c0
/*
 * Notes:
 * Role & Subsystem:
 * SetPixelShaderColorConstant (VA 0x005f57c0, 55 bytes, called from rendering routine at VA 0x005f8960) is a Direct3D 9 pixel shader constant upload helper. It combines a 3-component float vector (RGB color or 3D vector) and a scalar float (alpha / W component) into a 4-float constant buffer and uploads it to pixel shader constant register c0 on the active Direct3D device.
 * 
 * Parameters & Globals:
 * - __cdecl free function taking two parameters: const Vector3* pColor (esp+0x4) and float fAlpha (esp+0x8).
 * - Global g_pD3DDevice (VA 0x0076f4f8): pointer to the active IDirect3DDevice9 COM interface.
 * - Helper PackVector3WithScalar (VA 0x005c2a60): __cdecl function taking (const Vector3* pVec, const float* pScalar), which copies the three Vector3 floats and the scalar float into a static 4-float staging buffer at VA 0x0076f374 and returns a const float* pointer to that buffer.
 * 
 * Algorithm & Side Effects:
 * 1. Copies the by-value float parameter fAlpha into a local float variable fTemp so its address can be passed to PackVector3WithScalar.
 * 2. Calls PackVector3WithScalar(pColor, &fTemp) to stage the 4-component constant (x, y, z, w) in the static staging buffer.
 * 3. Invokes IDirect3DDevice9::SetPixelShaderConstantF (COM vtable slot 109, offset +0x1b4) on g_pD3DDevice with StartRegister = 0, pConstantData = returned buffer pointer, and Vector4fCount = 1.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) coalesces the local float fTemp directly into the incoming fAlpha parameter slot ([esp+0xc] after push esi), producing the load/store of eax back into [esp+0xc]. Because SetPixelShaderConstantF is __stdcall, the compiler pushes Vector4fCount (1) first, evaluates PackVector3WithScalar(pColor, &fTemp) and cleans its 2 __cdecl arguments with add esp, 8, then pushes the returned pointer, StartRegister (0), and the reloaded g_pD3DDevice pointer before dispatching through [esi+0x1b4].
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual long __stdcall Slot000() = 0;
    virtual long __stdcall Slot001() = 0;
    virtual long __stdcall Slot002() = 0;
    virtual long __stdcall Slot003() = 0;
    virtual long __stdcall Slot004() = 0;
    virtual long __stdcall Slot005() = 0;
    virtual long __stdcall Slot006() = 0;
    virtual long __stdcall Slot007() = 0;
    virtual long __stdcall Slot008() = 0;
    virtual long __stdcall Slot009() = 0;
    virtual long __stdcall Slot010() = 0;
    virtual long __stdcall Slot011() = 0;
    virtual long __stdcall Slot012() = 0;
    virtual long __stdcall Slot013() = 0;
    virtual long __stdcall Slot014() = 0;
    virtual long __stdcall Slot015() = 0;
    virtual long __stdcall Slot016() = 0;
    virtual long __stdcall Slot017() = 0;
    virtual long __stdcall Slot018() = 0;
    virtual long __stdcall Slot019() = 0;
    virtual long __stdcall Slot020() = 0;
    virtual long __stdcall Slot021() = 0;
    virtual long __stdcall Slot022() = 0;
    virtual long __stdcall Slot023() = 0;
    virtual long __stdcall Slot024() = 0;
    virtual long __stdcall Slot025() = 0;
    virtual long __stdcall Slot026() = 0;
    virtual long __stdcall Slot027() = 0;
    virtual long __stdcall Slot028() = 0;
    virtual long __stdcall Slot029() = 0;
    virtual long __stdcall Slot030() = 0;
    virtual long __stdcall Slot031() = 0;
    virtual long __stdcall Slot032() = 0;
    virtual long __stdcall Slot033() = 0;
    virtual long __stdcall Slot034() = 0;
    virtual long __stdcall Slot035() = 0;
    virtual long __stdcall Slot036() = 0;
    virtual long __stdcall Slot037() = 0;
    virtual long __stdcall Slot038() = 0;
    virtual long __stdcall Slot039() = 0;
    virtual long __stdcall Slot040() = 0;
    virtual long __stdcall Slot041() = 0;
    virtual long __stdcall Slot042() = 0;
    virtual long __stdcall Slot043() = 0;
    virtual long __stdcall Slot044() = 0;
    virtual long __stdcall Slot045() = 0;
    virtual long __stdcall Slot046() = 0;
    virtual long __stdcall Slot047() = 0;
    virtual long __stdcall Slot048() = 0;
    virtual long __stdcall Slot049() = 0;
    virtual long __stdcall Slot050() = 0;
    virtual long __stdcall Slot051() = 0;
    virtual long __stdcall Slot052() = 0;
    virtual long __stdcall Slot053() = 0;
    virtual long __stdcall Slot054() = 0;
    virtual long __stdcall Slot055() = 0;
    virtual long __stdcall Slot056() = 0;
    virtual long __stdcall Slot057() = 0;
    virtual long __stdcall Slot058() = 0;
    virtual long __stdcall Slot059() = 0;
    virtual long __stdcall Slot060() = 0;
    virtual long __stdcall Slot061() = 0;
    virtual long __stdcall Slot062() = 0;
    virtual long __stdcall Slot063() = 0;
    virtual long __stdcall Slot064() = 0;
    virtual long __stdcall Slot065() = 0;
    virtual long __stdcall Slot066() = 0;
    virtual long __stdcall Slot067() = 0;
    virtual long __stdcall Slot068() = 0;
    virtual long __stdcall Slot069() = 0;
    virtual long __stdcall Slot070() = 0;
    virtual long __stdcall Slot071() = 0;
    virtual long __stdcall Slot072() = 0;
    virtual long __stdcall Slot073() = 0;
    virtual long __stdcall Slot074() = 0;
    virtual long __stdcall Slot075() = 0;
    virtual long __stdcall Slot076() = 0;
    virtual long __stdcall Slot077() = 0;
    virtual long __stdcall Slot078() = 0;
    virtual long __stdcall Slot079() = 0;
    virtual long __stdcall Slot080() = 0;
    virtual long __stdcall Slot081() = 0;
    virtual long __stdcall Slot082() = 0;
    virtual long __stdcall Slot083() = 0;
    virtual long __stdcall Slot084() = 0;
    virtual long __stdcall Slot085() = 0;
    virtual long __stdcall Slot086() = 0;
    virtual long __stdcall Slot087() = 0;
    virtual long __stdcall Slot088() = 0;
    virtual long __stdcall Slot089() = 0;
    virtual long __stdcall Slot090() = 0;
    virtual long __stdcall Slot091() = 0;
    virtual long __stdcall Slot092() = 0;
    virtual long __stdcall Slot093() = 0;
    virtual long __stdcall Slot094() = 0;
    virtual long __stdcall Slot095() = 0;
    virtual long __stdcall Slot096() = 0;
    virtual long __stdcall Slot097() = 0;
    virtual long __stdcall Slot098() = 0;
    virtual long __stdcall Slot099() = 0;
    virtual long __stdcall Slot100() = 0;
    virtual long __stdcall Slot101() = 0;
    virtual long __stdcall Slot102() = 0;
    virtual long __stdcall Slot103() = 0;
    virtual long __stdcall Slot104() = 0;
    virtual long __stdcall Slot105() = 0;
    virtual long __stdcall Slot106() = 0;
    virtual long __stdcall Slot107() = 0;
    virtual long __stdcall Slot108() = 0;
    virtual long __stdcall SetPixelShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) = 0;
};

extern IDirect3DDevice9* g_pD3DDevice;
extern const float* PackVector3WithScalar(const Vector3* pVec, const float* pScalar);

void SetPixelShaderColorConstant(const Vector3* pColor, float fAlpha) {
    float fTemp = fAlpha;
    g_pD3DDevice->SetPixelShaderConstantF(0, PackVector3WithScalar(pColor, &fTemp), 1);
}
