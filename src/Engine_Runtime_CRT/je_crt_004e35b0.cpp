// Function: je_crt_004e35b0
// Address:  0x004e35b0 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:38:59.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e35b0
/*
 * Notes:
 * This method looks up a 2DA entry from table index 0x4a (74) whenever nRow is positive and the corresponding bit (1 << nRow) is enabled in the object bitmask m_nMask15C (+0x15c). It retrieves C2DA* via g_p2DARoot->GetMgr()->Get2DA(0x4a), reads a string column via GetCExoStringEntry into sVal and an integer column via GetINTEntry into nVal, and invokes ApplyEntry(sVal, 0, nVal) before destroying sVal. Modders editing 2DA table 74 can add or modify row entries controlled by the m_nMask15C bitflags.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct C2DA {
    int32_t GetCExoStringEntry(int32_t nRow, const CExoString& sCol, CExoString* pOut);
    int32_t GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nId);
};

struct C2DARoot {
    C2DAMgr* m_pMgr;

    C2DAMgr* GetMgr() { return m_pMgr; }
};

extern C2DARoot* g_p2DARoot;

struct CManager {
    char m_pad0[0x15c];
    int32_t m_nMask15C;

    void ApplyEntry(const CExoString& sName, int32_t nFlag, int32_t nVal);
    void ProcessRow(int32_t nRow);
};

void CManager::ProcessRow(int32_t nRow) {
    if (nRow > 0 && (m_nMask15C & (1 << nRow)) != 0) {
        CExoString sVal;
        int32_t nVal;
        {
            CExoString sColA("ColA");
            g_p2DARoot->GetMgr()->Get2DA(0x4a)->GetCExoStringEntry(nRow, sColA, &sVal);
        }
        {
            CExoString sColB("ColB");
            g_p2DARoot->GetMgr()->Get2DA(0x4a)->GetINTEntry(nRow, sColB, &nVal);
        }
        ApplyEntry(sVal, 0, nVal);
    }
}
