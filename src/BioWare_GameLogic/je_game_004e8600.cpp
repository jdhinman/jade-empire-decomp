// Function: je_game_004e8600
// Address:  0x004e8600 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:56:11.326Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8600
/*
 * Notes:
 * CAlignmentManager::GetAlignmentResRef in BioWare_GameLogic.cpp is a __thiscall method that maps a numeric alignment value to a 16-byte CResRef by searching a 7-row range table in 2DA 0xa4 (164).
 * 
 * Parameters:
 * - nAlignmentValue (int): alignment score to match against the table's [min, max] ranges.
 * - Return value (CResRef, by value via hidden return pointer): resolved 16-byte resource reference, or empty (zeroed) CResRef if table 0xa4 is missing or no row matches.
 * 
 * Data Structures:
 * - CResRef (16 bytes): fixed char m_resRef[16] buffer (triggers /GS stack cookie protection). CResRef::operator=(const CExoString&) returns CResRef by value, creating an unused 16-byte stack temporary.
 * - C2DA: exposes GetINTEntry(row, col, &out) and an embedded C2DAStringTable at +0x1c whose vtable slot +0xc reads string entries.
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes local CResRef cResult; looks up 2DA table 0xa4 via g_pTwoDimArrays->m_pTables->GetTable(0xa4). If NULL, returns cResult immediately.
 * 2. Constructs CExoString sResRef (EH state 0) and scans rows 0..6: reads column 1 (min) and column 2 (max) defaulting to 0 on read failure.
 * 3. On the first row where nAlignmentValue is within [nLow, nHigh], reads column 5 into sResRef, assigns cResult = sResRef, and returns cResult.
 * 
 * Codegen:
 * Returning cResult directly inside the loop (rather than breaking) causes MSVC 7.1 /O2 /G7 /GS to shrink-wrap push esi past sResRef construction, matching all 102 instructions identically.
 */

#include <stddef.h>

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    ~CExoString();
};

class CResRef
{
public:
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CExoString& sSource);
};

class C2DAStringTable
{
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual int GetCExoStringEntry(int nRow, int nColumn, CExoString* pValue);
};

class C2DA
{
public:
    unsigned char m_pad00[0x1c];
    C2DAStringTable m_cStringTable;

    int GetINTEntry(int nRow, int nColumn, int* pValue);
};

class CTwoDimArrayList
{
public:
    C2DA* GetTable(int nTableId);
};

class CTwoDimArrays
{
public:
    CTwoDimArrayList* m_pTables;
};

extern CTwoDimArrays* g_pTwoDimArrays;

class CAlignmentManager
{
public:
    CResRef GetAlignmentResRef(int nAlignmentValue);
};

CResRef CAlignmentManager::GetAlignmentResRef(int nAlignmentValue)
{
    CResRef cResult;
    C2DA* p2DA = g_pTwoDimArrays->m_pTables->GetTable(0xa4);
    if (p2DA == NULL)
    {
        return cResult;
    }

    CExoString sResRef;
    for (int i = 0; i < 7; ++i)
    {
        int nMin;
        int nMax;
        int nLow = p2DA->GetINTEntry(i, 1, &nMin) ? nMin : 0;
        int nHigh = p2DA->GetINTEntry(i, 2, &nMax) ? nMax : 0;
        if (nAlignmentValue >= nLow && nAlignmentValue <= nHigh)
        {
            p2DA->m_cStringTable.GetCExoStringEntry(i, 5, &sResRef);
            cResult = sResRef;
            return cResult;
        }
    }

    return cResult;
}
