// Function: je_crt_0057fcc0
// Address:  0x0057fcc0 (301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:50:16.340Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fcc0
/*
 * Notes:
 * Subsystem & Role: Aurora GUI/2DA icon lookup helper (CGuiIconHelper::GetIconName) that retrieves the "ICON" column string from 2DA table #12 for a given row index, returning an empty string on out-of-range indices.
 * 
 * Parameters & Layout: __thiscall returning a 12-byte CExoStringEx by value via hidden return-value pointer (__$ReturnUdt at [esp+0x34]) and taking int32_t nRow at [esp+0x38] (ret 0x8). CRules holds a C2DAList* at +0x00 whose count is at +0x04 and C2DA** element array at +0x0C. C2DA embeds a C2DARowTable subobject at +0x1C with GetNumRows() at vtable +0x08. CExoBase stores CExoDebug* at +0x08.
 * 
 * Algorithm & Side Effects:
 * If nRow < 0, constructs and returns an empty CExoStringEx(""). Otherwise fetches 2DA table index 12 from g_pRules->m_p2DAList (triggering CExoDebug::Assert(0x72b, "../commoninclude\\exobase.h", 0) if m_nNum <= 12). Queries pTable->m_rows.GetNumRows(); if nRow >= numRows, returns "". Otherwise default-constructs CExoStringEx sIcon, reads the "ICON" column via GetCExoStringEntry(nRow, "ICON", &sIcon), and returns sIcon by value.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) allocates a 0x1C-byte frame (4-byte return-object constructed flag + two 12-byte CExoStringEx slots for sIcon and temporary "ICON"), tracks EH states 0..2, and uses implicit const char* conversion for `return ""` and `"ICON"`.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx();
    CExoStringEx(const char* szText);
    CExoStringEx(const CExoStringEx& other);
    ~CExoStringEx();
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class C2DARowTable {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual int32_t GetNumRows();
};

class C2DA {
public:
    int32_t GetCExoStringEntry(int32_t nRow, const CExoStringEx& sColumn, CExoStringEx* pOut);

    uint8_t m_pad00[0x1c];
    C2DARowTable m_rows;
};

struct C2DAList {
    uint32_t m_pad00;
    int32_t m_nNum;
    uint32_t m_pad08;
    C2DA** m_pElements;

    C2DA* GetAt(int32_t nIndex) {
        if (m_nNum <= nIndex) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CRules {
    C2DAList* m_p2DAList;
};

extern CRules* g_pRules;

class CGuiIconHelper {
public:
    CExoStringEx GetIconName(int32_t nRow);
};

CExoStringEx CGuiIconHelper::GetIconName(int32_t nRow) {
    if (nRow < 0) {
        return "";
    }
    C2DA* pTable = g_pRules->m_p2DAList->GetAt(12);
    if (nRow >= pTable->m_rows.GetNumRows()) {
        return "";
    }
    CExoStringEx sIcon;
    pTable->GetCExoStringEntry(nRow, "ICON", &sIcon);
    return sIcon;
}
