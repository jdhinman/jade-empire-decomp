// Function: je_crt_004a0270
// Address:  0x004a0270 (1053 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:12:10.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a0270
/*
 * Notes:
 * Engine_Runtime_CRT.cpp: sub_004a0270 (VA 0x004a0270, 1,053 bytes) implements the NWScript virtual machine quest/journal command handler CVirtualMachineCommands::ExecuteCommandSetQuestActive(int nCommandId, int nNumParams) (handling both standard quest state activation and command ID 0x404 which clears all prior active entries before activating the new entry). Calling convention: MSVC __thiscall (this in ECX, 2 stack arguments cleaned via ret 0x8: int32_t nCommandId and int32_t nNumParams; returns NWScript VM status code in EAX: 0 on success, -100 on StackPop failure, -99 on StackPush failure; 0xa0-byte local frame with C++ /EHsc SEH unwind). Struct layouts & callers/callees: accesses g_pApp->m_pVM (+0x9c: StackPopString je_crt_00653480/je_game_00424700, StackPopInteger, StackPushInteger), g_pApp->m_pClient (+0xa0: GetPlayer() -> CPlayer::m_pJournal at +0x7f0), and g_pApp->m_pGuiManager (+0xb4: GetPanel(0x44)->Trigger(1, 0, 0, 0, -1)). On CJournalManager, calls FindQuest(resRef) and AddQuest(resRef); on CJournalQuest (+0x38 m_nFlags bit 1 = updated/unread, +0x54 m_nNumEntries), iterates entries via GetEntry(i) / GetEntryById(nEntryId) (CJournalEntry +0x16 m_nFlags bit 1 = finished/terminal state, SetActive(0/1)). When a quest is newly added or cleared without prior notification, sets quest flag bit 1, builds a CJournalToast (m_fTime1=2.0f, m_fTime2=1.8f, m_fTime3=1.8f, m_pPlayer at +0x18, StrRef 0xb6fb), dispatches it through EventDispatcher::Send, and pings GUI panel 0x44. Edge cases & invariants: if AddQuest fails, formats an assertion string via CGameString::Format and reports source line 0x481a to g_pAssertSystem->m_pLogger before pushing bSuccess=0; if any existing entry on a non-newly-added quest already has bit 1 (finished) set, refuses to reactivate nEntryId. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: scoping int32_t bNotified inside `if (pJournal != 0)` tightens its live range under /G7 so VC7.1 keeps the exact 0xa0 SEH frame, emits Pentium-4 `add edi,1` / `add ebp,1` / `cmp mem,0` idioms, and matches all 264/264 instructions byte-for-byte.
 */

#include "je_common.h"

struct CGameString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CGameString();
    ~CGameString();
    const char* CStr();
    void Format(const char* fmt, ...);
};

struct CGameResRef {
    char m_resRef[16];

    CGameResRef();
    CGameResRef operator=(const CGameString& rhs);
};

struct CAssertLogger {
    void Report(int32_t line, const char* file, const char* msg);
};

struct CAssertSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    CAssertLogger* m_pLogger;
};

struct CGuiPanel {
    void Trigger(int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int32_t nId);
};

struct CPlayer;

struct CJournalToast {
    uint32_t m_nPad00;
    float m_fTime1;
    float m_fTime2;
    float m_fTime3;
    uint32_t m_nPad10;
    uint32_t m_nPad14;
    CPlayer* m_pPlayer;
    uint32_t m_aPad1C[15];

    CJournalToast();
    ~CJournalToast();
    void SetStrRef(int32_t nStrRef);
};

struct EventDispatcher {
    EventDispatcher() {}
    virtual ~EventDispatcher() {}
    void Send(CJournalToast* pToast);
};

struct CJournalEntry {
    uint32_t m_aPad00[5];
    uint16_t m_wPad14;
    uint8_t m_nFlags;
    uint8_t m_nPad17;

    void SetActive(int32_t bActive);
};

struct CJournalManager;

struct CPlayer {
    uint32_t m_aPad00[0x7f0 / 4];
    CJournalManager* m_pJournal;
};

struct CClientExoApp {
    CPlayer* GetPlayer();
};

struct CVirtualMachine {
    int32_t StackPopString(CGameString* pOut);
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPushInteger(int32_t nVal);
};

struct CGlobalApp {
    uint32_t m_aPad00[0x9c / 4];
    CVirtualMachine* m_pVM;
    CClientExoApp* m_pClient;
    uint32_t m_aPadA4[4];
    CGuiManager* m_pGuiManager;
};

