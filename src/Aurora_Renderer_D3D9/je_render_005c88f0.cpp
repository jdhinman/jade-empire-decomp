// Function: je_render_005c88f0
// Address:  0x005c88f0 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:16.189Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c88f0
/*
 * Notes:
 * BioWare Aurora Engine D3D9 renderer state helper `DisableRenderStateChannel(unsigned int nChannel)` (164 bytes, `__cdecl`, `ret`).
 * 
 * Role & Subsystem:
 * Clears cached fixed-function / render-state enable bits in `g_nRenderStateMask` (`0x0076F898`) for a requested channel (`0..3`), and when disabling channel `2` also resets two Direct3D 9 render states (`0x8D` = `D3DRS_NORMALIZENORMALS`-family / `141` `D3DRS_LOCALVIEWER` and `0x94` = `148` `D3DRS_VERTEXBLEND` / `D3DRS_AMBIENTMATERIALSOURCE`) to `0` on `g_pD3DDevice`.
 * 
 * Parameters & Key Globals:
 * - `nChannel` (`[esp+0x4]`): Channel selector (`0` = active texture stage, `1` = bit 1, `2` = bit 2 + D3D9 render states, `3` = bit 0; values `> 3` are ignored).
 * - `g_nActiveTextureStage` (`0x0076F88C`): Current texture stage index (`0..3`), mapping to bits `0x08`, `0x10`, `0x20`, `0x40` of `g_nRenderStateMask`.
 * - `g_nRenderStateMask` (`0x0076F898`): 8-bit cached render-state enable mask.
 * - `g_pD3DDevice` (`0x0076F4F8`): Active `IDirect3DDevice9*` COM interface (`SetRenderState` at vtable slot 57 / `+0xE4`, `__stdcall`).
 * 
 * Algorithm & Side Effects:
 * 1. Outer 4-way jump-table `switch (nChannel)` dispatches `0` -> inner switch on `g_nActiveTextureStage`, `3` -> clears bit `0x01`, `2` -> clears bit `0x04` and calls `g_pD3DDevice->SetRenderState(0x8D, 0)` and `SetRenderState(0x94, 0)`, `1` -> clears bit `0x02`.
 * 2. Inner 4-way jump-table `switch (g_nActiveTextureStage)` clears bit `0x08`, `0x10`, `0x20`, or `0x40` respectively.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits two dense 4-entry direct jump tables (`0x5C8974` and `0x5C8984`) with inline `and BYTE PTR [g_nRenderStateMask], ~mask; ret` epilogues for every case, matching the exact case layout (`0 [0,1,2,3], 3, 2, 1`).
 */

class IDirect3DDevice9
{
public:
    virtual long __stdcall VFunc00();
    virtual long __stdcall VFunc01();
    virtual long __stdcall VFunc02();
    virtual long __stdcall VFunc03();
    virtual long __stdcall VFunc04();
    virtual long __stdcall VFunc05();
    virtual long __stdcall VFunc06();
    virtual long __stdcall VFunc07();
    virtual long __stdcall VFunc08();
    virtual long __stdcall VFunc09();
    virtual long __stdcall VFunc10();
    virtual long __stdcall VFunc11();
    virtual long __stdcall VFunc12();
    virtual long __stdcall VFunc13();
    virtual long __stdcall VFunc14();
    virtual long __stdcall VFunc15();
    virtual long __stdcall VFunc16();
    virtual long __stdcall VFunc17();
    virtual long __stdcall VFunc18();
    virtual long __stdcall VFunc19();
    virtual long __stdcall VFunc20();
    virtual long __stdcall VFunc21();
    virtual long __stdcall VFunc22();
    virtual long __stdcall VFunc23();
    virtual long __stdcall VFunc24();
    virtual long __stdcall VFunc25();
    virtual long __stdcall VFunc26();
    virtual long __stdcall VFunc27();
    virtual long __stdcall VFunc28();
    virtual long __stdcall VFunc29();
    virtual long __stdcall VFunc30();
    virtual long __stdcall VFunc31();
    virtual long __stdcall VFunc32();
    virtual long __stdcall VFunc33();
    virtual long __stdcall VFunc34();
    virtual long __stdcall VFunc35();
    virtual long __stdcall VFunc36();
    virtual long __stdcall VFunc37();
    virtual long __stdcall VFunc38();
    virtual long __stdcall VFunc39();
    virtual long __stdcall VFunc40();
    virtual long __stdcall VFunc41();
    virtual long __stdcall VFunc42();
    virtual long __stdcall VFunc43();
    virtual long __stdcall VFunc44();
    virtual long __stdcall VFunc45();
    virtual long __stdcall VFunc46();
    virtual long __stdcall VFunc47();
    virtual long __stdcall VFunc48();
    virtual long __stdcall VFunc49();
    virtual long __stdcall VFunc50();
    virtual long __stdcall VFunc51();
    virtual long __stdcall VFunc52();
    virtual long __stdcall VFunc53();
    virtual long __stdcall VFunc54();
    virtual long __stdcall VFunc55();
    virtual long __stdcall VFunc56();
    virtual long __stdcall SetRenderState(unsigned long dwState, unsigned long dwValue);
};

extern IDirect3DDevice9* g_pD3DDevice;
extern unsigned int g_nActiveTextureStage;
extern unsigned char g_nRenderStateMask;

void DisableRenderStateChannel(unsigned int nChannel)
{
    switch (nChannel)
    {
    case 0:
        switch (g_nActiveTextureStage)
        {
        case 0:
            g_nRenderStateMask &= ~0x08;
            break;
        case 1:
            g_nRenderStateMask &= ~0x10;
            break;
        case 2:
            g_nRenderStateMask &= ~0x20;
            break;
        case 3:
            g_nRenderStateMask &= ~0x40;
            break;
        }
        break;
    case 3:
        g_nRenderStateMask &= ~0x01;
        break;
    case 2:
        g_nRenderStateMask &= ~0x04;
        g_pD3DDevice->SetRenderState(0x8D, 0);
        g_pD3DDevice->SetRenderState(0x94, 0);
        break;
    case 1:
        g_nRenderStateMask &= ~0x02;
        break;
    }
}
