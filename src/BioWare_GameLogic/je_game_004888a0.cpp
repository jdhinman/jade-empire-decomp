// Function: je_game_004888a0
// Address:  0x004888a0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:06:40.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004888a0
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Style & Combat Table Lookup (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandGetStyleParam(int nCommandId, int nNumParams) implements an NWScript command that pops a table entry index, looks up the corresponding 188-byte style/rules entry in the global style registry, extracts its integer field at +0x74, and pushes the result (or -1 if out of bounds) onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): +0x9c holds CVirtualMachine*, +0xac holds CStyleRegistry*.
 * - CStyleRegistry: +0x0c holds CStyleTableContainer*; +0x4c embeds CStyleTableArray (+0x00 CStyleTableEntry* m_pEntries, +0x04 unsigned int m_nCount).
 * - CStyleTableEntry (size 0xbc = 188 bytes): +0x74 stores int m_nStyleParam.
 * - CVirtualMachine: StackPopInteger (0x6948f0), StackPushInteger (0x694940).
 * - nCommandId, nNumParams: standard NWScript command signature (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = -1 and pops nIndex via pVM->StackPopInteger(&nIndex); returns -100 on pop failure.
 * 2. Checks `(unsigned int)nIndex < m_nCount`; if in range and entry pointer is non-NULL, reads `pEntry->m_nStyleParam` (+0x74) into nResult.
 * 3. Pushes nResult via pVM->StackPushInteger(nResult) and returns 0 on success or -99 on stack push failure.
 * 
 * Edge Cases & Modding Notes:
 * - Unsigned bounds check safely rejects negative indices and indices >= m_nCount by returning -1.
 * - Compiler codegen: inline CStyleTableArray::GetEntry() with 188-byte (47*4) element stride produces `lea edx,[ecx+ecx*2]; shl edx,4; sub edx,ecx; lea eax,[eax+edx*4]` and preserves the redundant `test eax,eax` null check across all 43 instructions verbatim.
 */

struct CStyleTableEntry {
    unsigned char m_pad00[0x74];
    int m_nStyleParam;
    unsigned char m_pad78[0x44];
};

struct CStyleTableArray {
    CStyleTableEntry* m_pEntries;
    unsigned int m_nCount;

    CStyleTableEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nCount) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

struct CStyleTableContainer {
    unsigned char m_pad00[0x4c];
    CStyleTableArray m_aStyles;
};

struct CStyleRegistry {
    unsigned char m_pad00[0x0c];
    CStyleTableContainer* m_pContainer;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutVal);
    int StackPushInteger(int nVal);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x0c];
    CStyleRegistry* m_pStyleRegistry;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CStyleRegistry* GetStyleRegistry() { return m_pStyleRegistry; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetStyleParam(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandGetStyleParam(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    int nIndex;
    int nResult = -1;

    if (!pVM->StackPopInteger(&nIndex)) {
        return -100;
    }

    CStyleTableEntry* pEntry = g_pAppManager->GetStyleRegistry()->m_pContainer->m_aStyles.GetEntry((unsigned int)nIndex);
    if (pEntry != 0) {
        nResult = pEntry->m_nStyleParam;
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
