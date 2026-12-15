// Function: je_crt_004569f0
// Address:  0x004569f0 (431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:31:43.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004569f0
/*
 * Notes:
 * Lazy initializer for the global focus-effects lookup table (`g_aFocusEffects`, a `CExoArrayList<SFocusEffectEntry>` at `0x76c610`), called from the `CFocusEffects` constructor (`0x456ba0`) to populate focus-mode effect parameters from `focuseffects.2da`.
 * 
 * Behavior & data layout:
 * - Guards against redundant loads by checking `g_aFocusEffects.m_nNumElements <= 0`; if already populated, returns immediately.
 * - Allocates a temporary `C2DA` (`sizeof == 0x84`) using implicit `CResRef("focuseffects")` construction with `bLoadedImmediately = 0`, calls `C2DA::Load2DArray()`, and queries the row count through the embedded row-table object at `C2DA+0x1c` (vtable slot `+0x08`).
 * - Resizes `g_aFocusEffects` via `CExoArrayList<SFocusEffectEntry>::SetSize(nNumRows)`.
 * - Iterates `i = 0 .. nNumRows - 1`, populating each 12-byte `SFocusEffectEntry` (`+0x00` `int m_nType`, `+0x04` `int m_nFlags`, `+0x08` `float m_fModifier`) from 2DA columns 1, 2, and 3 via `GetINTEntry` and `GetFLOATEntry` (defaulting missing entries to `0` / `0.0f`).
 * - Deletes the temporary `C2DA` via its virtual deleting destructor before returning.
 * 
 * Codegen & modding notes:
 * - Each `g_aFocusEffects[i]` access includes the `CExoArrayList` bounds-check assertion (`../commoninclude\exobase.h`, line `1835`), where `i < 0` is strength-reduced to `offset < 0` on the `12 * i` induction variable.
 * - Passing `"focuseffects"` directly triggers in-place `CResRef` construction on the call stack inside an SEH frame (`fs:[0]`) for `operator new`, keeping the local frame at `0x14` bytes.
 * - Modders editing `focuseffects.2da` can add or tune rows freely; the table sizes dynamically to the 2DA row count on first load.
 */

#include <stddef.h>

struct CResRef {
    char m_resRef[16];
    CResRef(const char* pszName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SFocusEffectEntry {
    int m_nType;
    int m_nFlags;
    float m_fModifier;
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class C2DARowTable {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual int GetNumRows();
};

class C2DA {
public:
    unsigned char m_pad04[0x18];
    C2DARowTable m_rowTable;
    unsigned char m_pad20[0x64];

    C2DA(CResRef resRef, int bLoadedImmediately);
    virtual ~C2DA();

    int Load2DArray();
    int GetINTEntry(int nRow, int nColumn, int* pValue);
    int GetFLOATEntry(int nRow, int nColumn, float* pValue);

    int GetINTEntry(int nRow, int nColumn) {
        int nValue;
        return GetINTEntry(nRow, nColumn, &nValue) ? nValue : 0;
    }

    float GetFLOATEntry(int nRow, int nColumn) {
        float fValue;
        return !GetFLOATEntry(nRow, nColumn, &fValue) ? 0.0f : fValue;
    }
};

extern CExoArrayList<SFocusEffectEntry> g_aFocusEffects;

void LoadFocusEffectsTable() {
    if (g_aFocusEffects.m_nNumElements <= 0) {
        C2DA* p2DA = new C2DA("focuseffects", 0);
        p2DA->Load2DArray();
        int nNumRows = p2DA->m_rowTable.GetNumRows();
        g_aFocusEffects.SetSize(nNumRows);
        for (int i = 0; i < nNumRows; ++i) {
            int nType = p2DA->GetINTEntry(i, 1);
            g_aFocusEffects[i].m_nType = nType;
            int nFlags = p2DA->GetINTEntry(i, 2);
            g_aFocusEffects[i].m_nFlags = nFlags;
            float fModifier = p2DA->GetFLOATEntry(i, 3);
            g_aFocusEffects[i].m_fModifier = fModifier;
        }
        delete p2DA;
    }
}
