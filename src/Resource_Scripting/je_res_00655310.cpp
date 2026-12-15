// Function: je_res_00655310
// Address:  0x00655310 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:08:27.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655310
/*
 * Notes:
 * CResRef::operator+=(const CExoString& sAppend) (from .\exoresman.cpp) appends a CExoString to a 16-byte fixed-length BioWare Aurora CResRef, lowercases the result, and returns a copy of *this by value (hidden sret pointer + const CExoString&, ret 0x8). It first constructs a local 12-byte CExoString (sTemp), copies the 16 raw bytes of m_resRef into a null-terminated 17-byte stack buffer (szBuf[17]), and assigns szBuf to sTemp via CExoString::operator=(const char*) (0x006537b0).
 * 
 * It then concatenates sAppend via CExoString::operator+ (0x00653c70) and normalizes case via CExoString::AsLowerCase (0x00654690), destroying each temporary CExoString after assignment (0x00653700 / 0x005a1a50). Next, it zero-fills m_resRef (16 bytes). If sTemp.GetLength() (0x006540a0) is positive, it checks whether the length exceeds sizeof(m_resRef) (16u); if so, it asserts via g_pExoBase->m_pExoDebug->Assert (0x005a3290) at line 0x3bd (957) of .\exoresman.cpp with "String passed into CResRef is being truncated". Finally, it copies min(length, 16) bytes from sTemp.CStr() (0x00653f10) into m_resRef and returns *this.
 * 
 * Codegen note: Scoping char szBuf[17] triggers MSVC 7.1's /GS cookie check (0x006b2a40) while allowing the 17-byte buffer slot to be reused by the temporary CExoString return values from operator+ and AsLowerCase, and comparing against sizeof(m_resRef) (unsigned) emits jbe.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    CExoString& operator=(const char* pszOther);
    CExoString operator+(const CExoString& sOther) const;
    CExoString AsLowerCase() const;
    int GetLength() const;
    const char* CStr() const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CResRef {
public:
    char m_resRef[16];

    CResRef operator+=(const CExoString& sAppend);
};

CResRef CResRef::operator+=(const CExoString& sAppend)
{
    CExoString sTemp;
    {
        char szBuf[17];
        memcpy(szBuf, m_resRef, 16);
        szBuf[16] = 0;
        sTemp = szBuf;
    }

    sTemp = sTemp + sAppend;
    sTemp = sTemp.AsLowerCase();

    memset(m_resRef, 0, sizeof(m_resRef));
    if (sTemp.GetLength() > 0) {
        if (sTemp.GetLength() > sizeof(m_resRef)) {
            g_pExoBase->m_pExoDebug->Assert(0x3bd, ".\\exoresman.cpp", "String passed into CResRef is being truncated");
        }
        int nLen = (sTemp.GetLength() > sizeof(m_resRef)) ? sizeof(m_resRef) : sTemp.GetLength();
        memcpy(m_resRef, sTemp.CStr(), nLen);
    }

    return *this;
}
