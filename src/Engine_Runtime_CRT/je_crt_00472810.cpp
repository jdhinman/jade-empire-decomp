// Function: je_crt_00472810
// Address:  0x00472810 (509 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:49:04.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472810
/*
 * Notes:
 * CNWSScriptVarTable::MatchIndex searches a creature/object's local script variable table for a variable matching (nVarId, nSubId, nType), optionally allocating and appending a new entry when bCreate is non-zero.
 * 
 * Parameters & Struct Layout:
 * - this (CNWSScriptVarTable*): wraps CExoArrayListChecked<CScriptVariable> m_aVars (m_nNum at +0x00, m_nAlloc at +0x04, m_pElement at +0x08).
 * - CScriptVariable (0x0C bytes): m_nVarId (uint32 +0x00), m_nSubId (uint16 +0x04), m_nType (uint16 +0x06), m_pValue (void* +0x08).
 * - nVarId, nSubId, nType: variable key tuple; bCreate: non-zero to create on miss.
 * 
 * Algorithm & Side Effects:
 * - Linearly scans m_aVars[0..m_nNum-1] checking m_nType, m_nVarId, and m_nSubId via bounds-checked operator[] (asserting at ../commoninclude\exobase.h line 0x72B on out-of-range index); returns &m_aVars[i] on first match.
 * - On miss, returns NULL if !bCreate. Otherwise initializes a local CScriptVariable with m_pValue = NULL, heap-allocating a 12-byte CExoString when nType == 3 or a 28-byte CScriptLocation when nType == 5, appends it via m_aVars.Add(var), and returns &m_aVars[m_nNum - 1].
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc /G7) emits 2 SEH states for new CExoString (state 0) and new CScriptLocation (state 1), strength-reduces the loop index by 12 in edi, and places the NULL return epilogue at function tail.
 */

#include <stddef.h>

class CExoDebug {
public:
    void WriteAssert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
};

class CScriptLocation {
public:
    unsigned int m_nData[7];

    CScriptLocation();
};

struct CScriptVariable {
    unsigned int m_nVarId;
    unsigned short m_nSubId;
    unsigned short m_nType;
    void* m_pValue;
};

template <typename T>
class CExoArrayListChecked {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElement;

    void Add(const T& rElem);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CNWSScriptVarTable {
public:
    CExoArrayListChecked<CScriptVariable> m_aVars;

    CScriptVariable* MatchIndex(unsigned int nVarId, unsigned short nSubId, unsigned short nType, int bCreate);
};

CScriptVariable* CNWSScriptVarTable::MatchIndex(unsigned int nVarId, unsigned short nSubId, unsigned short nType, int bCreate) {
    for (int i = 0; i < m_aVars.m_nNum; i++) {
        if (m_aVars[i].m_nType == nType &&
            m_aVars[i].m_nVarId == nVarId &&
            m_aVars[i].m_nSubId == nSubId) {
            return &m_aVars[i];
        }
    }

    if (bCreate) {
        CScriptVariable var;
        var.m_nVarId = nVarId;
        var.m_nSubId = nSubId;
        var.m_nType = nType;
        var.m_pValue = 0;

        if (nType == 3) {
            var.m_pValue = new CExoString();
        } else if (nType == 5) {
            var.m_pValue = new CScriptLocation();
        }

        m_aVars.Add(var);
        return &m_aVars[m_aVars.m_nNum - 1];
    }

    return 0;
}
