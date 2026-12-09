// Function: je_crt_0043ae50
// Address:  0x0043ae50 (583 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:35:23.298Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043ae50
/*
 * Notes:
 * Subsystem & Role:
 * CCombatAI::EvaluateStyleSwitch (VA 0x0043ae50, 583 bytes, __thiscall, 0 stack args) evaluates all available combat styles on the AI-controlled creature against its current combat target, selects a top-scoring candidate style, optionally emits a style-switch notification, and triggers a style switch.
 * 
 * Struct Layouts & Key Offsets:
 * - CCombatAI (this in ECX):
 *   - +0x04 (CCombatCreature*): m_pCreature, controlled creature.
 *   - +0x0c (CCombatCreature*): m_pTarget, active combat opponent.
 *   - +0x10 (int): m_bEnabled; early return if 0.
 *   - +0x80 (int*): m_pStateFlag; dereferenced and cleared to 0 before initiating the switch.
 *   - +0x15c (int): m_bNotifySwitch; enables the 30% chance notification check.
 * - CCombatCreature:
 *   - vtable +0x11c GetActiveStyleId(), +0x128 StartStyleSwitch(uint32_t, int, int), +0x138 CanUseStyle(uint32_t, int).
 *   - +0x08 (CObjectId, 4 bytes): m_oidSelf, copy-constructed with a self-assignment guard (`if (this != &other) m_nId = other.m_nId`).
 *   - +0x464 (CExoArrayList<CCombatStyle*>): m_aStyles, accessed via out-of-line operator[] (0x0040a8e0).
 *   - +0x62c (int): m_bStyleLocked; aborts evaluation when non-zero.
 * - CAppManager (0x0076c924): +0xac CRulesManager* (GetStyleRow at 0x00436910; category field at +0x74), +0xeb88 CObjectId m_oidLeader.
 * 
 * Algorithm & Side Effects:
 * 1. Guards on m_bEnabled, m_pCreature, m_pTarget, creature status effects 0x10/0x07/0x18 (0x004b81f0), global disable flag (0x0076c5ec), available style count >= 2 (0x004bdbe0), and m_bStyleLocked == 0.
 * 2. Reads m_pTarget->GetActiveStyleId() and iterates 0..nStyleCount-1: skips disabled styles (bit 31 set), scores each style via CCombatStyle::EvaluateScore (0x0046d320), filters by score >= nBestScore (init -100), not already active, CanUseStyle(id, 0), candidate count < 10, and skips style category 2 when GetCurrentChi() (0x00423d40) <= 0. Records up to 10 candidate IDs on the stack.
 * 3. If candidates exist, picks aCandidates[rand() % nCandidateCount]. If m_bNotifySwitch is set, compares g_pAppManager->GetLeaderId() == m_pCreature->m_oidSelf and with 0.3f chance (0x00437620) calls NotifyPlayerStyleSwitch(1, 0) (0x0040bbc0) or NotifyNpcStyleSwitch(m_oidSelf) (0x0040b870).
 * 4. Clears *m_pStateFlag to 0, calls m_pCreature->StartStyleSwitch(nChosenStyle, 0, 1), and returns 0.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2). Local frame is 0x38 bytes (4 scalars + uint32_t[10], no /GS cookie). Using GetStyles()[i] inline reference getter schedules `add ecx, 0x464` before `push edi` at L76-L78, matching all 179 instructions.
 */

#include "je_common.h"

extern "C" int rand();

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }

    bool operator==(const CObjectId& other) const {
        return m_nId == other.m_nId;
    }
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    T& operator[](int nIndex);
};

struct CCombatStyle {
    uint32_t m_nStyleId;

    int IsEnabled() const {
        return (m_nStyleId & 0x80000000u) == 0;
    }

    int EvaluateScore(int nTargetStyle, CObjectId oidTarget);
};

struct CStyleRow {
    unsigned char m_pad00[0x74];
    int m_nCategory; // +0x74
};

struct CRulesManager {
    CStyleRow* GetStyleRow(uint32_t nStyleId);
};

struct CAppManager {
    unsigned char m_pad00[0xac];
    CRulesManager* m_pRules; // +0xac
    unsigned char m_padB0[0xead8];
    CObjectId m_oidLeader;   // +0xeb88

    CObjectId GetLeaderId() const {
        return m_oidLeader;
    }

    void NotifyPlayerStyleSwitch(int a, int b);
    void NotifyNpcStyleSwitch(CObjectId oid);
};

extern CAppManager* g_pAppManager;
extern int g_bDisableAIStyleSwitch;

