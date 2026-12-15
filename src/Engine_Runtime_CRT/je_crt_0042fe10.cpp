// Function: je_crt_0042fe10
// Address:  0x0042fe10 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:32:02.176Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042fe10
/*
 * Notes:
 * Computes the 3D midpoint of an axis-aligned bounding box (AABB) attached to an Aurora scene/runtime node (Engine_Runtime_CRT.cpp).
 * 
 * Parameters & Struct Layout:
 * - this (ECX, __thiscall): CAuroraBoundedNode* holding a nullable CAuroraBoundsData* pointer at offset +0x4c.
 * - pOutCenter (Vector3*, stack arg [esp+0x4], callee-cleaned via ret 0x4): output pointer receiving the midpoint (or zero vector on failure).
 * - CAuroraBoundsData: stores two consecutive Vector3 corners at +0x4c (m_vBoundsMin: x/y/z at +0x4c/+0x50/+0x54) and +0x58 (m_vBoundsMax: x/y/z at +0x58/+0x5c/+0x60).
 * 
 * Algorithm & Return Value:
 * - If m_pBoundsData is non-null, sums m_vBoundsMin + m_vBoundsMax component-wise, scales each component by 0.5f into a temporary Vector3, copies it to *pOutCenter, and returns 1.
 * - If m_pBoundsData is null, zeroes all three floats of *pOutCenter using the pre-zeroed EDX register and returns 0.
 * 
 * Compiler Codegen:
 * - Two Vector3 stack temporaries (vSum, vCenter) produce the exact 0x18-byte local frame, spilling vSum.z to [esp+0x14] while scaling x and y on the x87 stack.
 * - Binding const Vector3& vMax before vMin flips MSVC 7.1's commutative addition operand ordering so fld loads m_vBoundsMin (+0x4c/+0x50/+0x54) and fadd reads m_vBoundsMax (+0x58/+0x5c/+0x60).
 */

#include "je_common.h"

struct CAuroraBoundsData
{
    unsigned char m_pad00[0x4c];
    Vector3 m_vBoundsMin;
    Vector3 m_vBoundsMax;
};

struct CAuroraBoundedNode
{
    unsigned char m_pad00[0x4c];
    CAuroraBoundsData* m_pBoundsData;

    int GetBoundsCenter(Vector3* pOutCenter);
};

int CAuroraBoundedNode::GetBoundsCenter(Vector3* pOutCenter)
{
    if (m_pBoundsData)
    {
        const Vector3& vMax = m_pBoundsData->m_vBoundsMax;
        const Vector3& vMin = m_pBoundsData->m_vBoundsMin;
        Vector3 vSum;
        vSum.x = vMin.x + vMax.x;
        vSum.y = vMin.y + vMax.y;
        vSum.z = vMin.z + vMax.z;
        Vector3 vCenter;
        vCenter.x = vSum.x * 0.5f;
        vCenter.y = vSum.y * 0.5f;
        vCenter.z = vSum.z * 0.5f;
        *pOutCenter = vCenter;
        return 1;
    }
    pOutCenter->x = 0.0f;
    pOutCenter->y = 0.0f;
    pOutCenter->z = 0.0f;
    return 0;
}
