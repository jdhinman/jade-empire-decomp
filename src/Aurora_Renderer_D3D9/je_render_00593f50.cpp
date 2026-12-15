// Function: je_render_00593f50
// Address:  0x00593f50 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:49:51.049Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593f50
/*
 * Notes:
 * Immediate-mode vertex attribute writer in the Aurora D3D9 renderer (`CAurVertexBuilder::SetVertexData2f`, `__thiscall`, 3 stack arguments: `int nStreamMode, float fU, float fV`). Writes a 2D texture coordinate pair into the active vertex entry pointed to by `this->m_pCurrentVertex` at offset `+0x8`. Switching on `nStreamMode`: case 1 writes `(fU, fV)` into the primary UV channel `m_vTexCoord0` at vertex offsets `+0xc` and `+0x10` (immediately following the 12-byte `Vector3 m_vPosition` at `+0x0`..`+0xb`), while case 4 writes `(fU, fV)` into the secondary UV channel `m_vTexCoord1` at vertex offsets `+0x14` and `+0x18`. Any unsupported stream mode hits the `default` branch and logs the diagnostic string `"SetVertexData2f(): Unexpected stream mode!\n"` through the renderer debug logger without modifying vertex memory. No null check is performed on `m_pCurrentVertex`, so callers must have begun a vertex batch before invoking this method. Compiler codegen: MSVC 7.1 `/O2` lowers the 2-case switch to `sub eax, 1; je` followed by `sub eax, 3; je`, copies the two IEEE-754 floats purely through integer GPRs (`mov ecx, [esp+8]; mov edx, [esp+0xc]`) to avoid x87 traffic, and caching `m_pCurrentVertex` per case prevents redundant pointer reloads across the two writes.
 */

#include "je_common.h"

extern "C" void AuroraDebugLog(const char* szFormat, ...);

struct CAurVertexEntry {
    Vector3 m_vPosition;
    Vector2 m_vTexCoord0;
    Vector2 m_vTexCoord1;
};

class CAurVertexBuilder {
public:
    unsigned char m_pad000[0x8];
    CAurVertexEntry* m_pCurrentVertex;

    void SetVertexData2f(int nStreamMode, float fU, float fV);
};

void CAurVertexBuilder::SetVertexData2f(int nStreamMode, float fU, float fV) {
    switch (nStreamMode) {
    case 1: {
        CAurVertexEntry* pVert = m_pCurrentVertex;
        pVert->m_vTexCoord0.x = fU;
        pVert->m_vTexCoord0.y = fV;
        break;
    }
    case 4: {
        CAurVertexEntry* pVert = m_pCurrentVertex;
        pVert->m_vTexCoord1.x = fU;
        pVert->m_vTexCoord1.y = fV;
        break;
    }
    default:
        AuroraDebugLog("SetVertexData2f(): Unexpected stream mode!\n");
        break;
    }
}
