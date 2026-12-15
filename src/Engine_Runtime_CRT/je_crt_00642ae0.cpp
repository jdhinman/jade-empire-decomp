// Function: je_crt_00642ae0
// Address:  0x00642ae0 (435 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:36:41.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642ae0
/*
 * Notes:
 * Free utility function ResolveFontPath(const char* szFontPath) that normalizes Xbox-origin font file paths ("d:\\fonts\\...") into Aurora alias paths ("HD0:fonts\\...") and resolves them through CExoAliasList.
 * 
 * Parameters & Key Offsets:
 * - __cdecl returning 12-byte CExoStringFull by value via hidden return pointer [esp+0x50] (after pushes); input const char* szFontPath at arg 1.
 * - CExoBase (global pointer at 0x76c588): +0xc CExoAliasList* m_pAliasList.
 * 
 * Algorithm & Side Effects:
 * - Initializes stack buffer char szPrefix[] = "d:\\fonts\\" (10 bytes), constructs CExoStringFull sPath(szFontPath), and lowercases it via AsLowerCase() (0x654320).
 * - Searches for szPrefix via CExoStringFull::Find (0x653f20) using implicit CExoStringFull conversion. If found at index 0, strips the 9-byte prefix via SubString(9, -1) (0x654550) and prepends "HD0:fonts\\" via operator+ (0x653c70).
 * - Resolves the final path via m_pAliasList->ResolveFileName(sPath, 0xffff, 1) (0x65b4c0) and returns sPath by value.
 * 
 * Codegen:
 * - The 10-byte local char array triggers MSVC 7.1 /GS security cookie (__security_check_cookie) alongside SEH (fs:[0]) for CExoStringFull temporaries. Caching Find() in int32_t nPos frees ebx to hold constant 1 across SEH state updates, and caching pAliasList matches the exact call argument setup.
 */

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringId;

    CExoStringFull(const char* szText);
    CExoStringFull(const CExoStringFull& other);
    ~CExoStringFull();
    CExoStringFull& operator=(const CExoStringFull& other);

    CExoStringFull AsLowerCase();
    int32_t Find(const CExoStringFull& sSubString);
    CExoStringFull SubString(int32_t nStart, int32_t nCount);
    CExoStringFull operator+(const CExoStringFull& other);
};

struct CExoAliasList {
    CExoStringFull ResolveFileName(const CExoStringFull& sFileName, uint16_t nType, int32_t bFlag);
};

struct CExoBase {
    uint8_t m_pad00[0xc];
    CExoAliasList* m_pAliasList;
};

extern CExoBase* g_pExoBase;

CExoStringFull ResolveFontPath(const char* szFontPath) {
    char szPrefix[] = "d:\\fonts\\";
    CExoStringFull sPath(szFontPath);
    sPath = sPath.AsLowerCase();
    int32_t nPos = sPath.Find(szPrefix);
    if (nPos == 0) {
        sPath = sPath.SubString(9, -1);
        sPath = CExoStringFull("HD0:fonts\\") + sPath;
    }
    CExoAliasList* pAliasList = g_pExoBase->m_pAliasList;
    sPath = pAliasList->ResolveFileName(sPath, 0xffff, 1);
    return sPath;
}
