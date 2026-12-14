// Function: je_crt_00539cc0
// Address:  0x00539cc0 (448 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:53:05.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00539cc0
/*
 * Notes:
 * Cycles the active character-creation / preview selection index by a signed delta, wraps it across the entry array, updates the sub-panel and portrait UI, and triggers preview model transition/resource demand.
 * 
 * Parameters & Key Fields:
 * - `this` (`CCharGenSelector*`, `__thiscall` in `ECX`):
 *   - `+0x16cc` (`m_nPrevIndex`): Previous selection index saved before updating.
 *   - `+0x3ffc` (`m_SubPanel`): Sub-panel updated with the selected entry's `m_nId` (`+0x00`).
 *   - `+0x5bfc` (`m_pPreviewModel`): Active 3D preview model instance (nullable).
 *   - `+0x5c24` (`m_nCurrentIndex`): Active selection index.
 *   - `+0x5c40` (`m_aEntries`): Bounds-checked array (`m_nCount` at `+0x5c40`, `m_pElements` at `+0x5c48`) of 36-byte (`0x24`) `SSelectionEntry` records (`m_nId` at `+0x00`, `m_nPortraitId` at `+0x04`, `m_resModel` at `+0x18`).
 * - `nDelta` (`int`): Signed step offset; if `nDelta == 0 && bForce == 0`, returns immediately.
 * - `bForce` (`int`): Forces refresh even when `nDelta == 0`.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `m_nPrevIndex = m_nCurrentIndex` and adds `nDelta` to `m_nCurrentIndex`.
 * 2. When `m_aEntries.m_nCount > 0`, wraps `m_nCurrentIndex` into `[0, m_nCount - 1]` using repeated addition/subtraction of `m_nCount`.
 * 3. Updates `m_SubPanel.SetSelection(entry.m_nId)` and `SetPortrait(entry.m_nPortraitId)`, with Aurora `exobase.h` line `0x72b` bounds checks on each indexed access.
 * 4. If `m_pPreviewModel` is present, plays its `"exit"` animation (`speed=1.0f, loop=1, blend=-1.0f`) and asynchronously demands `entry.m_resModel` via `g_pExoResMan`; otherwise synchronously demands `entry.m_resModel` and calls `LoadSelectedModel()`.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResRef {
    char m_szName[12];
};

struct CExoResMan {
    void DemandResource(CResRef* pResRef, int bAsync, int nArg2, int nArg3);
};

extern CExoResMan* g_pExoResMan;

struct SSelectionEntry {
    int m_nId;
    int m_nPortraitId;
    unsigned char m_pad08[0x10];
    CResRef m_resModel;
};

struct CSelectionArray {
    int m_nCount;
    int m_nAllocated;
    SSelectionEntry* m_pElements;

    SSelectionEntry& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CSubPanel {
    void SetSelection(int nId);
};

struct CPreviewModel {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nLoop, int nArg4, float fBlend, int nArg6);
};

struct CCharGenSelector {
    unsigned char m_pad00[0x16cc];
    int m_nPrevIndex;
    unsigned char m_pad16D0[0x292c];
    CSubPanel m_SubPanel;
    unsigned char m_pad3FFD[0x1bff];
    CPreviewModel* m_pPreviewModel;
    unsigned char m_pad5C00[0x24];
    int m_nCurrentIndex;
    unsigned char m_pad5C28[0x18];
    CSelectionArray m_aEntries;

    void SetPortrait(int nPortraitId);
    void LoadSelectedModel();

    void CycleSelection(int nDelta, int bForce);
};

void CCharGenSelector::CycleSelection(int nDelta, int bForce) {
    if (nDelta == 0 && bForce == 0) {
        return;
    }

    m_nPrevIndex = m_nCurrentIndex;
    m_nCurrentIndex += nDelta;

    int nMax = m_aEntries.m_nCount - 1;
    if (nMax != -1) {
        while (m_nCurrentIndex < 0) {
            m_nCurrentIndex += nMax + 1;
        }
        while (m_nCurrentIndex > nMax) {
            m_nCurrentIndex -= nMax + 1;
        }
    }

    m_SubPanel.SetSelection(m_aEntries[m_nCurrentIndex].m_nId);
    SetPortrait(m_aEntries[m_nCurrentIndex].m_nPortraitId);

    if (m_pPreviewModel) {
        m_pPreviewModel->PlayAnimation("exit", 1.0f, 1, 0, -1.0f, 0);
        g_pExoResMan->DemandResource(&m_aEntries[m_nCurrentIndex].m_resModel, 1, 0, 1);
    } else {
        g_pExoResMan->DemandResource(&m_aEntries[m_nCurrentIndex].m_resModel, 0, 0, 1);
        LoadSelectedModel();
    }
}
