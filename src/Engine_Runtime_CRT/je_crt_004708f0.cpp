// Function: je_crt_004708f0
// Address:  0x004708f0 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:13:58.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004708f0
/*
 * Notes:
 * Function: CThreatUpdateEntry::UpdateTargetAssignment()
 * Subsystem: Gameplay / AI Threat & Delayed Target Assignment
 * 
 * Role: Processes a delayed target-assignment entry for an AI creature: decrements the tick countdown if positive, resolves the actor creature when the countdown reaches zero, verifies the creature is non-NULL, non-player, not targeting itself, and either has no target or already targets the descriptor's target, then calls SetTargetObject.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CThreatUpdateEntry:
 *   - +0x00: unsigned int m_nActorId (valid when m_nObjectType == 1).
 *   - +0x04: unsigned short m_nObjectType (1 = creature).
 *   - +0x20: int m_nDelayTicks (decremented; returns early if still non-zero).
 *   - +0x28: CTargetDescriptor* m_pTargetDesc (holds CObjectID m_oidTarget at +0x08).
 * - CGameCreature:
 *   - vtable +0x28: virtual int IsPlayerControlled().
 *   - +0x5a4: CObjectID m_oidCurrentTarget.
 *   - GetObjectId() (0x00408b00, sret CObjectID), SetTargetObject(CObjectID, int) (0x00433690).
 * - Global g_pGameApp (0x0076c924) -> +0xa0 (CClientExoApp*, GetCreatureById at 0x004611b0).
 * - Invalid object ID globals at 0x006e832c and 0x0075b394.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pTargetDesc is NULL.
 * 2. If m_nDelayTicks > 0, decrements it and returns if still non-zero.
 * 3. Resolves pCreature = g_pGameApp->GetClientApp()->GetCreatureById(CObjectID(GetCreatureId())); returns if NULL.
 * 4. Returns if pCreature->GetObjectId() == m_pTargetDesc->m_oidTarget or pCreature->IsPlayerControlled().
 * 5. If pCreature->m_oidCurrentTarget == invalid || pCreature->GetCurrentTarget() == m_pTargetDesc->m_oidTarget, calls pCreature->SetTargetObject(m_pTargetDesc->m_oidTarget, 0).
 * 
 * Compiler Notes:
 * CObjectID's self-assignment-guarded copy constructor reproduces both cmp reg, reg checks (for GetCurrentTarget() and by-value SetTargetObject), while caching pClient = g_pGameApp->GetClientApp() before GetCreatureId() aligns the argument build and register allocation.
 */

extern const unsigned int g_nInvalidObjectIdA;
extern const unsigned int g_nInvalidObjectIdB;

struct CObjectID {
    unsigned int m_nId;

    CObjectID() {}
    CObjectID(unsigned int nId) : m_nId(nId) {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }

    int operator==(const CObjectID& rhs) const {
        return m_nId == rhs.m_nId;
    }
    int operator!=(const CObjectID& rhs) const {
        return m_nId != rhs.m_nId;
    }
};

struct CTargetDescriptor {
    unsigned char m_pad00[0x8];
    CObjectID m_oidTarget;
};

struct CGameCreature {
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
    virtual int IsPlayerControlled();

    unsigned char m_pad004[0x5a0];
    CObjectID m_oidCurrentTarget;

    CObjectID GetObjectId();
    void SetTargetObject(CObjectID oidTarget, int bFlag);

    CObjectID GetCurrentTarget() const {
        return m_oidCurrentTarget;
    }
};

struct CClientExoApp {
    CGameCreature* GetCreatureById(const CObjectID& oid);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
    CClientExoApp* GetClientApp() { return m_pClientApp; }
};

extern CGameApp* g_pGameApp;

class CThreatUpdateEntry {
public:
    unsigned int m_nActorId;
    unsigned short m_nObjectType;
    unsigned char m_pad06[0x1a];
    int m_nDelayTicks;
    unsigned char m_pad24[0x4];
    CTargetDescriptor* m_pTargetDesc;

    unsigned int GetCreatureId() const {
        unsigned int nId = g_nInvalidObjectIdA;
        if (m_nObjectType == 1) {
            nId = m_nActorId;
        }
        return nId;
    }

    void UpdateTargetAssignment();
};

void CThreatUpdateEntry::UpdateTargetAssignment() {
    if (!m_pTargetDesc) {
        return;
    }

    if (m_nDelayTicks > 0) {
        m_nDelayTicks--;
        if (m_nDelayTicks != 0) {
            return;
        }
    }

    CClientExoApp* pClient = g_pGameApp->GetClientApp();
    CGameCreature* pCreature = pClient->GetCreatureById(CObjectID(GetCreatureId()));
    if (!pCreature) {
        return;
    }

    if (pCreature->GetObjectId() == m_pTargetDesc->m_oidTarget) {
        return;
    }

    if (pCreature->IsPlayerControlled()) {
        return;
    }

    if (pCreature->m_oidCurrentTarget.m_nId == g_nInvalidObjectIdB ||
        pCreature->GetCurrentTarget() == m_pTargetDesc->m_oidTarget) {
        pCreature->SetTargetObject(m_pTargetDesc->m_oidTarget, 0);
    }
}
