// Function: je_crt_00441a30
// Address:  0x00441a30 (1987 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:57:11.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00441a30
/*
 * Notes:
 * Role & Subsystem:
 * CCombatController::OnAnimationFinished (0x00441a30, 1,987 bytes, Combat / Animation State Machine subsystem) handles animation-completion callbacks for combat moves, transitions ("tran"), and combat turn animations ("cturnr"/"cturnl"), advancing the creature's 10-slot circular combat move queue and dispatching per-move-type post-action effects.
 * 
 * Parameters & Key Structs:
 * - this (CCombatController*): m_pOwner (CCreature*) at +0x00, m_nFlag08 at +0x08, m_nFlag10 at +0x10, embedded CCombatQueue m_Queue at +0x14 (10-element 64-byte ring buffer m_arrEntries[10], active m_CurrentEntry at +0x294, head index m_nHeadIndex at +0x2d8), plus action state fields at +0x320..+0x334.
 * - szAnimName (const char*): completed animation name (typically prefixed by a 4-char creature/style prefix, optionally suffixed by "tran").
 * - nParam2 (int): event context forwarded to FinishMove.
 * - CCombatQueueEntry (0x40 bytes): m_nMoveId (+0x00), m_nStyleId (+0x08), m_nMoveType (+0x20), m_bIsTransition (+0x28), m_bFlag30 (+0x30), m_bFlag38 (+0x38).
 * 
 * Algorithm & Side Effects:
 * 1. If m_CurrentEntry.m_nMoveType == 14 (turning state), switches on m_Queue.GetCurrentEntry()->m_nMoveId: case 3 verifies szAnimName+4 starts with "cturnr" or "cturnl" and falls through to case 4, which either calls FinishMove(nCurrentMoveId, nParam2, 0) when queue count <= 1 or pops and calls StartNextMove(0, 0.0f).
 * 2. Otherwise, if nCurrentMoveId != -1, queries g_pApp->GetCombatDb()->GetMoveAnimName(nCurrentMoveId, styleId), appends "tran" via CExoString::Format when m_bIsTransition != 0, and checks strcmp(szAnimName + 4, szExpected) == 0.
 * 3. Clears active combat anim state via ClearAnimState(m_pOwner->m_oidSelf), resets player combat flag if m_bField330 != 0, and dispatches a 10-branch jump-table switch on nMoveType (cases 0, 1, 2, 4, 5/6, 7/8, 9, 10, 11, 18) updating creature events (6, 24, 27, 48, 93), stance, weapon controller state, movement locks, special triggers, and player camera state.
 * 4. For non-"tran" animations, sets m_nFlag08 = 1 and queues follow-up moves (11, 2, or default) when the next queue entry allows it, updating camera timing to 200 for players.
 * 5. Clears movement lock if the current queue entry's m_bFlag38 == 0. Finally, if queue count <= 1, copies szAnimName+4 into a 64-byte stack buffer, probes anim layers 255 and 254 via HasAnimation, and calls FinishMove; otherwise pops the queue, optionally calls ResetCombo(0, 0), and either finishes or starts the next move (blending 0.25s when m_bFlag30 == 0 and bIsMoveTypeZero != 0).
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /EHsc /GS) with a 0x64-byte /GS frame, SEH state 0 on CExoStringLocal sFormatted, and an indirect byte-index jump table for switch(nMoveType) (cases 0..18). Using __forceinline GetNextIndex() with `(m_nHeadIndex + 1 < 10) ? (m_nHeadIndex + 1) : 0` emits the exact branchless setge/sub/and ring-buffer index across all 10 sites, while inline getters (GetCombatDb, GetCameraData, GetCamera, GetStanceData, GetField78, and CCombatQueue entry getters) reproduce all 591/591 instructions byte-for-byte.
 */

#include "je_common.h"

extern "C" unsigned int strlen(const char* szStr);
extern "C" int strcmp(const char* szA, const char* szB);
extern "C" int strncmp(const char* szA, const char* szB, unsigned int nCount);
extern "C" char* strncpy(char* szDst, const char* szSrc, unsigned int nCount);

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal();
    ~CExoStringLocal();
    void __cdecl Format(const char* szFmt, ...);
    const char* CStr() const;
};

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CCombatCameraData {
public:
    int m_nPad00[2];
    int m_nField08;
};

class CCombatDatabase {
public:
    int m_nPad00[3];
    CCombatCameraData* m_pCameraData;
    CCombatCameraData* GetCameraData() { return m_pCameraData; }

    const char* GetMoveAnimName(int nMoveId, int nStyleId);
    void ClearAnimState(CObjectId oid);
};

class CAppGlobal {
public:
    int m_nPad00[43];
    CCombatDatabase* m_pCombatDb;
    CCombatDatabase* GetCombatDb() { return m_pCombatDb; }
};

extern CAppGlobal* g_pApp;

class CPlayerCamera {
public:
    int m_nPad00[20];
    int m_nField50;

    void ResetCamera();
};

class CPlayerObject {
public:
    int m_nPad00[1119];
    CPlayerCamera* m_pCamera;
    CPlayerCamera* GetCamera() { return m_pCamera; }

