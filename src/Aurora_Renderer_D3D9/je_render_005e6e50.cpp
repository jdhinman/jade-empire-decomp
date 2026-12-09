// Function: je_render_005e6e50
// Address:  0x005e6e50 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:52:26.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6e50
/*
 * Notes:
 * Role / Subsystem:
 * `CSceneFogController::ApplyFogState` synchronizes the Direct3D 9 fog render state (`D3DRS_FOGENABLE`) and shader fog constants (mode, color, start, end, density) with the scene's fog configuration in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CSceneFogController` (0 stack args, `__thiscall`):
 *   - `+0x420`: `uint32_t m_bFogEnabled`
 *   - `+0x424`: `float m_fFogStart`
 *   - `+0x428`: `float m_fFogEnd`
 *   - `+0x42C`: `int32_t m_nFogMode` (`0 -> 0`, `1 -> 1`, other `-> 2`)
 *   - `+0x430`: `float m_fFogDensity`
 *   - `+0x434`: `Vector4 m_vFogColor`
 * - Globals: `g_nFogEnableRenderState` (`0x00708CD8`, value `0x1C` = `D3DRS_FOGENABLE`), `g_pDx9Context` (`0x0076EA40`, `IDirect3DDevice9* m_pDevice` at `+0x5E8` with COM `__stdcall` `SetRenderState` at vtable `+0xE4`), and `g_aRenderStateCache` (`0x0076CCB8`).
 * - Callees (`cdecl`): `CheckDx9Result` (`0x00596E00`, `"..\\commoninclude\\Lti\\Dx9_State.h"`, line `0x6F`), `SetFogShaderMode` (`0x005C9CA0`), `SetShaderVec4Param` (`0x005C9CF0`, slot `0x11`), and `SetShaderFloatParam` (`0x005C9CC0`, slots `0x0E`, `0x0F`, `0x10`).
 * 
 * Algorithm & Compiler Codegen:
 * Loads the mapped D3D9 fog-enable state ID into `esi` once. If `m_bFogEnabled != 0`, updates `SetRenderState(nState, 1)` (when `nState != 0x7FFFFFFF`), checks the HRESULT, caches `1`, maps `m_nFogMode` branchlessly via `cmp eax, 1; setne dl; add edx, 1`, and uploads all five fog shader parameters before cleaning `0x24` stack bytes in a single `add esp, 0x24`. Otherwise sets `D3DRS_FOGENABLE` to `0` and updates the cache, matching all 69 instructions under `/O2 /G7`.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual int32_t __stdcall Pad00();
    virtual int32_t __stdcall Pad04();
    virtual int32_t __stdcall Pad08();
    virtual int32_t __stdcall Pad0C();
    virtual int32_t __stdcall Pad10();
    virtual int32_t __stdcall Pad14();
    virtual int32_t __stdcall Pad18();
    virtual int32_t __stdcall Pad1C();
    virtual int32_t __stdcall Pad20();
    virtual int32_t __stdcall Pad24();
    virtual int32_t __stdcall Pad28();
    virtual int32_t __stdcall Pad2C();
    virtual int32_t __stdcall Pad30();
    virtual int32_t __stdcall Pad34();
    virtual int32_t __stdcall Pad38();
    virtual int32_t __stdcall Pad3C();
    virtual int32_t __stdcall Pad40();
    virtual int32_t __stdcall Pad44();
    virtual int32_t __stdcall Pad48();
    virtual int32_t __stdcall Pad4C();
    virtual int32_t __stdcall Pad50();
    virtual int32_t __stdcall Pad54();
    virtual int32_t __stdcall Pad58();
    virtual int32_t __stdcall Pad5C();
    virtual int32_t __stdcall Pad60();
    virtual int32_t __stdcall Pad64();
    virtual int32_t __stdcall Pad68();
    virtual int32_t __stdcall Pad6C();
    virtual int32_t __stdcall Pad70();
    virtual int32_t __stdcall Pad74();
    virtual int32_t __stdcall Pad78();
    virtual int32_t __stdcall Pad7C();
    virtual int32_t __stdcall Pad80();
    virtual int32_t __stdcall Pad84();
    virtual int32_t __stdcall Pad88();
    virtual int32_t __stdcall Pad8C();
    virtual int32_t __stdcall Pad90();
    virtual int32_t __stdcall Pad94();
    virtual int32_t __stdcall Pad98();
    virtual int32_t __stdcall Pad9C();
    virtual int32_t __stdcall PadA0();
    virtual int32_t __stdcall PadA4();
    virtual int32_t __stdcall PadA8();
    virtual int32_t __stdcall PadAC();
    virtual int32_t __stdcall PadB0();
    virtual int32_t __stdcall PadB4();
    virtual int32_t __stdcall PadB8();
    virtual int32_t __stdcall PadBC();
    virtual int32_t __stdcall PadC0();
    virtual int32_t __stdcall PadC4();
    virtual int32_t __stdcall PadC8();
    virtual int32_t __stdcall PadCC();
    virtual int32_t __stdcall PadD0();
    virtual int32_t __stdcall PadD4();
    virtual int32_t __stdcall PadD8();
    virtual int32_t __stdcall PadDC();
    virtual int32_t __stdcall PadE0();
    virtual int32_t __stdcall SetRenderState(uint32_t nState, uint32_t nValue);
};

struct CDx9Context {
    uint8_t m_pad00[0x5E8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern uint32_t g_nFogEnableRenderState;
extern uint32_t g_aRenderStateCache[256];

extern void CheckDx9Result(int32_t hr, const char* szFile, int32_t nLine);
extern void SetFogShaderMode(int32_t nMode);
extern void SetShaderVec4Param(int32_t nParamId, const Vector4* pvValue);
extern void SetShaderFloatParam(int32_t nParamId, float fValue);

static inline void SetCachedRenderState(uint32_t nState, uint32_t nValue) {
    if (nState != 0x7FFFFFFF) {
        int32_t hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6F);
        g_aRenderStateCache[nState] = nValue;
    }
}

struct CSceneFogController {
    uint8_t m_pad00[0x420];
    uint32_t m_bFogEnabled;
    float m_fFogStart;
    float m_fFogEnd;
    int32_t m_nFogMode;
    float m_fFogDensity;
    Vector4 m_vFogColor;

    void ApplyFogState();
};

void CSceneFogController::ApplyFogState() {
    uint32_t nFogState = g_nFogEnableRenderState;
    if (m_bFogEnabled) {
        SetCachedRenderState(nFogState, 1);

        int32_t nMode = m_nFogMode;
        int32_t nMappedMode;
        if (nMode == 0) {
            nMappedMode = 0;
        } else if (nMode == 1) {
            nMappedMode = 1;
        } else {
            nMappedMode = 2;
        }

        SetFogShaderMode(nMappedMode);
        SetShaderVec4Param(0x11, &m_vFogColor);
        SetShaderFloatParam(0x0E, m_fFogStart);
        SetShaderFloatParam(0x0F, m_fFogEnd);
        SetShaderFloatParam(0x10, m_fFogDensity);
    } else {
        SetCachedRenderState(nFogState, 0);
    }
}
