// Function: je_crt_00457f00
// Address:  0x00457f00 (443 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:45:42.815Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457f00
/*
 * Notes:
 * CGemRules::LoadRecipes loads the gem-crafting recipe table from the `"recipes"` 2DA resource (`cgemrules.cpp`). It uses `__thiscall` (`ret`) with no arguments.
 * 
 * Key structures and offsets:
 * - `CGemRules::m_aRecipes` (`+0x10`): `CExoArray<CGemRecipe*>` (`m_nSize` at `+0x0`, `m_nAlloc` at `+0x4`, `m_pElements` at `+0x8`), resized via `SetSize(nNumRows)` and indexed with bounds-check assertion at `../commoninclude\exobase.h:1835` (`0x72b`).
 * - `C2DA` (size `0x84`): constructed with `CResRef("recipes")` (by value, 16 bytes) and `bLoadNow = 0`; embedded `C2DATable` at `+0x1c` exposes virtual `GetNumRows()` at vtable `+0x8`.
 * - `CGemRecipe` (size `0x18`): `m_nComponent1` (`+0x00`), `m_nComponent2` (`+0x04`), `m_nComponent3` (`+0x08`), `m_nResult` (`+0x0c`), `m_nCost` (`+0x10`, initialized to `0`), `m_nRowIndex` (`+0x14`); all other fields default-initialized to `-1`.
 * 
 * Algorithm & invariants:
 * 1. Calls `ClearRecipes()` and allocates `new C2DA(CResRef("recipes"), 0)` (protected by SEH state `0`).
 * 2. If `p2DA->Load2DArray()` succeeds, queries `nNumRows = p2DA->m_table.GetNumRows()` and calls `m_aRecipes.SetSize(nNumRows)`.
 * 3. For each row `0..nNumRows-1`, allocates `new CGemRecipe()`, reads columns `1..5` via `GetINTEntry(i, col, &nVal) ? nVal : 0` into the three components, result, and cost, sets `m_nRowIndex = i`, asserts ascending component order (`c1 <= c2 && c2 <= c3`, `.\cgemrules.cpp:395`), and stores the pointer in `m_aRecipes[i]`.
 * 4. Deletes `p2DA` via its virtual scalar deleting destructor (`vtable +0x0`).
 */

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResRef {
    unsigned int m_resRef[4];
    CResRef(const char* szName);
    CResRef(const CResRef& rhs);
};

class C2DATable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int GetNumRows();
};

class C2DA {
public:
    virtual ~C2DA();
    unsigned char m_pad04[0x18];
    C2DATable m_table;
    unsigned char m_pad20[0x64];

    C2DA(CResRef resRef, int bLoadNow);
    int Load2DArray();
    int GetINTEntry(int nRow, int nColumn, int* pValue);
};

struct CGemRecipe {
    int m_nComponent1;
    int m_nComponent2;
    int m_nComponent3;
    int m_nResult;
    int m_nCost;
    int m_nRowIndex;

    CGemRecipe() {
        m_nCost = 0;
        m_nComponent1 = -1;
        m_nComponent2 = -1;
        m_nComponent3 = -1;
        m_nResult = -1;
        m_nRowIndex = -1;
    }
};

template <class T>
struct CExoArray {
    int m_nSize;
    int m_nAlloc;
    T* m_pElements;

    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nSize) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGemRules {
public:
    unsigned char m_pad00[0x10];
    CExoArray<CGemRecipe*> m_aRecipes;

    void ClearRecipes();
    void LoadRecipes();
};

static inline int ReadIntOrZero(C2DA* p2DA, int nRow, int nCol) {
    int nVal;
    return p2DA->GetINTEntry(nRow, nCol, &nVal) ? nVal : 0;
}

void CGemRules::LoadRecipes() {
    ClearRecipes();

    C2DA* p2DA = new C2DA(CResRef("recipes"), 0);
    if (p2DA->Load2DArray()) {
        int nNumRows = p2DA->m_table.GetNumRows();
        m_aRecipes.SetSize(nNumRows);

        for (int i = 0; i < nNumRows; i++) {
            CGemRecipe* pRecipe = new CGemRecipe();
            pRecipe->m_nComponent1 = ReadIntOrZero(p2DA, i, 1);
            pRecipe->m_nComponent2 = ReadIntOrZero(p2DA, i, 2);
            pRecipe->m_nComponent3 = ReadIntOrZero(p2DA, i, 3);
            pRecipe->m_nResult = ReadIntOrZero(p2DA, i, 4);
            pRecipe->m_nCost = ReadIntOrZero(p2DA, i, 5);
            pRecipe->m_nRowIndex = i;

            if (pRecipe->m_nComponent1 > pRecipe->m_nComponent2 ||
                pRecipe->m_nComponent2 > pRecipe->m_nComponent3) {
                g_pExoBase->m_pDebug->AssertFail(0x18b, ".\\cgemrules.cpp", 0);
            }

            m_aRecipes[i] = pRecipe;
        }

        delete p2DA;
    }
}
