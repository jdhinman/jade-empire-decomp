// Function: je_game_00654960
// Address:  0x00654960 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:45:38.711Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654960
/*
 * Notes:
 * CExoLocString::GetString (0x00654960, 215 bytes) resolves a localized string object into a 16-byte CExoString returned by value (sret). CExoLocString inherits from CExoString (+0x00 m_sString, +0x04 m_nBufferLength, +0x08 m_nAllocTag, +0x0c m_nStrRef) and adds m_nExtra at +0x10. When m_nStrRef is -1, it directly copy-constructs the return value from *this via CExoString::CExoString(const CExoString&). Otherwise it default-constructs a local CExoString (applying the global allocation tag override if g_nAllocTagMode == 1, clearing the mode, or defaulting to -1), fetches the talk table pointer from g_pGlobalRoot->m_pTlkTable (+0x10), sets pTlk->m_bFlag0C = bFlag, invokes pTlk->GetSimpleString(m_nStrRef, &sResult, 1, m_nExtra), copy-constructs the return value from sResult, and destroys sResult via delete[] m_sString. Modders overriding dialogue/UI strings can force custom literal text by setting m_nStrRef to -1 and populating the base CExoString buffer.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

extern int32_t g_nAllocTagMode;
extern int32_t g_nAllocTagValue;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nAllocTag;
    int32_t m_nStrRef;

    CExoString() {
        m_sString = 0;
        m_nBufferLength = 0;
        int32_t nTag;
        if (g_nAllocTagMode == 1) {
            nTag = g_nAllocTagValue;
            g_nAllocTagMode = 0;
        } else {
            nTag = -1;
        }
        m_nAllocTag = nTag;
    }

    CExoString(const CExoString& rhs);

    ~CExoString() {
        if (m_sString != 0) {
            delete[] m_sString;
        }
    }
};

struct CTlkTable {
    int32_t m_nPad00;
    int32_t m_nPad04;
    int32_t m_nPad08;
    uint8_t m_bFlag0C;

    void GetSimpleString(int32_t nStrRef, CExoString* pOut, int32_t nFlag, int32_t nExtra);
};

struct CGlobalRoot {
    int32_t m_nPad00[4];
    CTlkTable* m_pTlkTable;
};

extern CGlobalRoot* g_pGlobalRoot;

struct CExoLocString : public CExoString {
    int32_t m_nExtra;

    CExoString GetString(uint8_t bFlag);
};

CExoString CExoLocString::GetString(uint8_t bFlag) {
    if (m_nStrRef != -1) {
        CExoString sResult;
        CTlkTable* pTlk = g_pGlobalRoot->m_pTlkTable;
        int32_t nExtra = m_nExtra;
        int32_t nStrRef = m_nStrRef;
        pTlk->m_bFlag0C = bFlag;
        pTlk->GetSimpleString(nStrRef, &sResult, 1, nExtra);
        return sResult;
    }
    return *this;
}
