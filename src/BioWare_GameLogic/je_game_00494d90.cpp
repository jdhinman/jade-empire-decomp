// Function: je_game_00494d90
// Address:  0x00494d90 (387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:44:55.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494d90
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetQuestActive(int nCommandId, int nParameters) (from `.\vmachinecommands.cpp`) implements the NWScript VM command `SetQuestActive(string sQuestTag, int bActive)` in Jade Empire's game logic.
 * 
 * Parameters & Layout:
 * - `g_pAppManager` (0x76c924): holds `CVirtualMachine*` at +0x9c and `CServerExoApp*` at +0xa0.
 * - `CModule`: returned by `CServerExoApp::GetModule()`, holds `CQuestManager*` at +0x7f0.
 * - `CQuest`: stores a bitfield byte at +0x38 where bit 1 (mask `0x2`) is `m_bActive`.
 * - `g_pExoBase` (0x76c588): holds `CExoDebug*` at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a 12-byte `CExoString sQuestTag` and a 16-byte `CResRef resQuest`, then pops the quest tag string and integer active flag from the VM stack; if either pop fails, returns `-100` (`0xffffff9c`, stack underflow).
 * 2. Assigns `resQuest = sQuestTag` via `CResRef::operator=(const CExoString&)` (returning `CResRef` by value).
 * 3. If `m_pServerExoApp`, `GetModule()`, and `m_pQuestManager` are all non-null, looks up `CQuest* pQuest = pModule->m_pQuestManager->GetQuest(resQuest)`.
 * 4. If found, updates bit 1 at `pQuest + 0x38` to `(bActive == 1)` via `SetActive(bActive == 1)`. Otherwise formats `"ExecuteCommandSetQuestActive(): Quest \"%s\" Not Found"` into a local `CExoString` and logs a warning at line `0x5ba4`.
 * 5. Destroys `sQuestTag` and returns 0.
 * 
 * Codegen Notes:
 * Separate `if` early returns keep the `-100` return inline, `SetActive(int)` emits `xor ecx, ecx; cmp [esp+0x10], 1; sete cl; add cl, cl`, and the 16-byte `CResRef` triggers the `/GS` cookie in the 0x34-byte SEH frame.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocatorId;

    CExoString();
    ~CExoString();
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CExoString& sSource);
};

class CExoDebug {
public:
    void Warning(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CQuest {
public:
    unsigned char m_pad00[0x38];
    unsigned char m_bFlag0 : 1;
    unsigned char m_bActive : 1;

    void SetActive(int bVal) { m_bActive = bVal; }
};

class CQuestManager {
public:
    CQuest* GetQuest(const CResRef& resQuest);
};

class CModule {
public:
    unsigned char m_pad000[0x7f0];
    CQuestManager* m_pQuestManager;
};

class CServerExoApp {
public:
    CModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopString(CExoString* pValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetQuestActive(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetQuestActive(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoString sQuestTag;
    CResRef resQuest;
    int bActive;

    if (!pVM->StackPopString(&sQuestTag)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bActive)) {
        return -100;
    }

    resQuest = sQuestTag;

    if (g_pAppManager->m_pServerExoApp && g_pAppManager->m_pServerExoApp->GetModule()) {
        CModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
        if (pModule->m_pQuestManager) {
            CQuest* pQuest = pModule->m_pQuestManager->GetQuest(resQuest);
            if (pQuest) {
                pQuest->SetActive(bActive == 1);
            } else {
                CExoString sWarning;
                sWarning.Format("ExecuteCommandSetQuestActive(): Quest \"%s\" Not Found", sQuestTag.CStr());
                CExoDebug* pDebug = g_pExoBase->m_pExoDebug;
                pDebug->Warning(0x5ba4, ".\\vmachinecommands.cpp", sWarning.CStr());
            }
        }
    }

    return 0;
}