struct CCombatCreature {
    virtual void V000(); virtual void V004(); virtual void V008(); virtual void V00C();
    virtual void V010(); virtual void V014(); virtual void V018(); virtual void V01C();
    virtual void V020(); virtual void V024(); virtual void V028(); virtual void V02C();
    virtual void V030(); virtual void V034(); virtual void V038(); virtual void V03C();
    virtual void V040(); virtual void V044(); virtual void V048(); virtual void V04C();
    virtual void V050(); virtual void V054(); virtual void V058(); virtual void V05C();
    virtual void V060(); virtual void V064(); virtual void V068(); virtual void V06C();
    virtual void V070(); virtual void V074(); virtual void V078(); virtual void V07C();
    virtual void V080(); virtual void V084(); virtual void V088(); virtual void V08C();
    virtual void V090(); virtual void V094(); virtual void V098(); virtual void V09C();
    virtual void V0A0(); virtual void V0A4(); virtual void V0A8(); virtual void V0AC();
    virtual void V0B0(); virtual void V0B4(); virtual void V0B8(); virtual void V0BC();
    virtual void V0C0(); virtual void V0C4(); virtual void V0C8(); virtual void V0CC();
    virtual void V0D0(); virtual void V0D4(); virtual void V0D8(); virtual void V0DC();
    virtual void V0E0(); virtual void V0E4(); virtual void V0E8(); virtual void V0EC();
    virtual void V0F0(); virtual void V0F4(); virtual void V0F8(); virtual void V0FC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118();
    virtual uint32_t GetActiveStyleId();                               // +0x11c
    virtual void V120(); virtual void V124();
    virtual int StartStyleSwitch(uint32_t nStyleId, int bForce, int nParam); // +0x128
    virtual void V12C(); virtual void V130(); virtual void V134();
    virtual int CanUseStyle(uint32_t nStyleId, int nFlags);            // +0x138

    unsigned char m_pad04[0x04];
    CObjectId m_oidSelf;                    // +0x08
    unsigned char m_pad0C[0x458];
    CExoArrayList<CCombatStyle*> m_aStyles; // +0x464
    unsigned char m_pad470[0x1bc];
    int m_bStyleLocked;                     // +0x62c

    CExoArrayList<CCombatStyle*>& GetStyles() { return m_aStyles; }
    int HasStatusEffect(int nEffectId);
    int GetAvailableStyleCount();
    int GetCurrentChi();
};

struct CCombatAI {
    unsigned char m_pad00[0x04];
    CCombatCreature* m_pCreature; // +0x04
    unsigned char m_pad08[0x04];
    CCombatCreature* m_pTarget;   // +0x0c
    int m_bEnabled;               // +0x10
    unsigned char m_pad14[0x6c];
    int* m_pStateFlag;            // +0x80
    unsigned char m_pad84[0xd8];
    int m_bNotifySwitch;          // +0x15c

    int RollChance(float fChance);
    int EvaluateStyleSwitch();
};

int CCombatAI::EvaluateStyleSwitch() {
    if (!m_bEnabled || !m_pCreature || !m_pTarget) {
        return 0;
    }
    if (m_pCreature->HasStatusEffect(0x10) ||
        m_pCreature->HasStatusEffect(0x07) ||
        m_pCreature->HasStatusEffect(0x18)) {
        return 0;
    }
    if (g_bDisableAIStyleSwitch != 0) {
        return 0;
    }

    int nCandidateCount = 0;
    int nStyleCount = m_pCreature->GetAvailableStyleCount();
    if (nStyleCount < 2) {
        return 0;
    }
    if (m_pCreature->m_bStyleLocked != 0) {
        return 0;
    }

    uint32_t nTargetStyle = m_pTarget->GetActiveStyleId();
    int nBestScore = -100;
    uint32_t aCandidates[10];

    for (int i = 0; i < nStyleCount; i++) {
        if (!m_pCreature->m_aStyles[i]->IsEnabled()) {
            continue;
        }
        uint32_t nStyleId = m_pCreature->m_aStyles[i]->m_nStyleId;
        CCombatStyle* pCheckStyle = m_pCreature->m_aStyles[i];
        int nScore = m_pCreature->GetStyles()[i]->EvaluateScore(nTargetStyle, m_pTarget->m_oidSelf);
        if (nScore >= nBestScore &&
            nStyleId != m_pCreature->GetActiveStyleId() &&
            m_pCreature->CanUseStyle(nStyleId, 0) &&
            nCandidateCount < 10) {
            if (m_pCreature->GetCurrentChi() <= 0) {
                CStyleRow* pRow = g_pAppManager->m_pRules->GetStyleRow(nStyleId);
                if (pRow != 0 && pRow->m_nCategory == 2) {
                    continue;
                }
            }
            aCandidates[nCandidateCount] = nStyleId;
            nCandidateCount++;
            nBestScore = nScore;
        }
    }

    if (nCandidateCount <= 0) {
        return 0;
    }

    uint32_t nChosenStyle = aCandidates[rand() % nCandidateCount];
    if (m_bNotifySwitch != 0) {
        if (g_pAppManager->GetLeaderId() == m_pCreature->m_oidSelf) {
            if (RollChance(0.3f)) {
                g_pAppManager->NotifyPlayerStyleSwitch(1, 0);
            }
        } else {
            if (RollChance(0.3f)) {
                g_pAppManager->NotifyNpcStyleSwitch(m_pCreature->m_oidSelf);
            }
        }
    }

    *m_pStateFlag = 0;
    m_pCreature->StartStyleSwitch(nChosenStyle, 0, 1);
    return 0;
}
