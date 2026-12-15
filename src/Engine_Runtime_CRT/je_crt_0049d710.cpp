// Function: je_crt_0049d710
// Address:  0x0049d710 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:39:40.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049d710
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetQuestXP (VA 0x0049D710, __thiscall, 338 bytes) implements the NWScript virtual machine command that looks up a quest's experience point reward from QuestXP.2DA (table index 0x22) by quest tag string.
 * 
 * Parameters & Key Struct Fields:
 * - nCommandId, nParameters (int, int): Standard NWScript VM command handler parameters (unused in body, ret 0x8).
 * - g_pGameEngine+0x9C (CVirtualMachine*): Script VM providing StackPopString (0x00694AF0) and StackPushInteger (0x00694940).
 * - g_pRules+0x00 (CTwoDAManager*): 2DA table array (+0x04 m_nNumTables, +0x0C m_pTables); slot 0x22 (offset 0x88) holds QuestXP.2DA.
 * - g_pExoBase+0x08 (CAssertHandler*): Assertion/logging handler invoked on array bounds check (exobase.h line 0x72B) and missing table ("No QuestXP.2DA file.", vmachinecommands.cpp line 0x2C09).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a 12-byte CExoString sQuestTag, initializes nXP = 0, and pops sQuestTag from the VM stack; returns -100 (0xFFFFFF9C, stack underflow) on failure.
 * 2. Indexes g_pRules->m_pTwoDAManager->GetTableAt(0x22) with inline bounds assertion (m_nNumTables <= 0x22).
 * 3. If the 2DA pointer is non-null, constructs CExoString sCol("XP") and calls GetINTEntry(sQuestTag, sCol, &nXP) (0x00658570); otherwise logs "No QuestXP.2DA file." via 0x005A3290.
 * 4. Pushes nXP onto the VM stack; returns -99 (0xFFFFFF9D, stack overflow) on failure or 0 on success.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 0x1C-byte SEH-protected local frame (4-byte nXP + two 12-byte CExoStrings) with EH states 0 (sQuestTag) and 1 (sCol), and duplicates CExoString::~CExoString() teardown across the three return paths.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocationTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

class CAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
    void LogAssert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssertHandler; // 0x8
};

class CTwoDA {
public:
    int GetINTEntry(const CExoString& sRow, const CExoString& sColumn, int* pOutValue);
};

class CTwoDAManager {
public:
    unsigned char m_pad00[0x4];
    int m_nNumTables;    // 0x4
    unsigned char m_pad08[0x4];
    CTwoDA** m_pTables;  // 0xc

    CTwoDA* GetTableAt(int nIndex);
};

inline CTwoDA* CTwoDAManager::GetTableAt(int nIndex) {
    extern CExoBase* g_pExoBase;
    if (m_nNumTables <= nIndex) {
        g_pExoBase->m_pAssertHandler->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pTables[nIndex];
}

class CRulesSystem {
public:
    CTwoDAManager* m_pTwoDAManager;
};

class CVirtualMachine {
public:
    int StackPopString(CExoString* pOutString);
    int StackPushInteger(int nValue);
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // 0x9c
};

extern CGameEngine* g_pGameEngine;
extern CRulesSystem* g_pRules;
extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetQuestXP(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetQuestXP(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
    CExoString sQuestTag;
    int nXP = 0;

    if (!pVM->StackPopString(&sQuestTag)) {
        return -100;
    }

    CTwoDA* pQuestXPTable = g_pRules->m_pTwoDAManager->GetTableAt(0x22);
    if (pQuestXPTable != 0) {
        CExoString sCol("XP");
        pQuestXPTable->GetINTEntry(sQuestTag, sCol, &nXP);
    } else {
        g_pExoBase->m_pAssertHandler->LogAssert(0x2c09, ".\\vmachinecommands.cpp", "No QuestXP.2DA file.");
    }

    if (!pVM->StackPushInteger(nXP)) {
        return -99;
    }

    return 0;
}
