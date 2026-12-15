// Function: je_game_00483d90
// Address:  0x00483d90 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:29:21.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483d90
/*
 * Notes:
 * NWScript virtual machine command handler checking whether a downloadable Xbox Live / bonus content slot (LIVE1..LIVE6) is mounted (CVirtualMachineCommands::ExecuteCommandGetLiveContentAvailable, __thiscall, 2 stack args, ret 0x8).
 * 
 * Parameters & globals:
 * - nCommandId, nNumParameters (unused stack args, ret 0x8).
 * - g_pExoBase (0x76c924) -> m_pVirtualMachine (offset 0x9c): CVirtualMachine instance.
 * - g_pExoAliasManager (0x76c588) -> m_pAliasList (offset 0x0c): CExoAliasList resolving engine directory aliases.
 * 
 * Algorithm & return values:
 * 1. Constructs a local 12-byte CExoString sAlias and pops nContentIndex via pVM->StackPopInteger(&nContentIndex). Returns -100 (0xffffff9c, VM stack underflow) on failure.
 * 2. If nContentIndex is within [1, 6], formats sAlias as "LIVE%d", looks up pAliasList->GetAliasPath(sAlias, 0), and sets bAvailable = (GetLength() != 0). Out-of-range indices yield bAvailable = 0 in the else branch.
 * 3. Pushes bAvailable via pVM->StackPushInteger(bAvailable). Returns -99 (0xffffff9d, VM stack overflow) on failure, or 0 on success.
 * 
 * Codegen: Local frame is 0x10 bytes under MSVC 7.1 /EHsc. Using an explicit else branch for bAvailable = 0 and caching pAliasList in a local pointer matches the exact EAX/ECX/EDX register allocation and jump layout.
 */

class CExoString {
public:
    CExoString();
    ~CExoString();

    void __cdecl Format(const char* pFormat, ...);
    int GetLength() const;

    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

class CExoBase {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

class CExoAliasList {
public:
    const CExoString& GetAliasPath(const CExoString& sAlias, int nIndex);
};

class CExoAliasManager {
public:
    unsigned char m_pad00[0x0c];
    CExoAliasList* m_pAliasList;
};

extern CExoBase* g_pExoBase;
extern CExoAliasManager* g_pExoAliasManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetLiveContentAvailable(int nCommandId, int nNumParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetLiveContentAvailable(int nCommandId, int nNumParameters) {
    CVirtualMachine* pVM = g_pExoBase->m_pVirtualMachine;
    int nContentIndex;
    CExoString sAlias;

    if (!pVM->StackPopInteger(&nContentIndex)) {
        return -100;
    }

    int bAvailable;
    if (nContentIndex >= 1 && nContentIndex <= 6) {
        sAlias.Format("LIVE%d", nContentIndex);
        CExoAliasList* pAliasList = g_pExoAliasManager->m_pAliasList;
        bAvailable = (pAliasList->GetAliasPath(sAlias, 0).GetLength() != 0);
    } else {
        bAvailable = 0;
    }

    if (!pVM->StackPushInteger(bAvailable)) {
        return -99;
    }
    return 0;
}
