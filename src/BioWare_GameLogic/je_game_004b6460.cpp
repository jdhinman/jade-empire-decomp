// Function: je_game_004b6460
// Address:  0x004b6460 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:36:11.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6460
/*
 * Notes:
 * CGameObject::SetId is a game-object identifier setter in BioWare_GameLogic.cpp (adjacent to CGameObject::SoundSource_PlayOneShotCue in cgameobject.h) that assigns an object's primary ID and propagates it to a cached/secondary ID field on the derived object.
 * 
 * Parameters and layout: uses __thiscall with the CGameObject pointer in ECX and a const CObjectId& reference passed by pointer at [esp+0x4]. CObjectId is a 4-byte wrapper around uint32_t m_nId whose copy constructor delegates to operator= (which includes a standard this != &other self-assignment guard). Within CGameObject, offset +0x08 stores m_oidSelf and offset +0x498 stores m_oidCached.
 * 
 * Algorithm and invariants: first copies rOid.m_nId directly into m_oidSelf (+0x08). It then passes rOid by value into an inlined helper SetCachedId(CObjectId oid), which writes oid.m_nId to m_oidCached (+0x498). No validation is performed on the object ID value.
 * 
 * Codegen: compiled as a 41-byte leaf __thiscall (ret 0x4, zero local stack frame). Because the caller's stack slot [esp+0x4] is dead after loading rOid into EAX, MSVC 7.1 reuses [esp+0x4] for the by-value CObjectId copy, preserves the inlined self-assignment check (lea edx, [esp+0x4]; cmp edx, eax; je), and tail-duplicates the final store and ret 0x4 across both branches.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other) {
        *this = other;
    }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

class CGameObject {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_oidSelf;
    uint8_t m_pad0C[0x48C];
    uint32_t m_oidCached;

    void SetCachedId(CObjectId oid) {
        m_oidCached = oid.m_nId;
    }

    void SetId(const CObjectId& rOid);
};

void CGameObject::SetId(const CObjectId& rOid) {
    m_oidSelf = rOid.m_nId;
    SetCachedId(rOid);
}
