// Function: je_game_00480a20
// Address:  0x00480a20 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:40:31.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480a20
/*
 * Notes:
 * This NWScript command handler implements a module-level resource trigger command. It pops a single CExoString argument from the virtual machine stack via g_pEngine->GetVM()->StackPopString(&sName); if the pop fails, it returns VM error code -100 (0xffffff9c). Otherwise, it assigns the string to a 16-byte CResRef buffer (protected by /GS security cookie) via CResRef::operator=(const CExoString&), which returns a temporary CResRef by value. It then checks g_pEngine->GetSubA0() and its active CModule* via GetModule(); if both are non-null, it retrieves the module subsystem pointer at offset +0x7f0 (m_pSub7F0), searches for the entry matching the CResRef via FindEntry(resRef), and invokes Trigger() on the returned entry before returning 0. Modders can hook FindEntry or Trigger to intercept or extend script-driven module events.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct CResRef {
    char m_szResRef[16];

    CResRef();
    CResRef operator=(const CExoString& rhs);
};

struct CEntry {
    void Trigger();
};

struct CSub7F0 {
    CEntry* FindEntry(const CResRef& resRef);
};

struct CModule {
    char m_pad0[0x7f0];
    CSub7F0* m_pSub7F0;
};

struct CSubA0 {
    CModule* GetModule();
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CVirtualMachine* GetVM() { return m_pVM; }
    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CExoString sName;
    CResRef resRef;
    CVirtualMachine* pVM = g_pEngine->GetVM();
    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    resRef = sName;
    CSubA0* pSub = g_pEngine->GetSubA0();
    if (pSub != 0 && pSub->GetModule() != 0) {
        CModule* pMod = g_pEngine->GetSubA0()->GetModule();
        if (pMod->m_pSub7F0 != 0) {
            CEntry* pEntry = pMod->m_pSub7F0->FindEntry(resRef);
            if (pEntry != 0) {
                pEntry->Trigger();
            }
        }
    }
    return 0;
}
