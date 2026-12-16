// Function: je_crt_00524410
// Address:  0x00524410 (929 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:50:18.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00524410
/*
 * Notes:
 * CGuiSlider::HandleInputEvent (0x00524410, 929 bytes, cguicontrol.cpp / Engine_Runtime_CRT.cpp) handles mouse, scroll-wheel, and keyboard/gamepad navigation input events for horizontal and vertical GUI slider widgets before delegating to CGuiControl::HandleInputEvent (0x00524120). Calling convention is __thiscall with CGuiSlider* this in ECX, two 32-bit stack arguments (int nEvent at [esp+4], void* pData at [esp+8], callee cleans via ret 0x8), void return, and a 0x10-byte local stack frame. Struct layout & callees: CGuiControl inherits a virtual table (+0x00; SetExtent at +0x04), CGuiExtent m_rect (+0x04: x, y, w, h), CGuiPanel* m_pParent (+0x28; vtable AsPanel +0x0C, AsContainer +0x10, OnControlNotify +0x18; m_pRootPanel at +0x14 with virtual IsMouseCaptured at +0x14), CExoArrayList<SGuiCallback> m_aCallbacks (+0x2C, 12-byte entries with member-function pointer callback and exobase.h line 0x72b bounds assert via g_pExoBase->m_pDebug->Assert at 0x006531f0), m_nLastCallbackEvent (+0x3C), and m_nLastCallbackParam (+0x40). CGuiSlider appends int m_nMaxValue (+0xA8), int m_nCurValue (+0xAC), char m_cSoundId (+0xB0), int m_nDragOffset (+0xB4), int m_nDragStartVal (+0xB8), and CGuiExtent m_thumbRect (+0x248, ContainsPoint at 0x0051b730). Callees include CGuiMouseData::AdjustToParent (0x0051c290), GetValueFromPosition (0x0051f610), SetCurValue (0x0051f5e0), CGuiManager::PlayGuiSound (0x0051bf00), and CGuiControl::HandleInputEvent (0x00524120). Behavior & edge cases: for mouse events 0x21..0x28, adjusts coordinates relative to m_pParent. During an active captured drag (m_nDragOffset >= 0), event 0x21 updates the slider value along the dominant axis within a 30-pixel perpendicular tolerance (reverting to m_nDragStartVal outside that tolerance), notifies m_pParent->OnControlNotify(0x2D, m_nCurValue), and invokes the first matching event-0x2D callback; event 0x24 clears m_nDragOffset to -1. When not dragging, event 0x22 applies wheel delta (clearing mouse flag 0x10) and event 0x23 starts a thumb drag (clearing flag 0x01). Non-mouse events with action +/-1 step the slider by +/-1 on vertical keys (0x0D/0x19) or horizontal keys (0x12/0x16). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: matching the sibling cguicontrol.cpp pattern from CGuiButton::HandleInputEvent (0x005241c0) — resolving CGuiManager* pBank = 0 via AsPanel()->GetGuiManager() or AsContainer()->AsPanel()->GetGuiManager() inside an inline helper — allows MSVC 7.1 to tail-merge the fallback lookup at L260-L275 while pre-coloring pBank directly into ECX (mov ecx,[eax+0x28]; test ecx,ecx; mov al,[esi+0xb0]; push eax; call) with zero extra moves across all 286/286 instructions.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiExtent {
    int x;
    int y;
    int w;
    int h;

    int ContainsPoint(int nX, int nY);
};

struct CGuiManager {
    void PlayGuiSound(char nSoundId);
};

struct CGuiPanel;

struct CGuiPanelBase {
    uint8_t m_pad00[0x28];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

struct CGuiContainer {
    uint8_t m_pad00[0x28];
    CGuiPanel* m_pParent;
    __forceinline CGuiPanelBase* AsPanel();
};

struct CGuiRootPanel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual int IsMouseCaptured() = 0; // +0x14
};

struct CGuiPanel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual CGuiPanelBase* AsPanel() = 0;         // +0x0C
    virtual CGuiContainer* AsContainer() = 0;   // +0x10
    virtual void VFunc14() = 0;
    virtual void OnControlNotify(int nEvent, int nVal) = 0; // +0x18

    uint8_t m_pad04[0x10];
    CGuiRootPanel* m_pRootPanel;                           // +0x14

    __forceinline int IsMouseCaptured() {
        return m_pRootPanel && m_pRootPanel->IsMouseCaptured();
    }
};

__forceinline CGuiPanelBase* CGuiContainer::AsPanel() {
    return m_pParent->AsPanel();
}

struct CGuiMouseData {
    int m_nX;
    int m_nY;
    uint8_t m_pad08[0x24];
    uint32_t m_nFlags;                                     // +0x2C
    uint8_t m_pad30[0x08];
    int m_nWheelDelta;                                     // +0x38

    void AdjustToParent(CGuiPanel* pParent, int* pX, int* pY);
};

struct CGuiControl;

struct CGuiHandler {
};

typedef void (CGuiHandler::*GuiCallbackFn)(CGuiControl*, int);

struct SGuiCallback {
    CGuiHandler* m_pTarget;
    GuiCallbackFn m_pFunc;
    int m_nEvent;
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nAlloc;
    T* m_pElement;

    __forceinline T& operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIdx];
    }
};

struct CGuiControl {
    virtual void VFunc00() = 0;
    virtual void UpdateRect(CGuiExtent* pRect) = 0;          // +0x04

    CGuiExtent m_rect;                                       // +0x04
    uint8_t m_pad14[0x14];
    CGuiPanel* m_pParent;                                  // +0x28
    CExoArrayList<SGuiCallback> m_aCallbacks;              // +0x2C
    uint8_t m_pad38[0x04];
    int m_nLastCallbackEvent;                              // +0x3C
    int m_nLastCallbackParam;                              // +0x40
    uint8_t m_pad44[0x64];

    void HandleInputEvent(int nEvent, void* pData);
};

struct CGuiSlider : public CGuiControl {
    int m_nMaxValue;                                         // +0xA8
    int m_nCurValue;                                         // +0xAC
    char m_cSoundId;                                       // +0xB0
    uint8_t m_padB1[0x03];
    int m_nDragOffset;                                     // +0xB4
    int m_nDragStartVal;                                   // +0xB8
    uint8_t m_padBC[0x18C];
    CGuiExtent m_thumbRect;                                  // +0x248

    int GetValueFromPosition(int nPos);
    void SetCurValue(int nVal);
    __forceinline void SetCurValueInline(int nVal) {
        if (nVal < 0) {
            nVal = 0;
        } else if (nVal > m_nMaxValue) {
            nVal = m_nMaxValue;
        }
        m_nCurValue = nVal;
        UpdateRect(&m_rect);
    }

    __forceinline void PlayChangeSound() {
        if (m_pParent) {
            CGuiManager* pBank = 0;
            if (m_pParent->AsPanel()) {
                pBank = m_pParent->AsPanel()->GetGuiManager();
            } else if (m_pParent->AsContainer()) {
                pBank = m_pParent->AsContainer()->AsPanel()->GetGuiManager();
            }
            if (pBank) {
                pBank->PlayGuiSound(m_cSoundId);
            }
        }
    }

    void HandleInputEvent(int nEvent, void* pData);
};

void CGuiSlider::HandleInputEvent(int nEvent, void* pData) {
    int bChanged = 0;

    if (nEvent >= 0x21 && nEvent <= 0x28) {
        int nMouseX = ((CGuiMouseData*)pData)->m_nX;
        int nMouseY = ((CGuiMouseData*)pData)->m_nY;
        ((CGuiMouseData*)pData)->AdjustToParent(m_pParent, &nMouseX, &nMouseY);

        CGuiRootPanel* pRoot = m_pParent->m_pRootPanel;
        if (pRoot && pRoot->IsMouseCaptured() && m_nDragOffset >= 0) {
            if (nEvent == 0x21) {
                int nOldVal = m_nCurValue;
                int nCheckVal = m_nCurValue;
                if (m_rect.h > m_rect.w) {
                    if (nMouseX >= m_rect.x - 30 && nMouseX <= m_rect.x + m_rect.w + 30) {
                        int nNewVal = GetValueFromPosition(nMouseY - m_nDragOffset);
                        if (nOldVal != nNewVal) {
                            SetCurValue(nNewVal);
                            bChanged = 1;
                        }
                    } else {
                        if (nOldVal != m_nDragStartVal) {
                            SetCurValue(m_nDragStartVal);
                            bChanged = 1;
                        }
                    }
                } else {
                    if (nMouseY >= m_rect.y - 30 && nMouseY <= m_rect.y + m_rect.h + 30) {
                        int nNewVal = GetValueFromPosition(nMouseX - m_nDragOffset);
                        if (nOldVal != nNewVal) {
                            SetCurValue(nNewVal);
                            bChanged = 1;
                        }
                    } else {
                        if (nOldVal != m_nDragStartVal) {
                            SetCurValue(m_nDragStartVal);
                            bChanged = 1;
                        }
                    }
                }

                if (m_nCurValue != nCheckVal) {
                    m_pParent->OnControlNotify(0x2D, m_nCurValue);
                    int nCount = m_aCallbacks.m_nNum;
                    int nVal = m_nCurValue;
                    for (int i = 0; i < nCount; ++i) {
                        SGuiCallback& cb = m_aCallbacks[i];
                        if (cb.m_nEvent == 0x2D && cb.m_pFunc != 0) {
                            m_nLastCallbackEvent = 0x2D;
                            m_nLastCallbackParam = nVal;
                            (cb.m_pTarget->*cb.m_pFunc)(this, nVal);
                            break;
                        }
                    }
                }
            } else if (nEvent == 0x24) {
                m_nDragOffset = -1;
            }
        } else {
            if (nEvent == 0x22) {
                CGuiMouseData* pMouse = (CGuiMouseData*)pData;
                int nOldVal = m_nCurValue;
                SetCurValue(nOldVal + pMouse->m_nWheelDelta);
                bChanged = (nOldVal != m_nCurValue);
                pMouse->m_nFlags &= ~0x10;
            } else if (nEvent == 0x23) {
                if (m_thumbRect.ContainsPoint(nMouseX, nMouseY)) {
                    m_nDragStartVal = m_nCurValue;
                    if (m_rect.h > m_rect.w) {
                        m_nDragOffset = nMouseY - m_thumbRect.y;
                    } else {
                        m_nDragOffset = nMouseX - m_thumbRect.x;
                    }
                    ((CGuiMouseData*)pData)->m_nFlags &= ~1;
                }
            }
        }
    } else {
        int nAction = (int)pData;
        if (nAction == 1 || nAction == -1) {
            if (m_rect.h > m_rect.w) {
                switch (nEvent) {
                case 0x0D:
                    bChanged = (m_nCurValue != m_nMaxValue);
                    SetCurValueInline(m_nCurValue + 1);
                    break;
                case 0x19:
                    bChanged = (m_nCurValue != 0);
                    SetCurValue(m_nCurValue - 1);
                    break;
                }
            } else {
                switch (nEvent) {
                case 0x12:
                    bChanged = (m_nCurValue != 0);
                    SetCurValueInline(m_nCurValue - 1);
                    break;
                case 0x16:
                    bChanged = (m_nCurValue != m_nMaxValue);
                    SetCurValue(m_nCurValue + 1);
                    break;
                }
            }
        }
    }

    if (bChanged) {
        PlayChangeSound();
    }

    CGuiControl::HandleInputEvent(nEvent, pData);
}