extern CGlobalApp* g_pApp;
extern CAssertSystem* g_pAssertSystem;
extern const char g_szQuestErrorFmt[];
extern const char g_szSourceFile[];

struct CJournalQuest {
    uint32_t m_aPad00[0x38 / 4];
    uint8_t m_nFlags;
    uint8_t m_nPad39;
    uint16_t m_wPad3A;
    uint32_t m_aPad3C[6];
    int32_t m_nNumEntries;

    CJournalEntry* GetEntry(int32_t nIndex);
    CJournalEntry* GetEntryById(int32_t nEntryId);
};

struct CJournalManager {
    CJournalQuest* FindQuest(const CGameResRef& resRef);
    CJournalQuest* AddQuest(const CGameResRef& resRef);
};

struct CVirtualMachineCmdImplementer {
    int32_t ExecuteCommandSetQuestActive(int32_t nCommandId, int32_t nNumParams);
};

int32_t CVirtualMachineCmdImplementer::ExecuteCommandSetQuestActive(int32_t nCommandId, int32_t nNumParams) {
    CGameString sQuestTag;
    CGameResRef resRef;
    int32_t nEntryId;
    int32_t bSuccess = 0;
    int32_t bJustAdded = 0;

    CVirtualMachine* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopString(&sQuestTag)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nEntryId)) {
        return -100;
    }

    int32_t bClearEntries = 0;
    if (nCommandId == 0x404) {
        bClearEntries = 1;
    }

    resRef = sQuestTag;

    if (g_pApp->m_pClient != 0 && g_pApp->m_pClient->GetPlayer() != 0) {
        CJournalManager* pJournal = g_pApp->m_pClient->GetPlayer()->m_pJournal;
        if (pJournal != 0) {
            int32_t bNotified = 0;
            CJournalQuest* pQuest = pJournal->FindQuest(resRef);
            if (pQuest == 0) {
                pQuest = pJournal->AddQuest(resRef);
                if (pQuest == 0) {
                    CGameString sError;
                    sError.Format(g_szQuestErrorFmt, sQuestTag.CStr());
                    CAssertLogger* pLogger = g_pAssertSystem->m_pLogger;
                    pLogger->Report(0x481a, g_szSourceFile, sError.CStr());
                    goto push_result;
                }
                pQuest->m_nFlags |= 2;
                bNotified = 1;
                bJustAdded = 1;
                {
                    CJournalToast toast;
                    toast.m_pPlayer = g_pApp->m_pClient->GetPlayer();
                    toast.m_fTime1 = 2.0f;
                    toast.m_fTime2 = 1.8f;
                    toast.m_fTime3 = 1.8f;
                    toast.SetStrRef(0xb6fb);
                    EventDispatcher().Send(&toast);
                    if (g_pApp->m_pGuiManager->GetPanel(0x44)) {
                        g_pApp->m_pGuiManager->GetPanel(0x44)->Trigger(1, 0, 0, 0, -1);
                    }
                }
            }

            if (bClearEntries != 0) {
                for (int32_t i = 0; i < pQuest->m_nNumEntries; ++i) {
                    CJournalEntry* pEntry = pQuest->GetEntry(i);
                    if (pEntry != 0) {
                        pEntry->SetActive(0);
                    }
                }
                if (bNotified == 0) {
                    pQuest->m_nFlags |= 2;
                    CJournalToast toast;
                    toast.m_pPlayer = g_pApp->m_pClient->GetPlayer();
                    toast.m_fTime1 = 2.0f;
                    toast.m_fTime2 = 1.8f;
                    toast.m_fTime3 = 1.8f;
                    toast.SetStrRef(0xb6fb);
                    EventDispatcher().Send(&toast);
                    if (g_pApp->m_pGuiManager->GetPanel(0x44)) {
                        g_pApp->m_pGuiManager->GetPanel(0x44)->Trigger(1, 0, 0, 0, -1);
                    }
                }
            }

            int32_t bHasFinished = 0;
            if (bJustAdded == 0) {
                for (int32_t i = 0; !bHasFinished && i < pQuest->m_nNumEntries; ++i) {
                    CJournalEntry* pEntry = pQuest->GetEntry(i);
                    bHasFinished = bHasFinished || (pEntry != 0 && (pEntry->m_nFlags & 2));
                }
            }

            if (!bHasFinished) {
                CJournalEntry* pEntry = pQuest->GetEntryById(nEntryId);
                if (pEntry != 0) {
                    pEntry->SetActive(1);
                    bSuccess = 1;
                }
            }
        }
    }

push_result:
    if (!pVM->StackPushInteger(bSuccess)) {
        return -99;
    }
    return 0;
}
