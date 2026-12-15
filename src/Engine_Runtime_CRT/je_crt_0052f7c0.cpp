// Function: je_crt_0052f7c0
// Address:  0x0052f7c0 (402 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:14:34.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052f7c0
/*
 * Notes:
 * CGuiCharGenMenu::GenerateRandomName selects a random localized character name from 2DA table 0xB2 based on the selected character gender during character creation, returning the resolved CExoStr by value.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiCharGenMenu*, ECX): m_bIsFemale (int32_t) at +0x1768.
 * - Hidden return pointer (__$ReturnUdt, stack arg, ret 0x4): receives the returned 12-byte CExoStr.
 * - Local CExoLocStr sLocName (20 bytes at [esp+0x30]): 12-byte CExoStr m_sText (+0x00), int32_t m_nStrRef (+0x0C, init -1), int32_t m_bHasStrRef (+0x10, init 1).
 * - g_pRulesManager (+0x00 = m_p2DAManager); C2DA::m_table at +0x1C with virtual GetNumRows() at vtable +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes sLocName with m_nStrRef = -1 and m_bHasStrRef = 1.
 * 2. Fetches 2DA table 0xB2 via g_pRulesManager->m_p2DAManager->Get2DA(0xB2) (0x65E030).
 * 3. If non-null, resolves the gender column index via ternary m_bIsFemale ? p2DA->GetColumnIndex("Female") : p2DA->GetColumnIndex("Male") (0x658040), queries nRowCount = p2DA->m_table.GetNumRows(), and picks random rows (rand() % nRowCount) calling GetINTEntry(nRow, nCol, &nStrRef) (0x658500) until a valid entry is found or nAttempts > 100.
 * 4. Stores nStrRef into sLocName.m_nStrRef and clears sLocName.m_sText = "" (0x6537B0).
 * 5. Returns sLocName.GetString(m_bIsFemale != 0) (0x654960) directly into the caller's hidden return slot.
 * 
 * Compiler Codegen Notes:
 * - Writing m_bIsFemale ? p2DA->GetColumnIndex("Female") : p2DA->GetColumnIndex("Male") with implicit CExoStr conversion generates the exact bitmask-tracked conditional temporaries (bits 1 and 2) and shrink-wraps ebx for nCol.
 * - Assigning bFound = p2DA->GetINTEntry(nRow, nCol, &nStrRef) with nRow computed beforehand keeps the EH bitmask in memory and matches all 114 instructions.
 */

#include "je_common.h"

extern "C" int rand();

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nHash;

    CExoStr();
    CExoStr(const char* szText);
    ~CExoStr();
    CExoStr& operator=(const char* szText);
};

class CExoLocStr {
public:
    CExoStr m_sText;
    int32_t m_nStrRef;
    int32_t m_bHasStrRef;

    CExoLocStr() : m_sText() {
        m_nStrRef = -1;
        m_bHasStrRef = 1;
    }

    CExoStr GetString(bool bFemale);
};

class C2DATable {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual int32_t GetNumRows();
};

class C2DA {
public:
    unsigned char m_pad00[0x1c];
    C2DATable m_table;

    int32_t GetColumnIndex(const CExoStr& sColumnName);
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int32_t nTableId);
};

class CRulesManager {
public:
    C2DAManager* m_p2DAManager;
};

extern CRulesManager* g_pRulesManager;

class CGuiCharGenMenu {
public:
    unsigned char m_pad00[0x1768];
    int32_t m_bIsFemale;

    CExoStr GenerateRandomName();
};

CExoStr CGuiCharGenMenu::GenerateRandomName() {
    CExoLocStr sLocName;

    C2DA* p2DA = g_pRulesManager->m_p2DAManager->Get2DA(0xb2);
    if (p2DA != 0) {
        int32_t nCol = m_bIsFemale ? p2DA->GetColumnIndex("Female") : p2DA->GetColumnIndex("Male");
        int32_t nRowCount = p2DA->m_table.GetNumRows();
        int32_t nAttempts = 0;
        int32_t nStrRef;
        int32_t nRow = rand() % nRowCount;
        int32_t bFound = p2DA->GetINTEntry(nRow, nCol, &nStrRef);
        while (!bFound) {
            nRow = rand() % nRowCount;
            ++nAttempts;
            if (nAttempts > 100) {
                break;
            }
            bFound = p2DA->GetINTEntry(nRow, nCol, &nStrRef);
        }
        sLocName.m_nStrRef = nStrRef;
        sLocName.m_sText = "";
    }

    return sLocName.GetString(m_bIsFemale != 0);
}
