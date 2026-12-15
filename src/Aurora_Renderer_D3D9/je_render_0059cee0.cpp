// Function: je_render_0059cee0
// Address:  0x0059cee0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:24:54.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cee0
/*
 * Notes:
 * CAuroraVertexData::SetVectorChannel (Aurora_Renderer_D3D9.cpp) writes a 3D vector into one of four vector channel pointers stored on a 32-byte per-vertex renderer state entry.
 * 
 * Parameters and struct layout:
 * - Uses __thiscall (this pointer in ECX, two 32-bit stack arguments cleaned via ret 0x8).
 * - nChannel (int): Channel selector controlling which Vector3* member is targeted.
 * - pValue (const Vector3*): Pointer to the 12-byte (3-float) source vector to copy.
 * - Relevant CAuroraVertexData fields: m_pPosition at +0x08 (default/case 0), m_pTransformedPosition at +0x0C (case 1), m_pNormal at +0x10 (case 2), and m_pTangent at +0x14 (case 3).
 * 
 * Algorithm, caller context, and side effects:
 * - Dispatches on nChannel via a switch statement: cases 1, 2, and 3 select the pointers at +0x0C, +0x10, and +0x14 respectively, while 0 or any other value falls through to the default pointer at +0x08.
 * - Copies all three 32-bit components of *pValue into *pTarget.
 * - Used by the D3D9 mesh/skinning update pass when iterating over an array of 0x20-byte vertex entries (for example, initializing channel 1 from the base position vector at +0x08).
 * 
 * Edge cases and invariants:
 * - Performs no null checks on either pValue or the selected destination Vector3* pointer; out-of-range channel IDs silently alias channel 0 (+0x08).
 * 
 * Compiler codegen details:
 * - MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) lowers the 4-way switch into sequential `sub eax, 1; je` tests and performs the 12-byte Vector3 copy with three 32-bit integer register moves (EDX for x/y, ECX for z) rather than x87 FPU instructions.
 */

#include "je_common.h"

struct CAuroraVertexData {
    void* m_pBuffer;
    void* m_pReserved;
    Vector3* m_pPosition;
    Vector3* m_pTransformedPosition;
    Vector3* m_pNormal;
    Vector3* m_pTangent;
    int m_nFlags;
    int m_nIndex;

    void SetVectorChannel(int nChannel, const Vector3* pValue);
};

void CAuroraVertexData::SetVectorChannel(int nChannel, const Vector3* pValue) {
    Vector3* pTarget;
    switch (nChannel) {
    case 1:
        pTarget = m_pTransformedPosition;
        break;
    case 2:
        pTarget = m_pNormal;
        break;
    case 3:
        pTarget = m_pTangent;
        break;
    default:
        pTarget = m_pPosition;
        break;
    }
    *pTarget = *pValue;
}
