// Function: je_crt_004ed730
// Address:  0x004ed730 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:07:17.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed730
/*
 * Notes:
 * CGuiPreviewList::OnEntrySelected (0x004ED730) handles list-entry selection in a UI list widget with an optional preview panel (panel ID 0x59), forwarding the selection to CGuiBaseList::OnEntrySelected and updating the preview panel's resource reference when preview mode is enabled.
 * 
 * Parameters (thiscall):
 * - this (ECX): CGuiPreviewList* widget instance (derived from CGuiBaseList).
 * - nIndex ([esp+4]): int32_t index of the selected entry in m_aEntries.
 * - nArg1 ([esp+8]), nArg2 ([esp+12]): selection parameters forwarded directly to CGuiBaseList::OnEntrySelected (0x004CA550).
 * 
 * Key Structure Offsets:
 * - CGuiPreviewList + 0x464: CListEntryArray m_aEntries (`m_nNumElements` at +0x464, `m_nArraySize` at +0x468, `m_pElements` at +0x46C).
 * - CGuiPreviewList + 0x62C: int32_t m_bPreviewEnabled flag gating panel 0x59 updates.
 * - CGuiPreviewList + 0x630: uint32_t m_nPreviewCategory passed as the second parameter to LookupEntryName.
 * - CListEntry + 0x78: uint32_t m_nEntryKey; +0x80: CSubEntry m_subEntry exposing `LookupEntryName(uint32_t nKey, uint32_t nCategory)` (0x00653F10).
 * - CAppManager + 0xB4: CGuiManager* m_pGuiManager (`SetPanelState` at 0x005653B0, `GetPanel` at 0x0055D9F0).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `CGuiBaseList::OnEntrySelected(nIndex, nArg1, nArg2)`.
 * 2. If `m_bPreviewEnabled != 0`, resets panel 0x59 state via `SetPanelState(0x59, 0)` and checks `GetPanel(0x59) != nullptr`.
 * 3. Validates `nIndex` against `m_aEntries` (asserting at `exobase.h` line 0x72B if out of bounds), looks up the resource name via `m_subEntry.LookupEntryName(m_nEntryKey, m_nPreviewCategory)`, constructs a 16-byte `CExoResRef` directly on the outgoing stack slot (0x00656C00), and calls `CGuiPreviewPanel::SetPreviewResource` (0x005546E0).
 * 
 * Compiler Codegen Notes:
 * Implicitly constructing `CExoResRef` from the `LookupEntryName` return value eliminates the intermediate stack temporary and emits `sub esp, 0x10; mov ecx, esp; push eax; call 0x656c00` directly into the parameter frame, while evaluating `CheckBounds` and `operator[]` before `GetPanel(0x59)` matches the exact back-to-back bounds checks and `esi`/`ebx`/`ebp` register coloring.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoResRef {
    char m_szResRef[16];

    CExoResRef(const char* szName);
};

class CSubEntry {
public:
    const char* LookupEntryName(uint32_t nKey, uint32_t nCategory);
};

class CListEntry {
public:
    uint8_t m_pad00[0x78];
    uint32_t m_nEntryKey;
    uint32_t m_nField7C;
    CSubEntry m_subEntry;
};

class CListEntryArray {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    CListEntry** m_pElements;

    __forceinline void CheckBounds(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
    }
    __forceinline CListEntry*& operator[](int32_t nIndex) {
        CheckBounds(nIndex);
        return m_pElements[nIndex];
    }
};

class CGuiPreviewPanel {
public:
    void SetPreviewResource(CExoResRef resRef);
};

class CGuiManager {
public:
    void SetPanelState(int32_t nPanelId, int32_t nState);
    CGuiPreviewPanel* GetPanel(int32_t nPanelId);
};

class CAppManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CGuiBaseList {
public:
    void OnEntrySelected(int32_t nIndex, int32_t nArg1, int32_t nArg2);
};

class CGuiPreviewList : public CGuiBaseList {
public:
    uint8_t m_pad00[0x464];
    CListEntryArray m_aEntries;
    uint8_t m_pad470[0x1BC];
    int32_t m_bPreviewEnabled;
    uint32_t m_nPreviewCategory;

    void OnEntrySelected(int32_t nIndex, int32_t nArg1, int32_t nArg2);
};

void CGuiPreviewList::OnEntrySelected(int32_t nIndex, int32_t nArg1, int32_t nArg2) {
    CGuiBaseList::OnEntrySelected(nIndex, nArg1, nArg2);

    if (m_bPreviewEnabled != 0) {
        g_pAppManager->m_pGuiManager->SetPanelState(0x59, 0);
        if (g_pAppManager->m_pGuiManager->GetPanel(0x59)) {
            m_aEntries.CheckBounds(nIndex);
            CListEntry*& pEntryA = m_aEntries[nIndex];
            CGuiPreviewPanel* pPanel = g_pAppManager->m_pGuiManager->GetPanel(0x59);
            pPanel->SetPreviewResource(pEntryA->m_subEntry.LookupEntryName(m_aEntries.m_pElements[nIndex]->m_nEntryKey, m_nPreviewCategory));
        }
    }
}