    void SetCombatFlag(int bVal);
};

class CAnimLayer {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual bool HasAnimation(const char* szName, int nA, int nB);
};

class CModelController {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAnimLayer* GetAnimLayer(int nLayerId);
};

class CWeaponController {
public:
    void SetWeaponState(int nState);
};

class CStanceData {
public:
    int m_nPad00[30];
    int m_nField78;
    int GetField78() { return m_nField78; }

    void ResetStance();
};

class CCreature {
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
    virtual CPlayerObject* GetPlayerObject();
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
    virtual CModelController* GetModelController();

    int m_nPad04;
    CObjectId m_oidSelf;
    int m_nPad0C[314];
    short m_nPad4F4;
    short m_nField4F6;
    int m_nPad4F8[31];
    CWeaponController* m_pWeaponCtrl;
    int m_nPad578[4];
    int m_bFlag588;
    int m_nPad58C[37];
    CStanceData* m_pStanceData;

    void AddEvent(int nType, int nA, int nB, float fVal);
    int HasState(int nState);
    void SetCombatFlag(int nFlag);
    void ClearCombatState();
    void SetMovementLock(int nA, int nB, int nC);
    void OnFlag588(int nVal);
    CStanceData* GetStanceData() { return m_pStanceData; }
};

class CCombatQueueEntry {
public:
    int m_nMoveId;
    int m_nPad04;
    int m_nStyleId;
    int m_nPad0C[5];
    int m_nMoveType;
    int m_nPad24;
    int m_bIsTransition;
    int m_nPad2C;
    int m_bFlag30;
    int m_nPad34;
    int m_bFlag38;
    int m_nPad3C;
};

class CCombatQueue {
public:
    CCombatQueueEntry m_arrEntries[10];
    CCombatQueueEntry m_CurrentEntry;
    int m_nPad2C0;
    int m_nHeadIndex;

    int GetCurrentMoveType() { return m_CurrentEntry.m_nMoveType; }
    int GetCurrentMoveId() { return m_CurrentEntry.m_nMoveId; }
    int GetCurrentStyleId() { return m_CurrentEntry.m_nStyleId; }
    int GetIsTransition() { return m_CurrentEntry.m_bIsTransition; }
    int GetCount();
    void PopFront();
    void PushMove(int nMoveId, int nA, int nB, int nC);
    void PushDefaultMove();

    __forceinline CCombatQueueEntry* GetCurrentEntry() {
        return &m_arrEntries[m_nHeadIndex];
    }

    __forceinline int GetNextIndex() {
        return (m_nHeadIndex + 1 < 10) ? (m_nHeadIndex + 1) : 0;
    }
};

class CCombatController {
public:
    CCreature* m_pOwner;
    int m_nPad04;
    int m_nFlag08;
    int m_nPad0C;
    int m_nFlag10;
    CCombatQueue m_Queue;
    int m_nPad2DC[17];
    int m_nField320;
    int m_nField324;
    unsigned char m_bField328;
    unsigned char m_nPad329[7];
    int m_bField330;
    int m_bField334;

    void TriggerSpecial(int nVal, unsigned char bFlag);
    void EndCurrentAction();
    int CanPerformMove(int nMoveId);
    void FinishMove(int nMoveId, int nParam2, int bKeepAnim);
    void ResetCombo(int nA, int nB);
    void StartNextMove(int bBlend, float fBlendTime);

    void OnAnimationFinished(const char* szAnimName, int nParam2);
};

