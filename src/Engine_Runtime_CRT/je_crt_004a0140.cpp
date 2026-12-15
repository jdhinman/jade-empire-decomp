// Function: je_crt_004a0140
// Address:  0x004a0140 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:40:14.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a0140
/*
 * Notes:
 * NWScript VM command handler (`CNWVirtualMachineCommands::ExecuteCommandPreloadResource`, `__thiscall`, `ret 0x8`) that pops a 2DA row index from the script stack, resolves a resource reference from 2DA table 30 column 1, and runs a resource preload and finalization sequence.
 * 
 * Parameters & Key Offsets:
 * - `g_pAppManager->m_pVirtualMachine` (`+0x9c`): pops integer `nRow` via `StackPopInteger(&nRow)`; returns `-100` (`0xffffff9c`) immediately on failure before constructing locals.
 * - `g_p2DAManager->m_pTables` (`+0x00`): bounds-checked array (`m_nCount` at `+0x04`, `m_pElements` at `+0x0c`) indexed at `30` (`0x1e`, offset `0x78`), asserting at `exobase.h:0x72b` via `g_pExoBase->m_pDebug` (`+0x08`) on out-of-range.
 * - `C2DAEntry::m_2da` (`+0x1c`): virtual call `vtable[3]` (`GetCExoStringEntry(nRow, 1, &sResRef)`) populates 12-byte `CExoStringEx`.
 * 
 * Algorithm & Codegen:
 * - Zero-initializes a 16-byte `CResourcePreloadList` (`CExoArrayList` base + 4-byte flag at `+0x0c`), builds `CExoResRef` (`uint32_t m_nData[4]`, avoiding `/GS` char-array cookies) in two scoped blocks sharing `esp+0x20` for `AddResource(resRef, 1)`, `ProcessQueue()`, and `FinalizeResource(resRef)`, then unwinds `m_pElements` (`operator delete`) and `~CExoStringEx()` under MSVC 7.1 `/EHsc` states 0 and 1.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;

    CExoStringEx();
    ~CExoStringEx();
};

struct CExoResRef {
    uint32_t m_nData[4];

    CExoResRef(const CExoStringEx& sResRef);
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DA {
    virtual void Load2DA();
    virtual void Unload2DA();
    virtual int32_t GetNumRows();
    virtual int32_t GetCExoStringEntry(int32_t nRow, int32_t nColumn, CExoStringEx* pValue);
};

struct C2DAEntry {
    uint8_t m_pad00[0x1c];
    C2DA m_2da;
};

struct C2DAArray {
    int32_t m_nHeader;
    int32_t m_nCount;
    int32_t m_nArraySize;
    C2DAEntry** m_pElements;

    C2DAEntry* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct C2DAManager {
    C2DAArray* m_pTables;
};

extern C2DAManager* g_p2DAManager;

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pValue);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

struct CResourcePreloadList {
    int32_t m_nCount;
    int32_t m_nArraySize;
    void** m_pElements;
    int32_t m_nFlags;

    CResourcePreloadList() : m_nCount(0), m_nArraySize(0), m_pElements(0) {}
    ~CResourcePreloadList() {
        if (m_pElements != 0) {
            operator delete(m_pElements);
        }
    }

    void AddResource(const CExoResRef& resRef, int32_t bFlag);
    void ProcessQueue();
    void FinalizeResource(const CExoResRef& resRef);
};

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandPreloadResource(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandPreloadResource(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nRow;
    if (!pVM->StackPopInteger(&nRow)) {
        return -100;
    }

    CExoStringEx sResRef;
    C2DAEntry* pEntry = (*g_p2DAManager->m_pTables)[30];
    pEntry->m_2da.GetCExoStringEntry(nRow, 1, &sResRef);

    CResourcePreloadList preloadList;
    {
        CExoResRef resRef(sResRef);
        preloadList.AddResource(resRef, 1);
    }
    preloadList.ProcessQueue();
    {
        CExoResRef resRef(sResRef);
        preloadList.FinalizeResource(resRef);
    }

    return 0;
}
