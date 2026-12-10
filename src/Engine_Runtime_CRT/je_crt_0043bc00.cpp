// Function: je_crt_0043bc00
// Address:  0x0043bc00 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:26:14.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043bc00
/*
 * Notes:
 * CCombatController::CanTriggerHarmonicCombo (0x0043BC00, 294 bytes, Engine_Runtime_CRT.cpp) determines whether the controlled creature is currently within a valid harmonic combo timing window for the last queued combat move.
 * 
 * Parameters & Key Offsets:
 * - this (CCombatController*, ecx -> esi): creature combat state controller.
 *   - +0x004 m_pCreature (CNWSCreature*): HasCondition at 0x004B81F0, +0x668 m_bBlocked, virtual GetActiveStyleId at vtable +0x11C.
 *   - +0x014 m_fElapsedTime (float): current elapsed move timer.
 *   - +0x080 m_pMoveQueue (CCombatMoveQueue*): +0x00 m_nCount, GetMoveType at 0x00438600, GetMoveIndex at 0x004385B0.
 *   - +0x0C0 m_bLocked, +0x0E8 m_bFlagE8, +0x0EC m_bFlagEC, +0x150 m_bDisabled.
 * - g_pAppManager (0x0076C924): +0xAC CRulesManager* -> +0x0C CRulesSubSystem* -> +0x4C CStyleTable (GetStyleDef at 0x00423BA0, +0x08 SBonusFrameInfo* -> +0x04 m_nBonusFrames).
 * - SStyleDef: +0x04 m_nMoveCount, +0x1C m_bUseBonusFrames, GetMoveDef at 0x00436700 (+0x14 m_nFrames).
 * - Callees: ResetComboState (0x00437D00), ComputeComboWindow (0x00438040).
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_bDisabled is set.
 * 2. If m_pCreature has condition 6 or 7 (== 1) and is not blocked, calls ResetComboState().
 * 3. Checks that (m_bFlagEC || m_bFlagE8), !m_bLocked, m_pMoveQueue->m_nCount > 0, and the last move type equals 5.
 * 4. Queries the active style ID and last move index, validates 0 <= nMoveIdx < m_nMoveCount, sums base move frames plus optional bonus frames when m_bUseBonusFrames is set, and returns 1 iff ComputeComboWindow(nFrames, nStyleId) >= m_fElapsedTime.
 * 
 * Codegen Details:
 * - MSVC 7.1 spills the 4-byte return flag into a single stack slot (`push ecx`), shrink-wraps ebx/ebp/edi inside the style lookup block, and emits `fcomp [esi+0x14]; fnstsw ax; test ah, 1; jne` for the `>=` float comparison.
 */

typedef signed int int32_t;

struct SStyleMoveDef {
    unsigned char m_pad00[0x14];
    int32_t m_nFrames;
};

struct SStyleDef {
    unsigned char m_pad00[0x04];
    int32_t m_nMoveCount;
    unsigned char m_pad08[0x14];
    int32_t m_bUseBonusFrames;

    SStyleMoveDef* GetMoveDef(int32_t nMoveIdx);
};

struct SBonusFrameInfo {
    unsigned char m_pad00[0x04];
    int32_t m_nBonusFrames;
};

class CStyleTable {
public:
    unsigned char m_pad00[0x08];
    SBonusFrameInfo* m_pBonusInfo;

    SStyleDef* GetStyleDef(int32_t nStyleId);
};

class CRulesSubSystem {
public:
    unsigned char m_pad00[0x4C];
    CStyleTable m_styleTable;
};

class CRulesManager {
public:
    unsigned char m_pad00[0x0C];
    CRulesSubSystem* m_pSubSystem;
};

class CAppManager {
public:
    unsigned char m_pad00[0xAC];
    CRulesManager* m_pRules;
};

extern CAppManager* g_pAppManager;

class CCombatMoveQueue {
public:
    int32_t m_nCount;

    int32_t GetCount() const { return m_nCount; }
    int32_t GetMoveType(int32_t nIndex);
    int32_t GetMoveIndex(int32_t nIndex);
};

class CNWSCreature {
public:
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
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual int32_t GetActiveStyleId();

    unsigned char m_pad04[0x664];
    int32_t m_bBlocked;

    int32_t HasCondition(int32_t nCond);
};

class CCombatController {
public:
    unsigned char m_pad00[0x04];
    CNWSCreature* m_pCreature;
    unsigned char m_pad08[0x0C];
    float m_fElapsedTime;
    unsigned char m_pad18[0x68];
    CCombatMoveQueue* m_pMoveQueue;
    unsigned char m_pad84[0x3C];
    int32_t m_bLocked;
    unsigned char m_padC4[0x24];
    int32_t m_bFlagE8;
    int32_t m_bFlagEC;
    unsigned char m_padF0[0x60];
    int32_t m_bDisabled;

    void ResetComboState();
    float ComputeComboWindow(int32_t nFrames, int32_t nStyleId);
    int32_t CanTriggerHarmonicCombo();
};

int32_t CCombatController::CanTriggerHarmonicCombo() {
    int32_t bCanTrigger = 0;

    if (!m_bDisabled) {
        if (m_pCreature && (m_pCreature->HasCondition(6) == 1 || m_pCreature->HasCondition(7) == 1) && !m_pCreature->m_bBlocked) {
            ResetComboState();
        }

        if ((m_bFlagEC || m_bFlagE8) && !m_bLocked && m_pMoveQueue->GetCount() > 0 && m_pMoveQueue->GetMoveType(m_pMoveQueue->GetCount() - 1) == 5) {
            CStyleTable* pStyleTable = &g_pAppManager->m_pRules->m_pSubSystem->m_styleTable;
            int32_t nStyleId = m_pCreature->GetActiveStyleId();
            int32_t nMoveIdx = m_pMoveQueue->GetMoveIndex(m_pMoveQueue->GetCount() - 1);

            if (nMoveIdx >= 0 && nMoveIdx < pStyleTable->GetStyleDef(nStyleId)->m_nMoveCount) {
                SStyleMoveDef* pMove = pStyleTable->GetStyleDef(nStyleId)->GetMoveDef(nMoveIdx);
                int32_t nFrames = pMove->m_nFrames;
                if (pStyleTable->GetStyleDef(nStyleId)->m_bUseBonusFrames) {
                    nFrames += pStyleTable->m_pBonusInfo->m_nBonusFrames;
                }

                if (ComputeComboWindow(nFrames, nStyleId) >= m_fElapsedTime) {
                    bCanTrigger = 1;
                }
            }
        }
    }

    return bCanTrigger;
}
