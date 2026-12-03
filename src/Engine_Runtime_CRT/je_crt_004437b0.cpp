// Function: je_crt_004437b0
// Address:  0x004437b0 (604 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:13:14.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004437b0
/*
 * Notes:
 * Function sub_004437b0 (je_crt_004437b0, Engine_Runtime_CRT.cpp) is a __thiscall method on the character/combat ActionController that dispatches and enqueues incoming ActionEvent requests (types 0, 1, 2, 3; returning 0 for out-of-range types and 1 on success). Key struct layouts: ActionController holds OwnerObject* m_pOwner at +0x00, an embedded ActionQueue at +0x14 containing 10 fixed 0x40-byte ActionEntry slots (+0x00 m_nType, +0x04 m_nField04, +0x08 m_nField08, +0x0C uint8_t m_nField0C, +0x20 m_nState), and an int m_nFlag33C guard flag at +0x33C. GlobalManager exposes m_nFlag3C at +0x3C and SubMgrAC* at +0xAC (whose SubMgr0C* at +0x0C receives cancel notifications via je_ai_0044b660). Behavior by event type: cases 0 and 1 append directly to m_queue (je_crt_00435ec0). Case 2 checks for an active type-2 entry via FindByType(2) (je_crt_00435cc0), saves its entry ID, and interrupts it (je_crt_004430f0(1, 0)). If m_pOwner vtable slot +0x28 is non-zero and FindByType(0xB) finds a slot, it queries capabilities 1 and 0x1B (je_game_004b81f0), constructs a 12-byte stack string (je_crt_006534b0 / je_render_005a1a50, triggering standard /EHsc fs:0x0 SEH frame state 0/-1), queries the 2DA table via (*g_ppRules)->Get2DA()->GetINTEntry, and logs/interrupts if the lookup is not -1 and both capabilities are active. It then sets m_nFlag33C=1 if g_pGlobal->m_nFlag3C is set and CheckUIState() (je_ui_0043fa50) returns 0, coalesces into an existing pending (m_nState==0xE, m_nType==2) slot or appends to m_queue, and notifies AI cancellation if a prior type-2 entry was interrupted. Case 3 coalesces m_nField04 into an existing pending (m_nState==0xE, m_nType==3) slot or appends. Finally, if m_nFlag33C==0, g_pGlobal->m_nFlag3C==0, and m_queue.GetCount()==1 (je_crt_00435b50), it triggers ProcessQueue(0, 0) (je_crt_004424d0). ABI/codegen notes: MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) shrink-wraps ebx (case 2) and ebp (capability branch), allocates a 0x14-byte local frame (nVal -0x20, nSavedId -0x1C, 12-byte ExoStr -0x18), and matches all register assignments once the rules/global receivers are bound in local pointers and callees return int.
 */

#include "je_common.h"

struct ActionEvent {
    int m_nType;
    int m_nField04;
    int m_nField08;
    uint8_t m_nField0C;
};

struct ActionEntry {
    int m_nType;
    int m_nField04;
    int m_nField08;
    uint8_t m_nField0C;
    uint8_t m_pad0D[0x13];
    int m_nState;
    uint8_t m_pad24[0x1C];
};

struct ActionQueue {
    ActionEntry m_entries[10];

    int FindByType(int nType);
    int Add(ActionEvent* pEvent);
    int GetCount();
};

struct OwnerObject {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int IsActive();

    int CheckCapability(int nCap);
};

struct ExoStr {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    ExoStr(const char* sz);
    ~ExoStr();
};

struct TwoDA {
    int GetINTEntry(int nRow, const ExoStr& sCol, int* pOut);
};

struct Rules {
    TwoDA* Get2DA();
};

struct SubMgr0C {
    int NotifyCancel(int nActionId, OwnerObject* pOwner);
};

struct SubMgrAC {
    uint8_t m_pad00[0x0C];
    SubMgr0C* m_pSub0C;
};

struct GlobalManager {
    uint8_t m_pad00[0x3C];
    int m_nFlag3C;
    uint8_t m_pad40[0x6C];
    SubMgrAC* m_pSubAC;
};

extern Rules** g_ppRules;
extern GlobalManager* g_pGlobal;
extern "C" void __cdecl LogRenderEvent(const char* szMsg);

struct ActionController {
    OwnerObject* m_pOwner;
    uint8_t m_pad04[0x10];
    ActionQueue m_queue;
    uint8_t m_pad294[0xA8];
    int m_nFlag33C;

    int InterruptAction(int a, int b);
    int CheckUIState();
    int ProcessQueue(int a, int b);

    int sub_004437b0(ActionEvent* pEvent);
};

int ActionController::sub_004437b0(ActionEvent* pEvent) {
    switch (pEvent->m_nType) {
    case 2: {
        int nSavedId = -1;
        int nIdx = m_queue.FindByType(2);
        if (nIdx != -1) {
            nSavedId = m_queue.m_entries[nIdx].m_nType;
            InterruptAction(1, 0);
        }
        if (m_pOwner->IsActive() && m_queue.FindByType(0xB) != -1) {
            int nCap1 = m_pOwner->CheckCapability(1);
            int nCap1B = m_pOwner->CheckCapability(0x1B);
            int nRow = pEvent->m_nField08;
            int nVal = 0;
            {
                ExoStr sCol("col");
                Rules* pRules = *g_ppRules;
                pRules->Get2DA()->GetINTEntry(nRow, sCol, &nVal);
            }
            if (nVal != -1 && nCap1B && nCap1) {
                LogRenderEvent("msg");
                InterruptAction(1, 0);
            }
        }
        if (g_pGlobal->m_nFlag3C != 0 && !CheckUIState()) {
            m_nFlag33C = 1;
        }
        for (int i = 0; i < 10; ++i) {
            if (m_queue.m_entries[i].m_nState == 0xE && m_queue.m_entries[i].m_nType == 2) {
                m_queue.m_entries[i].m_nField08 = pEvent->m_nField08;
                m_queue.m_entries[i].m_nField0C = pEvent->m_nField0C;
                m_queue.m_entries[i].m_nField04 = pEvent->m_nField04;
                goto done_case2_add;
            }
        }
        m_queue.Add(pEvent);
    done_case2_add:
        if (nSavedId != -1) {
            GlobalManager* pMgr = g_pGlobal;
            pMgr->m_pSubAC->m_pSub0C->NotifyCancel(nSavedId, m_pOwner);
            if (m_nFlag33C == 0 && g_pGlobal->m_nFlag3C == 0) {
                ProcessQueue(0, 0);
            }
        }
        break;
    }
    case 3: {
        for (int i = 0; i < 10; ++i) {
            if (m_queue.m_entries[i].m_nState == 0xE && m_queue.m_entries[i].m_nType == 3) {
                m_queue.m_entries[i].m_nField04 = pEvent->m_nField04;
                goto done_switch;
            }
        }
        m_queue.Add(pEvent);
        break;
    }
    case 0:
    case 1:
        m_queue.Add(pEvent);
        break;
    default:
        return 0;
    }

done_switch:
    if (m_nFlag33C == 0 && g_pGlobal->m_nFlag3C == 0 && m_queue.GetCount() == 1) {
        ProcessQueue(0, 0);
    }
    return 1;
}
