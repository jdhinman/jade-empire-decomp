// Function: je_render_005e51a0
// Address:  0x005e51a0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:00:21.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e51a0
/*
 * Notes:
 * SetVertexShaderConstant4f (0x005e51a0, 65 bytes, Aurora_Renderer_D3D9.cpp) is a convenience wrapper in the Direct3D 9 renderer that uploads a single 4-component float vector to a vertex shader constant register.
 * 
 * Signature & ABI:
 * - __cdecl free function taking 5 stack arguments (`uint32_t nStartRegister, float x, float y, float z, float w`) and returning void (HRESULT from the D3D9 call is left in EAX and discarded).
 * - Allocates a 16-byte stack frame (`sub esp, 0x10`) for a local `float aValues[4]` buffer.
 * 
 * Key globals & virtual calls:
 * - g_pD3DDevice (0x0076f4f8): global `IDirect3DDevice9*` pointer.
 * - IDirect3DDevice9 vtable+0x178 (slot 94): `IDirect3DDevice9::SetVertexShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount)` (__stdcall).
 * 
 * Algorithm & side effects:
 * 1. Copies the four scalar float arguments `x`, `y`, `z`, `w` into the 16-byte stack array `aValues[0..3]`.
 * 2. Invokes `g_pD3DDevice->SetVertexShaderConstantF(nStartRegister, aValues, 1)` to upload 1 Vector4f constant starting at `nStartRegister`.
 * 3. Releases the 16-byte stack frame (`add esp, 0x10`) and returns.
 * 
 * Codegen notes:
 * Because no FPU arithmetic is performed on the float parameters, MSVC 7.1 (/O2 /Oy) transfers all four floats into `aValues` using 32-bit integer `mov` instructions interleaved with the __stdcall argument pushes (`push 1`, `push &aValues[0]`, `push nStartRegister`, `push g_pD3DDevice`).
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual int32_t __stdcall VFunc00();
    virtual int32_t __stdcall VFunc01();
    virtual int32_t __stdcall VFunc02();
    virtual int32_t __stdcall VFunc03();
    virtual int32_t __stdcall VFunc04();
    virtual int32_t __stdcall VFunc05();
    virtual int32_t __stdcall VFunc06();
    virtual int32_t __stdcall VFunc07();
    virtual int32_t __stdcall VFunc08();
    virtual int32_t __stdcall VFunc09();
    virtual int32_t __stdcall VFunc10();
    virtual int32_t __stdcall VFunc11();
    virtual int32_t __stdcall VFunc12();
    virtual int32_t __stdcall VFunc13();
    virtual int32_t __stdcall VFunc14();
    virtual int32_t __stdcall VFunc15();
    virtual int32_t __stdcall VFunc16();
    virtual int32_t __stdcall VFunc17();
    virtual int32_t __stdcall VFunc18();
    virtual int32_t __stdcall VFunc19();
    virtual int32_t __stdcall VFunc20();
    virtual int32_t __stdcall VFunc21();
    virtual int32_t __stdcall VFunc22();
    virtual int32_t __stdcall VFunc23();
    virtual int32_t __stdcall VFunc24();
    virtual int32_t __stdcall VFunc25();
    virtual int32_t __stdcall VFunc26();
    virtual int32_t __stdcall VFunc27();
    virtual int32_t __stdcall VFunc28();
    virtual int32_t __stdcall VFunc29();
    virtual int32_t __stdcall VFunc30();
    virtual int32_t __stdcall VFunc31();
    virtual int32_t __stdcall VFunc32();
    virtual int32_t __stdcall VFunc33();
    virtual int32_t __stdcall VFunc34();
    virtual int32_t __stdcall VFunc35();
    virtual int32_t __stdcall VFunc36();
    virtual int32_t __stdcall VFunc37();
    virtual int32_t __stdcall VFunc38();
    virtual int32_t __stdcall VFunc39();
    virtual int32_t __stdcall VFunc40();
    virtual int32_t __stdcall VFunc41();
    virtual int32_t __stdcall VFunc42();
    virtual int32_t __stdcall VFunc43();
    virtual int32_t __stdcall VFunc44();
    virtual int32_t __stdcall VFunc45();
    virtual int32_t __stdcall VFunc46();
    virtual int32_t __stdcall VFunc47();
    virtual int32_t __stdcall VFunc48();
    virtual int32_t __stdcall VFunc49();
    virtual int32_t __stdcall VFunc50();
    virtual int32_t __stdcall VFunc51();
    virtual int32_t __stdcall VFunc52();
    virtual int32_t __stdcall VFunc53();
    virtual int32_t __stdcall VFunc54();
    virtual int32_t __stdcall VFunc55();
    virtual int32_t __stdcall VFunc56();
    virtual int32_t __stdcall VFunc57();
    virtual int32_t __stdcall VFunc58();
    virtual int32_t __stdcall VFunc59();
    virtual int32_t __stdcall VFunc60();
    virtual int32_t __stdcall VFunc61();
    virtual int32_t __stdcall VFunc62();
    virtual int32_t __stdcall VFunc63();
    virtual int32_t __stdcall VFunc64();
    virtual int32_t __stdcall VFunc65();
    virtual int32_t __stdcall VFunc66();
    virtual int32_t __stdcall VFunc67();
    virtual int32_t __stdcall VFunc68();
    virtual int32_t __stdcall VFunc69();
    virtual int32_t __stdcall VFunc70();
    virtual int32_t __stdcall VFunc71();
    virtual int32_t __stdcall VFunc72();
    virtual int32_t __stdcall VFunc73();
    virtual int32_t __stdcall VFunc74();
    virtual int32_t __stdcall VFunc75();
    virtual int32_t __stdcall VFunc76();
    virtual int32_t __stdcall VFunc77();
    virtual int32_t __stdcall VFunc78();
    virtual int32_t __stdcall VFunc79();
    virtual int32_t __stdcall VFunc80();
    virtual int32_t __stdcall VFunc81();
    virtual int32_t __stdcall VFunc82();
    virtual int32_t __stdcall VFunc83();
    virtual int32_t __stdcall VFunc84();
    virtual int32_t __stdcall VFunc85();
    virtual int32_t __stdcall VFunc86();
    virtual int32_t __stdcall VFunc87();
    virtual int32_t __stdcall VFunc88();
    virtual int32_t __stdcall VFunc89();
    virtual int32_t __stdcall VFunc90();
    virtual int32_t __stdcall VFunc91();
    virtual int32_t __stdcall VFunc92();
    virtual int32_t __stdcall VFunc93();
    virtual int32_t __stdcall SetVertexShaderConstantF(uint32_t nStartRegister, const float* pConstantData, uint32_t nVector4fCount);
};

extern IDirect3DDevice9* g_pD3DDevice;

void SetVertexShaderConstant4f(uint32_t nStartRegister, float x, float y, float z, float w) {
    float aValues[4];
    aValues[0] = x;
    aValues[1] = y;
    aValues[2] = z;
    aValues[3] = w;
    g_pD3DDevice->SetVertexShaderConstantF(nStartRegister, aValues, 1);
}
