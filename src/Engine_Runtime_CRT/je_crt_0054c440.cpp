// Function: je_crt_0054c440
// Address:  0x0054c440 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:13:24.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c440
/*
 * Notes:
 * CGuiStyleMenu::OnStyleLabelEvent (0x0054C440) handles selection events on combat-style icon labels in the style selection UI, matching the clicked label against the style icon list, switching the active sub-panel, and applying the chosen style or displaying a locked-style notification.
 * 
 * Parameters (thiscall):
 * - this (ECX): CGuiStyleMenu* style screen instance.
 * - pLabel ([esp+4]): CGuiStyleLabel* UI label control that fired the event.
 * - nEventType ([esp+8]): uint32_t event identifier; only event ID 1 or `&g_EventSelectAlt` (0x0075B528) are handled.
 * 
 * Key Structure Offsets:
 * - CGuiStyleMenu vtable + 0x08: virtual void ActivatePanel(uint32_t nPanelId).
 * - CGuiStyleMenu + 0x2C: CStyleController* m_pController (`CStyleRecord* m_pSelectedRecord` at +0x4C).
 * - CGuiStyleMenu + 0x2C4: CGuiStyleListWidget m_styleList (`CGuiStyleLabelArray m_aLabels` at +0x2D0, stride 0x1F0 per label; `GetPanelForIndex` at 0x0054BD00).
 * - CGuiStyleMenu + 0x1080: CStyleSelectionData* m_pStyleData (`uint32_t m_nSelectedStyleId` at +0x10).
 * - CGuiStyleLabel vtable + 0x40: `IsSelected()`; +0x44: `uint32_t m_nLabelId`.
 * - CStyleRecord + 0x18: `uint32_t m_nStyleId`; +0x1C: `int32_t m_bLocked`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nEventType` is neither 1 nor `&g_EventSelectAlt`, or if `m_pStyleData` or `pLabel` is null.
 * 2. If `pLabel->IsSelected()` returns non-zero, scans `m_styleList.m_aLabels` (with checked `operator[]` asserting at `../commoninclude\exobase.h` line 0x72B) for a matching `m_nLabelId`. If found, activates the panel returned by `GetPanelForIndex(i, 0)`; otherwise logs `"Couldn't find index of selected label in style icon list!\n"` via `OutputDebugStringA` and returns.
 * 3. Reads `m_pController->m_pSelectedRecord`: if unlocked (`m_bLocked == 0`), writes `m_nStyleId` to `m_pStyleData->m_nSelectedStyleId` and calls `RefreshSelectedStyle()` (0x0054C1E0); otherwise invokes `ShowLockedMessage(0x11DDB)` (0x0054BA10).
 * 
 * Compiler Codegen Notes:
 * Placing `ActivatePanel` in the `if (i < m_nNumElements)` branch and `OutputDebugStringA(...); return;` in the `else` branch produces the exact `jge` branch polarity and places the debug-log early return at L70..L76.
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
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* szMessage);

extern uint32_t g_EventSelectAlt;

class CGuiStyleLabel {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual int32_t IsSelected();

    uint8_t m_pad04[0x40];
    uint32_t m_nLabelId;
    uint8_t m_pad48[0x1A8];
};

class CGuiStyleLabelArray {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    CGuiStyleLabel* m_pElements;

    CGuiStyleLabel& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiStyleListWidget {
public:
    uint8_t m_pad00[0x0C];
    CGuiStyleLabelArray m_aLabels;

    uint32_t GetPanelForIndex(int32_t nIndex, int32_t nFlags);
};

struct CStyleRecord {
    uint8_t m_pad00[0x18];
    uint32_t m_nStyleId;
    int32_t m_bLocked;
};

struct CStyleController {
    uint8_t m_pad00[0x4C];
    CStyleRecord* m_pSelectedRecord;
};

struct CStyleSelectionData {
    uint8_t m_pad00[0x10];
    uint32_t m_nSelectedStyleId;
};

class CGuiStyleMenu {
public:
    virtual void V00();
    virtual void V01();
    virtual void ActivatePanel(uint32_t nPanelId);

    uint8_t m_pad04[0x28];
    CStyleController* m_pController;
    uint8_t m_pad30[0x294];
    CGuiStyleListWidget m_styleList;
    uint8_t m_pad2DC[0xDA4];
    CStyleSelectionData* m_pStyleData;

    void RefreshSelectedStyle();
    void ShowLockedMessage(uint32_t nStrRef);
    void OnStyleLabelEvent(CGuiStyleLabel* pLabel, uint32_t nEventType);
};

void CGuiStyleMenu::OnStyleLabelEvent(CGuiStyleLabel* pLabel, uint32_t nEventType) {
    if (nEventType != 1 && nEventType != (uint32_t)&g_EventSelectAlt) {
        return;
    }
    if (!m_pStyleData || !pLabel) {
        return;
    }

    if (pLabel->IsSelected()) {
        int32_t i = 0;
        for (; i < m_styleList.m_aLabels.m_nNumElements; ++i) {
            if (m_styleList.m_aLabels[i].m_nLabelId == pLabel->m_nLabelId) {
                break;
            }
        }
        if (i < m_styleList.m_aLabels.m_nNumElements) {
            ActivatePanel(m_styleList.GetPanelForIndex(i, 0));
        } else {
            OutputDebugStringA("Couldn't find index of selected label in style icon list!\n");
            return;
        }
    }

    CStyleRecord* pRec = m_pController->m_pSelectedRecord;
    if (pRec) {
        if (pRec->m_bLocked == 0) {
            m_pStyleData->m_nSelectedStyleId = pRec->m_nStyleId;
            RefreshSelectedStyle();
        } else {
            ShowLockedMessage(0x11DDB);
        }
    }
}
