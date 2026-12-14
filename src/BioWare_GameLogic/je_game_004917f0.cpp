// Function: je_game_004917f0
// Address:  0x004917f0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:19:37.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004917f0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandClearAllEffects (0x004917f0, 147 bytes) implements the NWScript virtual machine command ClearAllEffects, removing all active gameplay effects from the currently targeted script object and logging the outcome.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher holding m_bValidObject (+0x04, must equal 1) and m_oidObject (+0x08, target object ID).
 * - nCommandId (int), nParameters (int): Standard VM command handler parameters (unused, cleaned via ret 8).
 * - g_pExoBase (0x0076c588): Provides m_pDebugLog (+0x08) passed to WriteDebugLog (0x00654070).
 * - g_pAppManager (0x0076c924): Provides m_pServerExoApp (+0xa0) used to resolve object IDs via GetGameObject (0x004610b0).
 * - g_nLookupSuccessCode (0x006e8470): Byte constant representing successful object lookup.
 * 
 * Algorithm & Side Effects:
 * 1. Logs "ClearAllEffects\n".
 * 2. Checks m_bValidObject == 1; if valid, copies m_oidObject to a local and resolves it via g_pAppManager->m_pServerExoApp->GetGameObject(&oid, &pObject).
 * 3. If the lookup succeeds, calls pObject->RemoveAllEffects() (0x004d8b90), logs "RemoveAllEffects successful.\n", and returns 0.
 * 4. On invalid target or failed object lookup, logs "ClearAllEffects failed.\n" and returns 0.
 * 
 * Compiler & Codegen Notes:
 * - Allocates an 8-byte stack frame for oid ([esp+0x4]) and pObject ([esp+0x8]) and emits two separate return epilogues (success and failure).
 */

#include "je_common.h"

class CNWSObject {
public:
    void RemoveAllEffects();
};

class CServerExoApp {
public:
    unsigned char GetGameObject(unsigned long* pObjectId, CNWSObject** ppObject);
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    void* m_pDebugLog;
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;
extern unsigned char g_nLookupSuccessCode;
extern void __cdecl WriteDebugLog(void* pLog, const char* szFmt, ...);

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x04];
    int m_bValidObject;
    unsigned long m_oidObject;

    int ExecuteCommandClearAllEffects(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandClearAllEffects(int nCommandId, int nParameters) {
    WriteDebugLog(g_pExoBase->m_pDebugLog, "ClearAllEffects\n");
    if (m_bValidObject == 1) {
        unsigned long oid = m_oidObject;
        CNWSObject* pObject;
        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
        if (pServer->GetGameObject(&oid, &pObject) == g_nLookupSuccessCode) {
            pObject->RemoveAllEffects();
            WriteDebugLog(g_pExoBase->m_pDebugLog, "RemoveAllEffects successful.\n");
            return 0;
        }
    }
    WriteDebugLog(g_pExoBase->m_pDebugLog, "ClearAllEffects failed.\n");
    return 0;
}
