// Function: je_crt_0042fcf0
// Address:  0x0042fcf0 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:37:08.763Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042fcf0
/*
 * Notes:
 * CWorldEntity::GetBoundingBox (0x0042fcf0, 168 bytes, __thiscall, 2 stack args, ret 0x8) retrieves a pair of 3D vectors (minimum and maximum bounds) from an entity's attached bounds subobject, zeroing both output references and returning 0 if no bounds subobject is present.
 * 
 * Parameters & object layout:
 * - vMin (CVector3&, [esp+4]): output reference receiving the 12-byte vector at +0x4C of m_pBounds (or zero on failure).
 * - vMax (CVector3&, [esp+8]): output reference receiving the 12-byte vector at +0x58 of m_pBounds (or zero on failure).
 * - CWorldEntity: m_pBounds (CCollisionBounds*) at +0x4C.
 * - CCollisionBounds: m_vMin (CVector3) at +0x4C, m_vMax (CVector3) at +0x58.
 * 
 * Algorithm & side effects:
 * 1. Checks m_pBounds (+0x4C). When non-NULL, copies m_pBounds->m_vMin into vMin and m_pBounds->m_vMax into vMax, returning 1.
 * 2. When m_pBounds is NULL, assigns temporary CVector3(0.0f, 0.0f, 0.0f) instances to both vMin and vMax and returns 0.
 * 
 * Compiler codegen:
 * - Assigning temporary CVector3(0.0f, 0.0f, 0.0f) objects allocates a single 12-byte stack temporary (`sub esp, 0xc`) that MSVC 7.1 initializes to zero and copies field-by-field into vMin and then re-initializes and copies into vMax without eliminating the stack round-trip.
 * - On the non-NULL path, writing through vMin forces a reload of `this->m_pBounds` due to conservative pointer aliasing.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

struct CCollisionBounds {
    uint8_t m_pad00[0x4C];
    CVector3 m_vMin; // +0x4C
    CVector3 m_vMax; // +0x58
};

struct CWorldEntity {
    uint8_t m_pad00[0x4C];
    CCollisionBounds* m_pBounds; // +0x4C

    int GetBoundingBox(CVector3& vMin, CVector3& vMax);
};

int CWorldEntity::GetBoundingBox(CVector3& vMin, CVector3& vMax) {
    if (m_pBounds != 0) {
        vMin = m_pBounds->m_vMin;
        vMax = m_pBounds->m_vMax;
        return 1;
    }

    vMin = CVector3(0.0f, 0.0f, 0.0f);
    vMax = CVector3(0.0f, 0.0f, 0.0f);
    return 0;
}
