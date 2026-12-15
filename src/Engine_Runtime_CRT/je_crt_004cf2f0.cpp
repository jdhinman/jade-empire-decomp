// Function: je_crt_004cf2f0
// Address:  0x004cf2f0 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:08:41.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cf2f0
/*
 * Notes:
 * CCreature::InitSuperStyle (0x004cf2f0, Engine_Runtime_CRT.cpp) lazily initializes and activates a creature's special "StyleSuper" combat style from appearance.2da before refreshing the creature's active combat style state.
 * 
 * Struct Layout & Parameters:
 * - Implicit `this` (`CCreature*`, ECX): reads/writes `m_nSuperStyleIndex` at `+0x584` (sentinel `-1` when uninitialized) and clears `m_nCurrentStyleOverride` at `+0x628` to `-1`.
 * - Global `g_p2DARules` (`0x76c928`) points to the 2DA table container whose first field (`+0x0`) is a `CExoArrayList<C2DA*>*` (`m_nNumElements` at `+0x4`, `m_pElements` at `+0xC`). Index `3` is `appearance.2da`; out-of-bounds access logs an assertion via `g_pExoBase->m_pDebug->LogAssert(0x72b, "...\\exobase.h", 0)`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nSuperStyleIndex == -1`, fetches `appearance.2da` (table index 3) and queries the `"StyleSuper"` integer column for `GetAppearanceType()` into `nStyleSuper` (default `0`).
 * 2. On a valid 2DA entry, calls `AddCombatStyle(nStyleSuper, 1)`; otherwise falls back to `AddCombatStyle(0, 1)`.
 * 3. In both branches, resets `m_nCurrentStyleOverride = -1` and caches `m_nSuperStyleIndex = GetCombatStyleIndex(nStyleSuper)`.
 * 4. Unconditionally calls `UpdateCombatStyle()` (`0x4ced10`) to apply combat style state.
 * 
 * Compiler Notes:
 * `CExoString` is 12 bytes (`char*`, `unsigned int`, `int` pool ID). Implicit `"StyleSuper"` conversion on the RHS of `&&` generates a 1-state SEH unwind table (`0x6c8749`) with a conditional-destructor bitmask at `[ebp-0x1c]`, keeping the short-circuit boolean in `bl` (`push ebx` shrink-wrapped) and cross-jumping the shared `m_nCurrentStyleOverride = -1; m_nSuperStyleIndex = GetCombatStyleIndex(nStyleSuper);` tail.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* sSource);
    ~CExoString();
};

struct CExoDebug {
    void LogAssert(int nLine, const char* sFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

struct C2DA {
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

struct C2DAArray {
    unsigned char m_pad00[0x4];
    int m_nNumElements;
    unsigned char m_pad08[0x4];
    C2DA** m_pElements;

    C2DA* GetAt(int nIndex) {
        if (m_nNumElements <= nIndex) {
            extern CExoBase* g_pExoBase;
            CExoDebug* pDebug = g_pExoBase->m_pDebug;
            pDebug->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct C2DARules {
    C2DAArray* m_pTables;
};

extern C2DARules* g_p2DARules;
extern CExoBase* g_pExoBase;

struct CCreature {
    unsigned char m_pad00[0x584];
    int m_nSuperStyleIndex;
    unsigned char m_pad588[0xA0];
    int m_nCurrentStyleOverride;

    int GetAppearanceType();
    void AddCombatStyle(int nStyleId, int bUnknown);
    int GetCombatStyleIndex(int nStyleId);
    void UpdateCombatStyle();

    void InitSuperStyle();
};

void CCreature::InitSuperStyle() {
    if (m_nSuperStyleIndex == -1) {
        C2DA* pAppearance2DA = g_p2DARules->m_pTables->GetAt(3);
        int nStyleSuper = 0;
        if (pAppearance2DA && pAppearance2DA->GetINTEntry(GetAppearanceType(), "StyleSuper", &nStyleSuper)) {
            AddCombatStyle(nStyleSuper, 1);
            m_nCurrentStyleOverride = -1;
            m_nSuperStyleIndex = GetCombatStyleIndex(nStyleSuper);
        } else {
            AddCombatStyle(0, 1);
            m_nCurrentStyleOverride = -1;
            m_nSuperStyleIndex = GetCombatStyleIndex(nStyleSuper);
        }
    }
    UpdateCombatStyle();
}
