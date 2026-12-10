// Function: je_ui_005241c0
// Address:  0x005241c0 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:49:42.629Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005241c0
/*
 * Notes:
 * CGuiButton::HandleInputEvent processes GUI button activation input events (source file .\cguicontrol.cpp, line 0x3D9), dispatching button-press callbacks to the owning panel's event target before delegating to the base CGuiControl input handler.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiButton* inheriting CGuiControl with m_pParent (CGuiNode* at +0x28) and m_nButtonId (uint8_t at +0x48).
 * - nEvent ([esp+4]): int32_t GUI event code (5, 9, or 0x29 handled here).
 * - nData ([esp+8]): int32_t event payload (must be nonzero, and equal to 1 or the address of g_InputEventSpecial to trigger activation).
 * - CGuiNode exposes virtual downcast accessors AsPanel() (vtable +0x0C) and AsContainer() (vtable +0x10). CGuiPanel holds CGuiEventTarget* m_pEventTarget at +0x28; CGuiContainer holds CGuiNode* m_pParentNode at +0x28.
 * 
 * Algorithm & Side Effects:
 * 1. If nData is nonzero, switches on nEvent. For event 9, queries GetEventContext(5, ...) and GetEventContext(9, ...); if the release context pointer is null or differs from the press context pointer or sub-ID, breaks out without activating. Otherwise falls through into cases 5 and 0x29.
 * 2. When nData == 1 or nData == (int32_t)&g_InputEventSpecial and m_pParent is non-null, resolves pTarget via AsPanel()->GetEventTarget() or AsContainer()->GetOwnerPanel()->GetEventTarget(). If neither downcast succeeds, logs an error via g_pExoBase->m_pDebugLogger citing .\cguicontrol.cpp line 0x3D9.
 * 3. If pTarget is non-null, calls pTarget->OnButtonPressed(m_nButtonId).
 * 4. Always invokes HandleBaseInputEvent(nEvent, nData) on exit.
 * 
 * Codegen Details:
 * Inlining GetEventTarget() and GetOwnerPanel() eliminates intermediate eax->ecx moves, while keeping a single HandleBaseInputEvent() call at function tail lets MSVC 7.1 tail-duplicate all three exits with exact push ebx / push edi / mov ecx, esi scheduling across all 100 instructions.
 */

class CDebugLogger {
public:
    void LogError(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint32_t m_pad00[2];
    CDebugLogger* m_pDebugLogger;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_InputEventSpecial;

class CGuiEventTarget {
public:
    void OnButtonPressed(uint8_t nButtonId);
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiEventTarget* m_pEventTarget;

    CGuiEventTarget* GetEventTarget() { return m_pEventTarget; }
};

class CGuiContainer;

class CGuiNode {
public:
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual CGuiPanel* AsPanel() = 0;
    virtual CGuiContainer* AsContainer() = 0;
};

class CGuiContainer {
public:
    uint8_t m_pad00[0x28];
    CGuiNode* m_pParentNode;

    CGuiPanel* GetOwnerPanel() { return m_pParentNode->AsPanel(); }
};

class CGuiControl {
public:
    uint8_t m_pad00[0x28];
    CGuiNode* m_pParent;
    uint8_t m_pad2C[0x1C];
    uint8_t m_nButtonId;

    void GetEventContext(int32_t nEvent, void** ppSource, int32_t* pSubId);
    void HandleBaseInputEvent(int32_t nEvent, int32_t nData);
};

class CGuiButton : public CGuiControl {
public:
    void HandleInputEvent(int32_t nEvent, int32_t nData);
};

void CGuiButton::HandleInputEvent(int32_t nEvent, int32_t nData) {
    if (nData != 0) {
        switch (nEvent) {
            case 9: {
                void* pDownSource;
                int32_t nDownSub;
                void* pUpSource;
                int32_t nUpSub;
                GetEventContext(5, &pDownSource, &nDownSub);
                GetEventContext(9, &pUpSource, &nUpSub);
                if (!pUpSource || pUpSource != pDownSource || nUpSub != nDownSub) {
                    break;
                }
            }
            case 5:
            case 0x29:
                if (nData == 1 || nData == (int32_t)&g_InputEventSpecial) {
                    if (m_pParent) {
                        CGuiEventTarget* pTarget = 0;
                        if (m_pParent->AsPanel()) {
                            pTarget = m_pParent->AsPanel()->GetEventTarget();
                        } else if (m_pParent->AsContainer()) {
                            pTarget = m_pParent->AsContainer()->GetOwnerPanel()->GetEventTarget();
                        } else {
                            g_pExoBase->m_pDebugLogger->LogError(
                                0x3D9,
                                ".\\cguicontrol.cpp",
                                "CGuiButton::HandleInputEvent - Afoot is a bad thing"
                            );
                        }
                        if (pTarget) {
                            pTarget->OnButtonPressed(m_nButtonId);
                        }
                    }
                }
                break;
        }
    }
    HandleBaseInputEvent(nEvent, nData);
}
