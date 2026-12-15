// Function: je_render_00403610
// Address:  0x00403610 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:42:21.665Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403610
/*
 * Notes:
 * CAuroraMeshGeometry::GetVertexPosition (Aurora_Renderer_D3D9.cpp) reads a 3-component float entry (e.g., vertex position X/Y/Z) from a packed float array on a polymorphic Aurora mesh/geometry object into three caller-supplied output references.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 4 stack args, callee cleans 16 bytes via `ret 0x10`).
 * - `int nIndex`: zero-based element index checked against `GetVertexCount()`.
 * - `float& fX`, `float& fY`, `float& fZ`: output references receiving the three consecutive 32-bit components.
 * - Vtable slot 7 (`[vtable+0x1c]`): `virtual int GetVertexCount()` returning the valid element count.
 * - `this+0xac` (`float* m_pVertexData`): pointer to tightly packed 3-float tuples.
 * 
 * Algorithm and side effects:
 * 1. Calls virtual `GetVertexCount()`. If `nIndex < GetVertexCount()`, computes `nBase = nIndex * 3` and copies `m_pVertexData[nBase + 0..2]` to `fX`, `fY`, `fZ`.
 * 2. If `nIndex >= GetVertexCount()`, leaves all three outputs untouched. Does not check for negative `nIndex`.
 * 
 * Codegen:
 * - MSVC 7.1 (`/O2`) preserves `this` in `esi`, computes `nBase = nIndex * 3` via `lea eax, [ecx+ecx*2]`, and uses SIB scaling `[reg+eax*4+disp]` rather than `shl eax, 2`. Because output pointers may alias `this->m_pVertexData`, `[esi+0xac]` is reloaded before each component copy.
 */

#include "je_common.h"

class CAuroraMeshGeometry {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual int GetVertexCount();

    unsigned char m_pad04[0xa8];
    float* m_pVertexData;

    void GetVertexPosition(int nIndex, float& fX, float& fY, float& fZ);
};

void CAuroraMeshGeometry::GetVertexPosition(int nIndex, float& fX, float& fY, float& fZ) {
    if (nIndex < GetVertexCount()) {
        int nBase = nIndex * 3;
        fX = m_pVertexData[nBase];
        fY = m_pVertexData[nBase + 1];
        fZ = m_pVertexData[nBase + 2];
    }
}
