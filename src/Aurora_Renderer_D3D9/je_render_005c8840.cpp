// Function: je_render_005c8840
// Address:  0x005c8840 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:58.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8840
/*
 * Notes:
 * EnableRenderStateFlag (0x005c8840, 164 B) sets tracked D3D9 render-state enable bits in a global bitmask and enables two D3D9 lighting/normal render states for mode 2.
 * 
 * Subsystem & Role:
 * Part of the Aurora D3D9 fixed-function state cache. Maps a 4-way render feature selector (`0..3`)—and for `0`, a 4-way active texture stage (`g_nActiveTextureStage`, `0..3`)—to bit flags in `g_nRenderStateDirtyFlags` (`0x0076f898`), additionally enabling `D3DRS_NORMALIZENORMALS` (`0x8f` / `0x8d` = `D3DRS_LOCALVIEWER` / `0x94` = `D3DRS_SPECULARENABLE` or lighting states `0x8d` & `0x94`) when `nFlagType == 2`.
 * 
 * Parameters & Key Offsets:
 * - `nFlagType` (`[esp+0x04]`): unsigned feature selector (`0..3`).
 * - `g_nActiveTextureStage` (`0x0076f88c`): active texture stage index (`0..3`) selecting bits `0x08`, `0x10`, `0x20`, or `0x40`.
 * - `g_nRenderStateDirtyFlags` (`0x0076f898`): byte bitmask updated via bitwise OR.
 * - `g_pD3DDevice` (`0x0076f4f8`): `IDirect3DDevice9*` whose `SetRenderState` (vtable `+0xe4`) is invoked for case `2`.
 * 
 * Algorithm & Side Effects:
 * 1. Switches on `nFlagType` (`0..3`):
 *    - `0`: switches on `g_nActiveTextureStage` (`0..3`) to OR `0x08`, `0x10`, `0x20`, or `0x40` into `g_nRenderStateDirtyFlags`.
 *    - `1`: ORs `0x02`.
 *    - `2`: ORs `0x04` and calls `g_pD3DDevice->SetRenderState(0x8d, 1)` and `SetRenderState(0x94, 1)`.
 *    - `3`: ORs `0x01`.
 * 2. Out-of-range values return without modifying state.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits two dense 4-entry jump tables (`cmp eax, 3; ja; jmp [eax*4+table]`) with leaf `ret` instructions at the end of every case arm.
 */

class IDirect3DDevice9 {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56();
    virtual int __stdcall SetRenderState(unsigned int State, unsigned int Value);
};

extern IDirect3DDevice9* g_pD3DDevice;
extern unsigned int g_nActiveTextureStage;
extern unsigned char g_nRenderStateDirtyFlags;

void EnableRenderStateFlag(unsigned int nFlagType) {
    switch (nFlagType) {
    case 0:
        switch (g_nActiveTextureStage) {
        case 3:
            g_nRenderStateDirtyFlags |= 0x40;
            break;
        case 2:
            g_nRenderStateDirtyFlags |= 0x20;
            break;
        case 1:
            g_nRenderStateDirtyFlags |= 0x10;
            break;
        case 0:
            g_nRenderStateDirtyFlags |= 0x08;
            break;
        }
        break;
    case 3:
        g_nRenderStateDirtyFlags |= 0x01;
        break;
    case 2:
        g_nRenderStateDirtyFlags |= 0x04;
        g_pD3DDevice->SetRenderState(0x8d, 1);
        g_pD3DDevice->SetRenderState(0x94, 1);
        break;
    case 1:
        g_nRenderStateDirtyFlags |= 0x02;
        break;
    }
}
