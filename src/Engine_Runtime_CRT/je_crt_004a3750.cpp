// Function: je_crt_004a3750
// Address:  0x004a3750 (671 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:19:29.100Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a3750
/*
 * Notes:
 * Initializes the engine's surface-material lookup tables from `surfacemat.2da` (index `0` in `g_pp2DAArray`; `InitSurfaceMaterialTables`, 671 bytes at 0x004a3750, SEH-enabled).
 * 
 * Globals and layout:
 * - `g_pp2DAArray` (`0x76c928`): dereferenced to `C2DAArray` (`m_nNumElements` at `+0x04`, `m_pElements` at `+0x0c`), asserting `../commoninclude\exobase.h` line `0x72b` via `g_pAppManager->m_pAssertHandler` (`0x76c588`, `+0x08`) if empty.
 * - `C2DA`: embedded `C2DATableBase` at `+0x1c` (`+0x08` = `GetNumRows`, `+0x0c` = `GetCExoStringEntry`).
 * 
 * Algorithm and modding hooks:
 * - Looks up `"Walk"`, `"Drivable"`, `"Label"`, and `"FlareBlock"` column indices.
 * - Allocates one `nNumRows * 5` byte buffer split into `pWalk`, `pDrivable`, `pTrigger`, and `pFlareBlock`.
 * - Populates each row from `GetINTEntry(...) == 1`; sets `pTrigger[i] = 1` and updates `nTriggerRow` (default `0x40000000`) when `"Label"` equals `"Trigger"` (`_stricmp`).
 * - Passes all four tables to `SetSurfaceMaterialTables` (`0x5d4e60`) and frees the buffer with `delete[]`.
 * 
 * Codegen (MSVC 7.1 `/O2 /EHsc`):
 * - Hoisting `int nVal` outside the loop and using `? 1 : 0` ternaries matches the exact 5-state SEH `0x50`-byte frame and loop strength reduction.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nLength;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
    const char* CStr() const;
};

class CAssertHandler {
public:
    void Assert(int nLine, const char* szFile, int bFlag);
};

class CAppManager {
public:
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pAssertHandler;
};

extern CAppManager* g_pAppManager;

class C2DATableBase {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* psOut);
};

class C2DA {
public:
    unsigned char m_pad00[0x1c];
    C2DATableBase m_table;

    int GetColumnIndex(const CExoString& sColumn);
    int GetINTEntry(int nRow, int nCol, int* pnValue);
};

class C2DAArray {
public:
    unsigned char m_pad00[0x04];
    int m_nNumElements;
    unsigned char m_pad08[0x04];
    C2DA** m_pElements;

    C2DA* GetAt(int nIndex) {
        if (nIndex >= m_nNumElements) {
            g_pAppManager->m_pAssertHandler->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern C2DAArray** g_pp2DAArray;

extern "C" void __cdecl SetSurfaceMaterialTables(
    int nNumRows,
    int nTriggerRow,
    unsigned char* pWalk,
    unsigned char* pDrivable,
    unsigned char* pTrigger,
    unsigned char* pFlareBlock,
    int nUnused);

void InitSurfaceMaterialTables() {
    int nTriggerRow = 0x40000000;
    C2DA* p2DA = (*g_pp2DAArray)->GetAt(0);

    int nWalkCol = p2DA->GetColumnIndex("Walk");
    int nDrivableCol = p2DA->GetColumnIndex("Drivable");
    int nLabelCol = p2DA->GetColumnIndex("Label");
    int nFlareBlockCol = p2DA->GetColumnIndex("FlareBlock");

    int nNumRows = p2DA->m_table.GetNumRows();
    unsigned char* pWalk = new unsigned char[nNumRows * 5];
    unsigned char* pDrivable = pWalk + nNumRows;
    unsigned char* pTrigger = pDrivable + nNumRows;
    unsigned char* pFlareBlock = pTrigger + nNumRows;

    CExoString sLabel;
    int nVal;
    for (int i = 0; i < nNumRows; ++i) {
        pWalk[i] = (p2DA->GetINTEntry(i, nWalkCol, &nVal) && nVal == 1) ? 1 : 0;
        pDrivable[i] = (p2DA->GetINTEntry(i, nDrivableCol, &nVal) && nVal == 1) ? 1 : 0;
        pFlareBlock[i] = (p2DA->GetINTEntry(i, nFlareBlockCol, &nVal) && nVal == 1) ? 1 : 0;
        if (p2DA->m_table.GetCExoStringEntry(i, nLabelCol, &sLabel) &&
            _stricmp(sLabel.CStr(), "Trigger") == 0) {
            pTrigger[i] = 1;
            nTriggerRow = i;
        } else {
            pTrigger[i] = 0;
        }
    }

    SetSurfaceMaterialTables(nNumRows, nTriggerRow, pWalk, pDrivable, pTrigger, pFlareBlock, 0);
    delete[] pWalk;
}
