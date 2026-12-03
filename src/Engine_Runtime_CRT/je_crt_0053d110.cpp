// Function: je_crt_0053d110
// Address:  0x0053d110 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:54:31.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053d110
/*
 * Notes:
 * CScreen53D110::GetSelectedText (0x0053d110, 248 bytes) returns a 12-byte CExoString by value (sret) for the currently selected item indexed by m_nCurrentIndex (+0xd8) inside the pointer array at +0x40e4 (m_nNum at +0x40e4, m_nAlloc at +0x40e8, m_ppData at +0x40ec). It calls CRT rand() and computes rand() % 50: on a 1-in-50 roll (remainder == 1), it assigns the alternate/Easter-egg string at item offset +0x60 via bounds-checked operator[] (asserting line 0x72b); on the other 49 rolls it assigns the primary string at item offset +0x54. Finally it copy-constructs the return value from sResult, marks the return-value constructed flag, and destroys sResult. Modders tuning the Easter-egg text frequency can patch the 0x32 (50) divisor or modify the +0x60 string field on each item entry.
 */

typedef int int32_t;

extern "C" int32_t rand();

struct CAssertHandler {
    void AssertFail(int32_t nLine, const char* szFile, int32_t nFlag);
};

struct CDebugRoot {
    int32_t m_nPad00;
    int32_t m_nPad04;
    CAssertHandler* m_pAssert;
};

extern CDebugRoot* g_pDebugRoot;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CEntryItem {
    char m_pad0[0x54];
    CExoString m_sMainText;
    CExoString m_sAltText;
};

struct CEntryPtrArray {
    int32_t m_nNum;
    int32_t m_nAlloc;
    CEntryItem** m_ppData;

    CEntryItem*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pDebugRoot->m_pAssert->AssertFail(0x72b, "ExoArrayList.h", 0);
        }
        return m_ppData[nIndex];
    }
};

struct CScreen53D110 {
    char m_pad0[0xd8];
    int32_t m_nCurrentIndex;
    char m_pad1[0x40e4 - 0xdc];
    CEntryPtrArray m_arrItems;

    CExoString GetSelectedText();
};

CExoString CScreen53D110::GetSelectedText() {
    CExoString sResult;
    if (rand() % 50 == 1) {
        sResult = m_arrItems[m_nCurrentIndex]->m_sAltText;
    } else {
        sResult = m_arrItems[m_nCurrentIndex]->m_sMainText;
    }
    return sResult;
}
