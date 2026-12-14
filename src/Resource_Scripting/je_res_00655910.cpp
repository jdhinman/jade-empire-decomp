// Function: je_res_00655910
// Address:  0x00655910 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:55:53.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655910
/*
 * Notes:
 * CExoResMan::FindResource searches the Aurora resource manager's prioritized key table lists to locate a resource entry and owning key table for a given resource reference and type. Using the __thiscall convention with four stack parameters—pResRef, nResType, ppOutEntry, and ppOutTable (cleaned via ret 0x10)—it delegates sequentially to SearchTableList across four embedded 12-byte CResKeyTableList members.
 * 
 * The priority lookup order is: (1) m_aOverrideTables at offset +0x1C with search mode 0; (2) m_aKeyTables at offset +0x28 with mode 1; (3) m_aPatchTables at offset +0x34 with mode 0; (4) m_aKeyTables at offset +0x28 with mode 2; and (5) m_aFixedTables at offset +0x10 with mode 0. As soon as any SearchTableList call returns non-zero, FindResource returns 1 immediately with *ppOutEntry and *ppOutTable populated by the callee. If all five searches fail, it clears *ppOutEntry and *ppOutTable to null and returns 0.
 * 
 * Under MSVC 7.1 /O2, keeping nResType, ppOutEntry, and ppOutTable in callee-saved registers (ebp, ebx, edi) and reusing eax == 0 for mode-0 pushes on calls 3 and 5 matches all 82 instructions identically.
 */

struct CResKeyTableList {
    unsigned char m_pad[0xc];
};

class CExoResMan {
public:
    unsigned char m_pad00[0x10];
    CResKeyTableList m_aFixedTables;
    CResKeyTableList m_aOverrideTables;
    CResKeyTableList m_aKeyTables;
    CResKeyTableList m_aPatchTables;

    int SearchTableList(CResKeyTableList* pList, void* pResRef, int nResType, void** ppOutEntry, void** ppOutTable, int nSearchMode);
    int FindResource(void* pResRef, int nResType, void** ppOutEntry, void** ppOutTable);
};

int CExoResMan::FindResource(void* pResRef, int nResType, void** ppOutEntry, void** ppOutTable) {
    if (SearchTableList(&m_aOverrideTables, pResRef, nResType, ppOutEntry, ppOutTable, 0)) {
        return 1;
    }
    if (SearchTableList(&m_aKeyTables, pResRef, nResType, ppOutEntry, ppOutTable, 1)) {
        return 1;
    }
    if (SearchTableList(&m_aPatchTables, pResRef, nResType, ppOutEntry, ppOutTable, 0)) {
        return 1;
    }
    if (SearchTableList(&m_aKeyTables, pResRef, nResType, ppOutEntry, ppOutTable, 2)) {
        return 1;
    }
    if (SearchTableList(&m_aFixedTables, pResRef, nResType, ppOutEntry, ppOutTable, 0)) {
        return 1;
    }
    *ppOutEntry = 0;
    *ppOutTable = 0;
    return 0;
}
