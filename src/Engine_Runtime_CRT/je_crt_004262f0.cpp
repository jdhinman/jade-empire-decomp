// Function: je_crt_004262f0
// Address:  0x004262f0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:54.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004262f0
/*
 * Notes:
 * CResourceEntry::operator= (Engine_Runtime_CRT.cpp, 0x004262f0, 94 bytes) performs member-wise copy assignment of a resource table entry containing a CResRef, a CExoString tag, a CTlkString localized name, and scalar metadata fields.
 * 
 * Parameters (thiscall, ret 0x4):
 * - rhs (const CResourceEntry&): Source entry copied into *this. Returns *this.
 * 
 * Key struct layout (CResourceEntry):
 * - m_cResRef (+0x00, 16 bytes): CResRef whose assignment operator returns CResRef by value (receiving a hidden 16-byte stack temporary address as its first argument).
 * - m_sTag (+0x10, 12 bytes): CExoString assigned via CExoString::operator= (0x653700).
 * - m_sName (+0x1C, 20 bytes): CTlkString embedding a 12-byte CExoString at +0x00, uint32_t m_nStrRef at +0x0C (+0x28), and uint32_t m_nFlags at +0x10 (+0x2C).
 * - m_nTypeId (+0x30, uint16_t), m_nParamA (+0x34, uint32_t), m_nParamB (+0x38, uint32_t).
 * 
 * Algorithm and side effects:
 * Assigns m_cResRef, m_sTag, and m_sName (copying m_nStrRef before CExoString::operator= and m_nFlags after), copies the 16-bit type ID and two 32-bit parameters, and returns *this.
 * 
 * Compiler codegen notes:
 * Returning CResRef by value from CResRef::operator= creates the exact 0x10-byte stack frame and hidden return-slot push, while inlining CTlkString::operator= reproduces the ebx/ebp base pointer caching.
 */

struct CResRef {
    uint32_t m_nData[4];

    CResRef operator=(const CResRef& rhs);
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString& operator=(const CExoString& rhs);
};

class CTlkString {
public:
    CExoString m_sText;  // +0x00 .. +0x0C
    uint32_t m_nStrRef;  // +0x0C
    uint32_t m_nFlags;   // +0x10

    CTlkString& operator=(const CTlkString& rhs)
    {
        m_nStrRef = rhs.m_nStrRef;
        m_sText = rhs.m_sText;
        m_nFlags = rhs.m_nFlags;
        return *this;
    }
};

class CResourceEntry {
public:
    CResRef m_cResRef;     // +0x00 .. +0x10
    CExoString m_sTag;     // +0x10 .. +0x1C
    CTlkString m_sName;    // +0x1C .. +0x30
    uint16_t m_nTypeId;    // +0x30
    uint16_t m_pad32;
    uint32_t m_nParamA;    // +0x34
    uint32_t m_nParamB;    // +0x38

    CResourceEntry& operator=(const CResourceEntry& rhs);
};

CResourceEntry& CResourceEntry::operator=(const CResourceEntry& rhs)
{
    m_cResRef = rhs.m_cResRef;
    m_sTag = rhs.m_sTag;
    m_sName = rhs.m_sName;
    m_nTypeId = rhs.m_nTypeId;
    m_nParamA = rhs.m_nParamA;
    m_nParamB = rhs.m_nParamB;
    return *this;
}