void CCombatController::OnAnimationFinished(const char* szAnimName, int nParam2) {
    int nMoveType = m_Queue.GetCurrentMoveType();
    int nCurrentMoveId = m_Queue.GetCurrentMoveId();

    if (nMoveType != 14) {
        if (nCurrentMoveId == -1) {
            return;
        }

        const char* szExpected = g_pApp->GetCombatDb()->GetMoveAnimName(nCurrentMoveId, m_Queue.GetCurrentStyleId());
        CExoStringLocal sFormatted;
        int bSpecialFlag = 0;
        int bIsMoveTypeZero = (m_Queue.GetCurrentMoveType() == 0) ? 1 : 0;

        if (m_Queue.GetIsTransition() != 0) {
            sFormatted.Format("%s%s", szExpected, "tran");
            szExpected = sFormatted.CStr();
        }

        if (szExpected != 0 && strlen(szAnimName) >= 4) {
            const char* szSuffix = szAnimName + 4;
            if (strcmp(szSuffix, szExpected) == 0) {

        g_pApp->m_pCombatDb->ClearAnimState(m_pOwner->m_oidSelf);

        int nNextMoveType = m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveType;

        if (m_bField330 != 0) {
            m_pOwner->GetPlayerObject()->SetCombatFlag(0);
            m_bField330 = 0;
        }

        switch (nMoveType) {
        case 1:
            if (nNextMoveType != 1) {
                m_pOwner->AddEvent(6, 0, -1, 2.0f);
                if (m_pOwner->HasState(16) != 0 && m_pOwner->HasState(29) == 0) {
                    TriggerSpecial(m_nField324, m_bField328);
                }
                m_pOwner->m_nField4F6 = (short)m_pOwner->GetStanceData()->GetField78();
            }
            break;

        case 5:
        case 6:
            if (nNextMoveType != 6 && nNextMoveType != 5) {
                m_pOwner->m_pWeaponCtrl->SetWeaponState(0);
                EndCurrentAction();
            }
            break;

        case 7:
        case 8:
            if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveType != 8 && m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveType != 7) {
                EndCurrentAction();
            }
            break;

        case 2:
            m_pOwner->AddEvent(6, 0, -1, 2.0f);
            m_pOwner->SetCombatFlag(1);
            break;

        case 4:
            if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveType != 4 && m_pOwner->HasState(8) != 0) {
                m_pOwner->ClearCombatState();
            }
            break;

        case 9:
            m_nField320 = 0;
            break;

        case 10:
            if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveType != 10) {
                m_pOwner->AddEvent(24, 0, -1, 2.0f);
                if (m_pOwner->GetPlayerObject() == 0) {
                    m_pOwner->m_pStanceData->ResetStance();
                }
            }
            break;

        case 11:
            if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveId != 11) {
                m_pOwner->AddEvent(27, 0, -1, 2.0f);
                bSpecialFlag = 1;
                m_pOwner->AddEvent(93, 0, -1, 2.0f);
                m_pOwner->SetMovementLock(0, 1, 1);
            }
            break;

        case 0:
            if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveId == -1) {
                m_bField334 = 0;
            }
            m_pOwner->AddEvent(48, 0, -1, 2.0f);
            break;

        case 18:
            if (m_pOwner->GetPlayerObject() != 0) {
                m_pOwner->GetPlayerObject()->GetCamera()->ResetCamera();
                m_pOwner->GetPlayerObject()->GetCamera()->m_nField50 = 0;
                if (m_pOwner->m_bFlag588 != 0) {
                    m_pOwner->OnFlag588(1);
                }
            }
            break;

        default:
            break;
        }

        if (strncmp(&szAnimName[strlen(szAnimName) - 4], "tran", 4) != 0) {
            m_nFlag08 = 1;
            if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_bFlag30 == 0) {
                if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveType != 14) {
                    if (CanPerformMove(11) != 0) {
                        m_Queue.PushMove(11, 0, 0, 1);
                    } else if (CanPerformMove(2) != 0) {
                        m_Queue.PushMove(2, 0, 0, 1);
                    } else {
                        m_Queue.PushDefaultMove();
                    }

                    if (m_pOwner->GetPlayerObject() != 0) {
                        g_pApp->GetCombatDb()->GetCameraData()->m_nField08 = 200;
                    }
                }

                if (m_Queue.m_arrEntries[m_Queue.GetNextIndex()].m_nMoveId == -1 && m_nFlag08 > 0) {
                    m_nFlag10 = 1;
                }
            }
        }

        if (m_Queue.GetCurrentEntry()->m_bFlag38 == 0) {
            m_pOwner->AddEvent(93, 0, -1, 2.0f);
            m_pOwner->SetMovementLock(0, 1, 0);
        }

        if (m_Queue.GetCount() <= 1) {
            unsigned int nCopyLen = strlen(szAnimName) - 4;
            if (nCopyLen >= 63) {
                nCopyLen = 63;
            }
            char szBuffer[64];
            strncpy(szBuffer, szSuffix, nCopyLen);
            szBuffer[nCopyLen] = '\0';

            int bKeepAnim = (
                (m_pOwner->GetModelController() != 0 &&
                 m_pOwner->GetModelController()->GetAnimLayer(255) != 0 &&
                 m_pOwner->GetModelController()->GetAnimLayer(255)->HasAnimation(szBuffer, 0, 0)) ||
                (m_pOwner->GetModelController()->GetAnimLayer(254) != 0 &&
                 m_pOwner->GetModelController()->GetAnimLayer(254)->HasAnimation(szBuffer, 0, 0))
            ) ? 1 : 0;

            FinishMove(nCurrentMoveId, nParam2, bKeepAnim);
        } else {
            m_Queue.PopFront();
            if (bSpecialFlag != 0) {
                ResetCombo(0, 0);
            }
            if (m_Queue.GetCount() == 0) {
                FinishMove(nCurrentMoveId, nParam2, 0);
            } else if (m_Queue.m_CurrentEntry.m_bFlag30 == 0 && bIsMoveTypeZero != 0) {
                StartNextMove(1, 0.25f);
            } else {
                StartNextMove(0, 0.0f);
            }
        }
            }
        }
    } else {
        switch (m_Queue.GetCurrentEntry()->m_nMoveId) {
        case 3:
            if (strlen(szAnimName) <= 4) {
                return;
            }
            if (strncmp(szAnimName + 4, "cturnr", 6) != 0 && strncmp(szAnimName + 4, "cturnl", 6) != 0) {
                return;
            }
            // fall through
        case 4:
            if (m_Queue.GetCount() <= 1) {
                FinishMove(nCurrentMoveId, nParam2, 0);
            } else {
                m_Queue.PopFront();
                StartNextMove(0, 0.0f);
            }
            break;
        }
    }
}
