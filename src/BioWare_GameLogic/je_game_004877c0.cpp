// Function: je_game_004877c0
// Address:  0x004877c0 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:58:03.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004877c0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetQuestComplete implements the Aurora NWScript VM command GetQuestComplete(string sQuestTag), querying the active module's quest manager and pushing a boolean completion integer onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - nCommandId, nParameters (int32_t, unused in body, ret 0x8).
 * - g_pAppManager (+0x9C = m_pVirtualMachine, +0xA0 = m_pServerExoApp); CSWSModule::m_pQuestManager at +0x7F0; CQuestEntry::m_nFlags (uint8_t) at +0x38 (bit 0x04 = quest completed).
 * - Local CExoStr is 12 bytes (char* m_sString, uint32_t m_nBufferLength, int32_t m_nHash) and CExoResRef is 16 bytes (char m_resRef[16], triggering /GS security cookie).
 * 
 * Algorithm & Side Effects:
 * 1. Pops sQuestTag via pVM->StackPopString(&sQuestTag); returns -100 (0xFFFFFF9C) on stack underflow.
 * 2. Converts sQuestTag to CExoResRef via operator=(const CExoStr&) (0x6550E0, returning CExoResRef by value).
 * 3. If g_pAppManager->m_pServerExoApp, its GetModule(), and GetModule()->GetQuestManager() are non-null, calls FindQuest(resQuestTag) (0x459F80).
 * 4. If found, sets bComplete = 1 when (pQuest->m_nFlags & 0x04) == 0x04 else 0. If not found, formats 'ExecuteCommandGetQuestComplete(): Quest "%s" Not Found!\n' into a local CExoStr and logs it via g_pLogManager->GetLogHandler()->LogWarning(0x3443, ".\\vmachinecommands.cpp", sError.CStr()).
 * 5. Pushes bComplete via pVM->StackPushInteger(bComplete), returning -99 (0xFFFFFF9D) on failure or 0 on success.
 * 
 * Compiler Codegen Notes:
 * - 12-byte CExoStr matches sub esp, 0x30 and all stack slots; GetLogHandler() triggers esi shrink-wrapping inside the error branch; GetQuestManager() keeps pQuestMgr in ecx; and the explicit if/else on (m_nFlags & 4) == 4 emits xor edx,edx; and cl,4; cmp cl,4; sete dl.
 */

#include "je_common.h"

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nHash;

    CExoStr();
    ~CExoStr();
    const char* CStr() const;
    void Format(const char* szFormat, ...);
};

class CExoResRef {
public:
    char m_resRef[16];

    CExoResRef();
    CExoResRef operator=(const CExoStr& sSource);
};

class CQuestEntry {
public:
    unsigned char m_pad00[0x38];
    uint8_t m_nFlags;
};

class CQuestManager {
public:
    CQuestEntry* FindQuest(const CExoResRef& resQuestTag);
};

class CSWSModule {
public:
    unsigned char m_pad00[0x7f0];
    CQuestManager* m_pQuestManager;

    CQuestManager* GetQuestManager() { return m_pQuestManager; }
};

class CServerExoAppInternal {
public:
    CSWSModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopString(CExoStr* pOutString);
    int StackPushInteger(int32_t nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoAppInternal* m_pServerExoApp;
};

class CExoLogHandler {
public:
    void LogWarning(int nLine, const char* szFile, const char* szMessage);
};

class CExoLogManager {
public:
    unsigned char m_pad00[0x8];
    CExoLogHandler* m_pLogHandler;

    CExoLogHandler* GetLogHandler() { return m_pLogHandler; }
};

extern CAppManager* g_pAppManager;
extern CExoLogManager* g_pLogManager;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetQuestComplete(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandGetQuestComplete(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoStr sQuestTag;
    CExoResRef resQuestTag;
    int32_t bComplete = 0;

    if (!pVM->StackPopString(&sQuestTag)) {
        return -100;
    }

    resQuestTag = sQuestTag;

    if (g_pAppManager->m_pServerExoApp != 0 &&
        g_pAppManager->m_pServerExoApp->GetModule() != 0)
    {
        CQuestManager* pQuestMgr = g_pAppManager->m_pServerExoApp->GetModule()->GetQuestManager();
        if (pQuestMgr != 0) {
            CQuestEntry* pQuest = pQuestMgr->FindQuest(resQuestTag);
            if (pQuest != 0) {
                if ((pQuest->m_nFlags & 0x4) == 0x4) {
                    bComplete = 1;
                } else {
                    bComplete = 0;
                }
            } else {
                CExoStr sError;
                sError.Format("ExecuteCommandGetQuestComplete(): Quest \"%s\" Not Found!\n", sQuestTag.CStr());
                g_pLogManager->GetLogHandler()->LogWarning(0x3443, ".\\vmachinecommands.cpp", sError.CStr());
            }
        }
    }

    if (!pVM->StackPushInteger(bComplete)) {
        return -99;
    }
    return 0;
}
