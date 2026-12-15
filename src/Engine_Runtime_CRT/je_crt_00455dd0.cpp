// Function: je_crt_00455dd0
// Address:  0x00455dd0 (318 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:06:30.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00455dd0
/*
 * Notes:
 * Loads the faction reputation matrix from `repute.2da` into `CFactions` (`CFactions::LoadRepute2DA`, originally in `.\cfactions.cpp`).
 * 
 * Struct Layout:
 * `CFactions` stores `m_nNumColumns` (`uint16_t` at `+0x00`), `m_nNumRows` (`uint16_t` at `+0x02`), and `m_pReputeMatrix` (`unsigned char*` at `+0x04`). `C2DA` is `0x84` bytes with a polymorphic `C2DATable` subobject at `+0x1C` exposing `GetNumColumns()` (vtable `+0x04`) and `GetNumRows()` (vtable `+0x08`).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs an unused local 12-byte `CExoString` (`sUnused`, SEH state 0) and allocates `new C2DA("repute", 0)` (`0x658AA0`, SEH state 1), then calls `p2DA->Load2DArray()` (`0x659A70`).
 * 2. Reads column and row counts into `m_nNumColumns` and `m_nNumRows`. If they differ, triggers `g_pExoBase->m_pDebug->Assert(0x55, ".\\cfactions.cpp", 0)` (`0x5A3290`).
 * 3. Decrements `m_nNumColumns` by 1 to skip the label column and allocates `m_pReputeMatrix = new unsigned char[m_nNumRows * m_nNumColumns]`.
 * 4. Iterates `col` in `[0, m_nNumColumns)` and `row` in `[0, m_nNumRows)`, calling `p2DA->GetINTEntry(row, col + 1, &nValue)` (`0x658500`) and storing `(unsigned char)(ok ? nValue : 0)` at `m_pReputeMatrix[row * m_nNumColumns + col]`.
 * 5. Deletes `p2DA` via its virtual deleting destructor and unwinds `sUnused`.
 * 
 * Codegen Details:
 * Implicit `CResRef16("repute")` conversion constructs the 16-byte `CResRef` directly in the outgoing argument slot (`sub esp, 0x10`), and assigning the ternary result to a 32-bit `int` before narrowing to `unsigned char` produces `neg eax; sbb eax, eax; and eax, [esp+0x10]`.
 */

#include "je_common.h"

class CExoString12 {
public:
    char* m_sString;
    int m_nLength;
    int m_nBufferLength;

    CExoString12();
    ~CExoString12();
};

class CResRef16 {
public:
    char m_resRef[16];

    CResRef16(const char* pszName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class C2DATable {
public:
    virtual ~C2DATable();
    virtual int GetNumColumns();
    virtual int GetNumRows();
};

class C2DA {
public:
    virtual ~C2DA();
    C2DA(CResRef16 resRef, int bLoaded);

    int Load2DArray();
    int GetINTEntry(int nRow, int nCol, int* pValue);

    unsigned char m_pad04[0x18];
    C2DATable m_table;
    unsigned char m_pad20[0x64];
};

class CFactions {
public:
    unsigned short m_nNumColumns;
    unsigned short m_nNumRows;
    unsigned char* m_pReputeMatrix;

    void LoadRepute2DA();
};

void CFactions::LoadRepute2DA() {
    CExoString12 sUnused;
    C2DA* p2DA = new C2DA("repute", 0);
    p2DA->Load2DArray();

    m_nNumColumns = (unsigned short)p2DA->m_table.GetNumColumns();
    m_nNumRows = (unsigned short)p2DA->m_table.GetNumRows();

    if (m_nNumColumns != m_nNumRows) {
        g_pExoBase->m_pDebug->Assert(0x55, ".\\cfactions.cpp", 0);
    }

    m_nNumColumns--;
    m_pReputeMatrix = new unsigned char[m_nNumRows * m_nNumColumns];

    for (int col = 0; col < m_nNumColumns; col++) {
        for (int row = 0; row < m_nNumRows; row++) {
            int nValue;
            int nEntry = p2DA->GetINTEntry(row, col + 1, &nValue) ? nValue : 0;
            m_pReputeMatrix[row * m_nNumColumns + col] = (unsigned char)nEntry;
        }
    }

    delete p2DA;
}
