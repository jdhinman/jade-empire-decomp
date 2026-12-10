// Function: je_crt_0056a020
// Address:  0x0056a020 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:21:27.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056a020
/*
 * Notes:
 * CCombatEntity::HandleTriggeredEntity (VA 0x0056a020, 109 bytes, Engine_Runtime_CRT.cpp) handles an incoming trigger/event from another game entity when a positive amount is provided, looking up the entity's global registry entry and enqueueing its associated value.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EDI): `CCombatEntity` instance (`m_nOwnerId` `short` at +0x7E2, embedded `CValueQueue m_valueQueue` at +0xDA8).
 * - `pEntity` (stack +0x04, ESI): Triggering `CGameEntity*` with virtual eligibility check `IsEligible()` at vtable +0x48 and `m_nRegistryIndex` at +0x4C.
 * - `nAmount` (stack +0x08): Trigger amount; values `<= 0` cause immediate return.
 * - Global registry: `g_nRegistryCount` (0x76cc64), `g_pRegistryEntries` (0x76cc6c, 8-byte stride `{m_nKey, m_nValue}`), and `g_nRegistryOwnerId` (0x76cc60).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nAmount <= 0` or `!pEntity->IsEligible()`.
 * 2. Loads `nIndex = pEntity->m_nRegistryIndex` (+0x4C) and sign-extends `m_nOwnerId` (+0x7E2) into EBX.
 * 3. Validates `0 <= nIndex < g_nRegistryCount`, invoking `g_pExoBase->m_pExoDebug->Assert(0x731, "../commoninclude\\exobase.h", 0)` (0x6531f0) on out-of-bounds access.
 * 4. Calls `m_valueQueue.PushValue(g_pRegistryEntries[nIndex].m_nValue)` (0x5292f0) and updates `g_nRegistryOwnerId = nOwnerId`.
 * 
 * Modding & Codegen Notes:
 * Accounting for the 4-byte vtable pointer in `CGameEntity` places `m_nRegistryIndex` at exact offset `+0x4C`. Relevant for combat trigger and registry event mods.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CRegistryEntry {
    int m_nKey;
    int m_nValue;
};

extern int g_nRegistryOwnerId;
extern int g_nRegistryCount;
extern CRegistryEntry* g_pRegistryEntries;

class CGameEntity {
public:
    unsigned char m_pad04[0x48];
    int m_nRegistryIndex;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual int IsEligible();
};

class CValueQueue {
public:
    void PushValue(int nValue);
};

class CCombatEntity {
public:
    unsigned char m_pad00[0x7E2];
    short m_nOwnerId;
    unsigned char m_pad7E4[0x5C4];
    CValueQueue m_valueQueue;

    void HandleTriggeredEntity(CGameEntity* pEntity, int nAmount);
};

void CCombatEntity::HandleTriggeredEntity(CGameEntity* pEntity, int nAmount) {
    if (nAmount <= 0) {
        return;
    }
    if (!pEntity->IsEligible()) {
        return;
    }
    int nIndex = pEntity->m_nRegistryIndex;
    int nOwnerId = m_nOwnerId;
    if (nIndex < 0 || nIndex >= g_nRegistryCount) {
        g_pExoBase->m_pExoDebug->Assert(0x731, "../commoninclude\\exobase.h", 0);
    }
    m_valueQueue.PushValue(g_pRegistryEntries[nIndex].m_nValue);
    g_nRegistryOwnerId = nOwnerId;
}
