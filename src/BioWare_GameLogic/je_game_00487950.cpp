// Function: je_game_00487950
// Address:  0x00487950 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:56:02.752Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487950
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetQuestFailed (BioWare_GameLogic.cpp / vmachinecommands.cpp, VA 0x00487950) implements the NWScript GetQuestFailed() VM command, querying the active module's quest journal for a named quest and returning whether its failed flag is set.
 * 
 * Parameters & Key Offsets:
 * - this (CNWVirtualMachineCommands*): unused directly; retrieves CVirtualMachine* from g_pAppManager->m_pVirtualMachine (+0x9c) and CClientExoApp* at +0xa0.
 * - nCommandId, nParameters (int): standard NWScript VM command handler parameters (ret 0x8).
 * - CModule::m_pQuestJournal at +0x7f0; CQuestEntry::m_nFlags (unsigned char) at +0x38 (bit 0x08 indicates failed status); CExoBase::m_pDebug at +0x8.
 * 
 * Algorithm & Side Effects:
 * - Pops the quest tag string via StackPopString(&sQuestTag), returning -100 (stack underflow) on failure.
 * - Converts sQuestTag to a 16-byte CQuestResRef via operator=(const CVMString&) (triggering /GS stack cookie protection).
 * - Checks g_pAppManager->m_pClientApp, GetModule(), and pModule->m_pQuestJournal; looks up the entry with FindQuest(&resQuest).
 * - If found, sets bFailed = ((pEntry->m_nFlags & 8) == 8); otherwise formats an error message into a local CVMString (SEH state 1) and logs it to g_pExoBase->m_pDebug->WriteToErrorFile(13429, ".\\vmachinecommands.cpp", ...).
 * - Pushes bFailed via StackPushInteger(bFailed), returning -99 (stack overflow) on failure or 0 on success.
 */

#include "je_common.h"

class CVMString {
public:
    unsigned char m_data[0xc];

    CVMString();
    ~CVMString();
    const char* CStr();
    void __cdecl Format(const char* sFormat, ...);
};

class CQuestResRef {
public:
    char m_resRef[16];

    CQuestResRef();
    CQuestResRef operator=(const CVMString& sSource);
};

class CQuestEntry {
public:
    unsigned char m_pad00[0x38];
    unsigned char m_nFlags;
};

class CQuestJournal {
public:
    CQuestEntry* FindQuest(CQuestResRef* pResRef);
};

class CModule {
public:
    unsigned char m_pad00[0x7f0];
    CQuestJournal* m_pQuestJournal;
};

class CClientExoApp {
public:
    CModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopString(CVMString* pOutString);
    int StackPushInteger(int nValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;
};

class CExoDebug {
public:
    void WriteToErrorFile(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetQuestFailed(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetQuestFailed(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CVMString sQuestTag;
    CQuestResRef resQuest;
    int bFailed = 0;

    if (!pVM->StackPopString(&sQuestTag)) {
        return -100;
    }

    resQuest = sQuestTag;

    if (g_pAppManager->m_pClientApp && g_pAppManager->m_pClientApp->GetModule()) {
        CModule* pModule = g_pAppManager->m_pClientApp->GetModule();
        if (pModule->m_pQuestJournal) {
            CQuestEntry* pEntry = pModule->m_pQuestJournal->FindQuest(&resQuest);
            if (pEntry) {
                bFailed = ((pEntry->m_nFlags & 8) == 8);
            } else {
                CVMString sError;
                sError.Format("ExecuteCommandGetQuestFailed(): Quest \"%s\" Not Found!\n", sQuestTag.CStr());
                CExoDebug* pDebug = g_pExoBase->m_pDebug;
                pDebug->WriteToErrorFile(13429, ".\\vmachinecommands.cpp", sError.CStr());
            }
        }
    }

    if (!pVM->StackPushInteger(bFailed)) {
        return -99;
    }

    return 0;
}
