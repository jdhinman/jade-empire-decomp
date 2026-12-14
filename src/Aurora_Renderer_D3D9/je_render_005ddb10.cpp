// Function: je_render_005ddb10
// Address:  0x005ddb10 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:30:24.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddb10
/*
 * Notes:
 * Subsystem & Role: Aurora renderer model/particle emitter ASCII parameter parser (`CAuroraParticleEmitter::ParseEmitterParam`, in `Aurora_Renderer_D3D9.cpp`). Handles parsing the `"diewithoutparent"` key-value parameter from an MDL/emitter property node into the emitter object's field at offset `+0x20`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, callee-cleaned `ret 4`): Pointer to the emitter/model node object:
 *   - `+0x20`: `int32_t m_nDieWithoutParent` — destination flag controlling whether the emitter/effect terminates if its parent node disappears.
 * - `pParam` (`[esp+0x0c]` after two pushes): Pointer to a parsed `CMdlParamNode`:
 *   - `+0x10`: `CMdlParamValue m_value` — sub-structure holding the parameter's raw value payload.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the parameter's name string via `MdlGetParamName(pParam)` (`0x005b6600`, `__cdecl`).
 * 2. Performs a case-insensitive comparison against `"diewithoutparent"` (`0x0070a538`) using `_stricmp` (`0x006b56cc`, `__cdecl`).
 * 3. If the name matches (`eax == 0`), invokes `MdlParseIntParam(&pParam->m_value, &m_nDieWithoutParent)` (`0x005b66b0`, `__cdecl`) to parse and write the field.
 * 
 * Edge Cases & Codegen:
 * Unmatched parameter names are silently ignored without modifying `this`. MSVC 7.1 (`/O2`) coalesces the `__cdecl` stack cleanups for `MdlGetParamName` (4 B) and `_stricmp` (8 B) into a single `add esp, 0xc`, and mutates `esi`/`edi` in place (`add esi, 0x20`; `add edi, 0x10`) once neither base pointer is live afterward.
 */

#include "je_common.h"

struct CMdlParamValue {
    uint32_t m_nValue;
};

struct CMdlParamNode {
    uint8_t m_pad00[0x10];
    CMdlParamValue m_value;
};

extern "C" const char* MdlGetParamName(const CMdlParamNode* pParam);
extern "C" int _stricmp(const char* s1, const char* s2);
extern "C" void MdlParseIntParam(const CMdlParamValue* pValue, int32_t* pOutValue);

class CAuroraParticleEmitter {
public:
    uint8_t m_pad00[0x20];
    int32_t m_nDieWithoutParent;

    void ParseEmitterParam(const CMdlParamNode* pParam);
};

void CAuroraParticleEmitter::ParseEmitterParam(const CMdlParamNode* pParam) {
    if (_stricmp("diewithoutparent", MdlGetParamName(pParam)) == 0) {
        MdlParseIntParam(&pParam->m_value, &m_nDieWithoutParent);
    }
}
