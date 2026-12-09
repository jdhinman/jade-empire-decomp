// Function: je_crt_004fbd80
// Address:  0x004fbd80 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:23:15.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbd80
/*
 * Notes:
 * CEncounterGroup::RefreshHostileCount (VA 0x004fbd80, Engine_Runtime_CRT.cpp) recalculates the number of group members currently hostile to the player creature using the global faction reputation table and optionally notifies the group's owner object.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CEncounterGroup instance (no stack parameters).
 * - +0x18 (CObjectId m_oidOwner): owner game object ID.
 * - +0x28 (CObjectIdList m_aMemberOids): int32_t m_nCount (+0x0), int32_t m_nCapacity (+0x4), uint32_t* m_pData (+0x8).
 * - +0x58 (CEncounterTracker m_tracker): +0x2C int32_t m_nHostileCount, +0x30 int32_t m_bNeedsOwnerUpdate (at this+0x88), +0x3C int32_t m_bLocked.
 * - g_pFactionManager (0x0076c928): +0x04 CReputationTable m_reputationTable with GetReputation(uint32_t, uint32_t) at 0x00455f40.
 * - g_oidInvalid (0x0075b394): uint32_t sentinel 0xFFFFFFFF.
 * 
 * Algorithm & Side Effects:
 * 1. Resets m_tracker.m_nHostileCount to 0 if m_tracker.m_bLocked is zero.
 * 2. Iterates i from 0 to GetMemberCount() - 1, retrieving each member OID via GetMemberOid(i) (bounds-checked against m_aMemberOids.m_nCount with fallback g_oidInvalid and ExoBase assert at line 0x72B) and resolving the creature via GetCreatureById (0x004611b0).
 * 3. For each valid creature, queries its faction ID (vtable+0x7C -> +0x08) and the player creature's faction ID (via GetPlayerCreature at 0x00424700). If GetReputation returns < 50 (0x32, Aurora hostility threshold), increments m_nHostileCount when unlocked.
 * 4. If m_bNeedsOwnerUpdate is non-zero, resolves m_oidOwner via GetGameObject (0x00461950) and invokes m_tracker.UpdateForOwner (0x00467660).
 * 
 * Compiler Codegen Notes:
 * Inlining GetMemberOid(i) returning uint32_t into GetCreatureById(const CObjectId&) plus calling g_pAppManager->GetServerExoApp() reproduces both the retained inner m_nCount > i check and the exact EDX/EAX register assignment around [esp+0x10].
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

extern uint32_t g_oidInvalid;

struct CObjectIdList {
    int32_t m_nCount;
    int32_t m_nCapacity;
    uint32_t* m_pData;

    uint32_t operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CFactionInfo {
    uint8_t m_pad00[0x8];
    uint32_t m_nFactionId;
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CFactionInfo* GetFactionInfo();
};

class CSWSCreature : public CGameObject {
};

class CReputationTable {
public:
    uint8_t GetReputation(uint32_t nFactionA, uint32_t nFactionB);
};

class CFactionManager {
public:
    uint32_t m_nReserved00;
    CReputationTable m_reputationTable;
};

extern CFactionManager* g_pFactionManager;

class CServerExoApp {
public:
    CSWSCreature* GetCreatureById(const CObjectId& oid);
    CGameObject* GetGameObject(const CObjectId& oid);
    CSWSCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CEncounterTracker {
public:
    uint8_t m_pad00[0x2C];
    int32_t m_nHostileCount;
    int32_t m_bNeedsOwnerUpdate;
    uint8_t m_pad34[0x8];
    int32_t m_bLocked;

    void ResetHostileCount() {
        if (!m_bLocked) {
            m_nHostileCount = 0;
        }
    }

    void IncrementHostileCount() {
        if (!m_bLocked) {
            m_nHostileCount++;
        }
    }

    void UpdateForOwner(CGameObject* pOwner);
};

class CEncounterGroup {
public:
    uint8_t m_pad00[0x18];
    CObjectId m_oidOwner;
    uint8_t m_pad1C[0xC];
    CObjectIdList m_aMemberOids;
    uint8_t m_pad34[0x24];
    CEncounterTracker m_tracker;

    int32_t GetMemberCount() { return m_aMemberOids.m_nCount; }

    uint32_t GetMemberOid(int32_t nIndex) {
        uint32_t oid = g_oidInvalid;
        if (m_aMemberOids.m_nCount > nIndex) {
            oid = m_aMemberOids[nIndex];
        }
        return oid;
    }

    void RefreshHostileCount();
};

void CEncounterGroup::RefreshHostileCount() {
    m_tracker.ResetHostileCount();

    for (int32_t i = 0; i < GetMemberCount(); ++i) {
        CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureById(GetMemberOid(i));
        if (pCreature) {
            uint32_t nFactionA = pCreature->GetFactionInfo()->m_nFactionId;
            uint32_t nFactionB = g_pAppManager->m_pServerExoApp->GetPlayerCreature()->GetFactionInfo()->m_nFactionId;
            if (g_pFactionManager->m_reputationTable.GetReputation(nFactionA, nFactionB) < 50) {
                m_tracker.IncrementHostileCount();
            }
        }
    }

    if (m_tracker.m_bNeedsOwnerUpdate) {
        CGameObject* pOwner = g_pAppManager->m_pServerExoApp->GetGameObject(m_oidOwner);
        if (pOwner) {
            m_tracker.UpdateForOwner(pOwner);
        }
    }
}
