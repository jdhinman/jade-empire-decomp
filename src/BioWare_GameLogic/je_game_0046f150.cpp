// Function: je_game_0046f150
// Address:  0x0046f150 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:08:47.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f150
/*
 * Notes:
 * CActionEventData::CActionEventData (0x0046f150, 67 bytes, BioWare_GameLogic.cpp) is the default constructor for an action/combat event payload structure containing two object-ID handles, two 3D position vectors, and scalar metadata fields.
 * 
 * Signature & ABI:
 * - __thiscall constructor (this in ECX, 0 stack args, plain `ret`), returning `this` in EAX.
 * 
 * Key struct layout & globals:
 * - this+0x00 (m_oidSource): `CObjectId` (4 bytes), default-initialized from `g_nInvalidObjectId` (0x006e832c = 0xFFFFFFFF) and reassigned in the constructor body from `g_nDefaultObjectId` (0x0075b394 = 0xFFFFFFFF).
 * - this+0x04 (m_nEventType): `uint16_t` zero-initialized.
 * - this+0x08 (m_nFlags): `uint32_t` zero-initialized.
 * - this+0x0C..0x17 (m_vSourcePos): `Vector3` (3 floats) zero-initialized.
 * - this+0x18 (m_oidTarget): `CObjectId` (4 bytes), default-initialized from `g_nInvalidObjectId` and reassigned from `g_nDefaultObjectId`.
 * - this+0x1C..0x27 (m_vTargetPos): `Vector3` (3 floats) zero-initialized.
 * - this+0x28 (m_nParam): `uint32_t` zero-initialized.
 * 
 * Codegen notes:
 * Because `CObjectId`'s default constructor reads an external global (`0x6e832c`) and the body overwrites both IDs from a second external global (`0x75b394`), MSVC 7.1 (/O2 /Oy) preserves all four global loads/stores, then zeroes all remaining scalar and float fields using a single `xor ecx, ecx` register.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nDefaultObjectId;

struct CObjectId {
    uint32_t m_nId;
    CObjectId() : m_nId(g_nInvalidObjectId) {}
};

class CActionEventData {
public:
    CObjectId m_oidSource;
    uint16_t m_nEventType;
    uint16_t m_pad06;
    uint32_t m_nFlags;
    Vector3 m_vSourcePos;
    CObjectId m_oidTarget;
    Vector3 m_vTargetPos;
    uint32_t m_nParam;

    CActionEventData();
};

CActionEventData::CActionEventData() {
    m_oidSource.m_nId = g_nDefaultObjectId;
    m_oidTarget.m_nId = g_nDefaultObjectId;
    m_nEventType = 0;
    m_vSourcePos.x = 0.0f;
    m_vSourcePos.y = 0.0f;
    m_vSourcePos.z = 0.0f;
    m_nParam = 0;
    m_vTargetPos.x = 0.0f;
    m_vTargetPos.y = 0.0f;
    m_vTargetPos.z = 0.0f;
    m_nFlags = 0;
}
