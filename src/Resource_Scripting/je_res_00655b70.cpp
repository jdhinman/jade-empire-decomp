// Function: je_res_00655b70
// Address:  0x00655b70 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:30:02.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655b70
/*
 * Notes:
 * CResFileHelper::GetResTypeFromFileName (0x00655b70, 242 bytes) parses a filename CExoString to determine its 16-bit Aurora resource type ID. It default-constructs a 12-byte CExoString sExt (EH state 0), then searches sFileName for a period using a block-scoped CExoString (EH state 1) via CExoString::Find (0x00653f20). If no period is found (nDot < 0), it destroys sExt and returns 0xffff (invalid resource type). Otherwise it extracts a 3-character substring starting at nDot + 1 via CExoString::SubString(nDot + 1, 3) (0x00654550, EH state 2), assigns it to sExt, destroys the temporary, and calls g_pExoResMan->GetTypeFromExtension(sExt) (0x0065d4a0), returning the uint16_t result. Modders adding custom asset filenames must use standard 3-letter extensions because SubString hardcodes length 3 after the first period.
 */

typedef int int32_t;
typedef unsigned short uint16_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(const char* szVal);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    int32_t Find(const CExoString& sSub) const;
    CExoString SubString(int32_t nStart, int32_t nCount) const;
};

struct CExoResMan {
    uint16_t GetTypeFromExtension(const CExoString& sExt);
};

extern CExoResMan* g_pExoResMan;

struct CResFileHelper {
    uint16_t GetResTypeFromFileName(const CExoString& sFileName);
};

uint16_t CResFileHelper::GetResTypeFromFileName(const CExoString& sFileName) {
    CExoString sExt;
    int32_t nDot;
    {
        CExoString sDot(".");
        nDot = sFileName.Find(sDot);
    }
    if (nDot < 0) {
        return 0xffff;
    }
    sExt = sFileName.SubString(nDot + 1, 3);
    return g_pExoResMan->GetTypeFromExtension(sExt);
}
