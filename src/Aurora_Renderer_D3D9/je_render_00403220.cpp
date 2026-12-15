// Function: je_render_00403220
// Address:  0x00403220 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:02:16.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403220
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraMesh::GetVertexNormal (VA 0x00403220, 66 bytes) is a __thiscall mesh attribute accessor in Aurora_Renderer_D3D9.cpp that returns a 3D vertex normal by value for a given vertex index, falling back to the unit +Z normal (0.0f, 0.0f, 1.0f) when the mesh has no allocated normal array.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): pointer to CAuroraMesh containing `CVector3* m_pVertexNormals` at byte offset +0xB0.
 * - Hidden sret pointer ([esp+0x4]): caller-allocated 12-byte `CVector3` return buffer, also returned in EAX.
 * - `nIndex` ([esp+0x8], callee-cleaned via `ret 0x8`): zero-based vertex index into the 12-byte-strided normal array.
 * 
 * Algorithm & Edge Cases:
 * - Loads `m_pVertexNormals` from `[ecx+0xB0]`. If NULL, initializes the hidden return buffer directly to `(0.0f, 0.0f, 1.0f)` (reusing zeroed ECX for `x` and `y`, and storing `0x3f800000` for `z`) and returns it.
 * - If non-null, computes `m_pVertexNormals + nIndex * 12` (`lea eax, [eax+eax*2]; lea ecx, [ecx+eax*4]`) and copies the three 32-bit floats into the hidden return buffer.
 * 
 * Compiler Codegen:
 * Returning a temporary `CVector3(0.0f, 0.0f, 1.0f)` triggers MSVC 7.1 `/O2` Return Value Optimization (RVO) directly into `[esp+0x4]` with zero stack frame allocation, while shrink-wrapping `push esi`/`pop esi` around the 12-byte array copy.
 */

#include "je_common.h"

struct CVector3
{
    float x;
    float y;
    float z;

    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CAuroraMesh
{
public:
    unsigned char m_pad00[0xb0];
    CVector3* m_pVertexNormals;

    CVector3 GetVertexNormal(int nIndex);
};

CVector3 CAuroraMesh::GetVertexNormal(int nIndex)
{
    if (m_pVertexNormals == 0)
    {
        return CVector3(0.0f, 0.0f, 1.0f);
    }

    return m_pVertexNormals[nIndex];
}
