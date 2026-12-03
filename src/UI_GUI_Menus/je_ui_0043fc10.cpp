// Function: je_ui_0043fc10
// Address:  0x0043fc10 (677 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:05:16.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043fc10
/*
 * Notes:
 * GuiItemChecker::IsItemReady validates whether the resources associated with the table entry at m_nIdx (offset 0x324) are available and ready for UI display. It looks up the 0xbc-byte entry in the global table array (g_pEngine->m_pMgr->m_pTable->m_pEntries[m_nIdx]) and extracts resource reference strings from offsets 0x50 (primary name) and 0x9c (secondary resource). When the secondary resource string is non-empty, it prepends a path prefix, queries the resource status manager via CheckStatus, and marks bHasSub true; otherwise the secondary status defaults to 3. Next, if the primary name string is non-empty, it reads a third resource reference at offset 0xac; if non-empty, it prepends a second prefix, checks its status, and returns 1 only if that status is 2 or 3 and the secondary status is not 1 (otherwise returning 0). When the primary name is empty, it returns 0 if bHasSub is set and the secondary status is 1, and returns 1 otherwise.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* szStr);
    CExoString operator+(const CExoString& other) const;
    int32_t operator!=(const char* szStr) const;
};

struct CResRef {
    uint32_t m_data[4];
    const char* GetStr();
};

struct STableEntry {
    uint8_t m_pad0[0x50];
    CResRef m_res50;
    uint8_t m_pad1[0x9c - 0x60];
    CResRef m_res9c;
    CResRef m_resAC;
};

struct CTable {
    uint8_t m_pad[0x4c];
    STableEntry* m_pEntries;
};

struct CTableMgr {
    uint8_t m_pad[0x0c];
    CTable* m_pTable;
};

struct CEngineHolder {
    uint8_t m_pad[0xac];
    CTableMgr* m_pMgr;
    __forceinline CTableMgr* GetMgr() { return m_pMgr; }
};

extern CEngineHolder* g_pEngine;

struct CResStatusMgr {
    int32_t CheckStatus(CExoString* pPath);
};

extern CResStatusMgr* g_pResStatusMgr;

struct GuiItemChecker {
    uint8_t m_pad[0x324];
    int32_t m_nIdx;

    int32_t IsItemReady();
};

int32_t GuiItemChecker::IsItemReady() {
    CExoString sName(g_pEngine->GetMgr()->m_pTable->m_pEntries[m_nIdx].m_res50.GetStr());
    int32_t bHasSub = 0;
    CExoString sSub(g_pEngine->GetMgr()->m_pTable->m_pEntries[m_nIdx].m_res9c.GetStr());
    CExoString sFull("prefix");

    int32_t nRes1;
    if (sSub != "") {
        sFull = sFull + sSub;
        nRes1 = g_pResStatusMgr->CheckStatus(&sFull);
        bHasSub = 1;
    } else {
        nRes1 = 3;
    }

    if (sName != "") {
        sSub = g_pEngine->GetMgr()->m_pTable->m_pEntries[m_nIdx].m_resAC.GetStr();
        if (sSub != "") {
            int32_t nRes2;
            {
                CExoString sFull2("prefix2");
                sFull2 = sFull2 + sSub;
                nRes2 = g_pResStatusMgr->CheckStatus(&sFull2);
            }
            if ((nRes2 == 2 || nRes2 == 3) && nRes1 != 1) {
                return 1;
            }
        }
        return 0;
    }

    if (bHasSub) {
        if (nRes1 == 1) {
            return 0;
        }
        return 1;
    }
    return 1;
}
