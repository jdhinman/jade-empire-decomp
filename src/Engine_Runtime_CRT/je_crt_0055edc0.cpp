// Function: je_crt_0055edc0
// Address:  0x0055edc0 (301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:49:46.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055edc0
/*
 * Notes:
 * CAppearanceModelLoader::LoadAppearanceModel in Engine_Runtime_CRT.cpp is a __thiscall method that resolves an appearance 2DA row into a model name and invokes the model loader.
 * 
 * Parameters:
 * - this (CAppearanceModelLoader*): receiver object whose LoadModelByName method is invoked.
 * - nAppearanceRow (int): row index into the appearance 2DA table (table index 3 in g_pTwoDimArrays->m_pTables).
 * 
 * Data Structures:
 * - CExoCheckedArray<C2DA*>: bounds-checked container with m_nNum (+0x4) and m_pElements (+0xc). Indexing asserts via g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0) if m_nNum <= nIndex.
 * - CExoString (12 bytes): string buffer (+0x0), buffer length (+0x4), string length (+0x8), tracked by SEH for destruction.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs local CExoString sModelName (EH state 0).
 * 2. Looks up 2DA table 3 and reads the "MODELA" string entry for nAppearanceRow into sModelName using an implicit temporary CExoString (EH state 1).
 * 3. Looks up 2DA table 3 again and reads the "SpawnCrust" integer entry for nAppearanceRow into an unused local int nSpawnCrust (EH state 2 for the temporary column name).
 * 4. Copies sModelName by value onto the stack and calls this->LoadModelByName(sModelName), then destroys sModelName on exit.
 * 
 * Codegen:
 * Returning C2DA* by value from operator[] produces the exact scratch-register phase (edx then ecx) before loading nAppearanceRow under MSVC 7.1 /O2 /EHsc.
 */

#include <stddef.h>

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    CExoString(const char* sSource);
    CExoString(const CExoString& sSource);
    ~CExoString();
};

class CExoDebug
{
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase
{
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class C2DA
{
public:
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pValue);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

template <class T>
class CExoCheckedArray
{
public:
    int m_nReserved;
    int m_nNum;
    int m_nAllocSize;
    T* m_pElements;

    T operator[](int nIndex)
    {
        if (m_nNum <= nIndex)
        {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CTwoDimArrays
{
public:
    CExoCheckedArray<C2DA*>* m_pTables;
};

extern CTwoDimArrays* g_pTwoDimArrays;

class CAppearanceModelLoader
{
public:
    void LoadModelByName(CExoString sModelName);
    void LoadAppearanceModel(int nAppearanceRow);
};

void CAppearanceModelLoader::LoadAppearanceModel(int nAppearanceRow)
{
    CExoString sModelName;
    int nSpawnCrust;

    (*g_pTwoDimArrays->m_pTables)[3]->GetCExoStringEntry(nAppearanceRow, "MODELA", &sModelName);
    (*g_pTwoDimArrays->m_pTables)[3]->GetINTEntry(nAppearanceRow, "SpawnCrust", &nSpawnCrust);
    LoadModelByName(sModelName);
}
