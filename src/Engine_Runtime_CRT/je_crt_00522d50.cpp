// Function: je_crt_00522d50
// Address:  0x00522d50 (779 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:03:41.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522d50
/*
 * Notes:
 * Engine Subsystem & Purpose: CGuiControl::HandleInputEvent(int nEvent, CGuiMouseInfo* pMouse) (VA 0x00522D50, 779 bytes, Engine_Runtime_CRT.cpp / BioWare GUI subsystem) is the base virtual input-event dispatcher for interactive GUI controls (vtable slot +0x18). It processes focus/highlight transitions (0x1D highlight, 0x1E unhighlight, 0x29 activate), mouse capture/release and hit-testing events in range [0x21..0x28] (0x21 mouse hover/enter, 0x23 mouse press/release capture, 0x24 mouse click/drag verification against local coordinates), and finally dispatches the first registered member-function callback matching nEvent in m_aEventHandlers. Invoked by derived control handlers (0x005231A0, CGuiNavControl::HandleNavInput 0x00524120, 0x005248A0).
 * 
 * Calling Convention & Register Mapping: __thiscall virtual method taking this (CGuiControl*) in ECX (preserved in ESI), nEvent at [esp+0x10] (EBX), and pMouse/nParam at [esp+0x1C] (EDI), with an 8-byte local frame (sub esp, 0x8) holding local coordinates nY ([esp+0xC]) and nX ([esp+0x10]) and callee stack cleanup via ret 0x8. EBP is lazily saved only for the trailing callback-table scan loop.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CGuiControl: +0x00 vtable (+0x08 OnChildActivated, +0x10 GetPanel, +0x14 GetMouseCapture, +0x18 HandleInputEvent, +0x1C ReleaseMouse, +0x20 CaptureMouse, +0x24 HitCheckMouse, +0x34 SetHighlighted, +0x58 IsOverlayControl); +0x14 CGuiControl* m_pOwner; +0x28 CGuiControl* m_pParent; +0x2C CExoArrayList<CGuiEventEntry> m_aEventHandlers (+0x2C m_nNum, +0x30 m_nArraySize, +0x34 m_pElements with 12-byte entries: +0x00 m_pReceiver, +0x04 m_pCallback, +0x08 m_nEventId); +0x38 uint32_t m_nFlags (bit 3 = 0x08 mouse-clickable, bit 4 = 0x10 mouse-hoverable, bit 5 = 0x20 focus-activatable); +0x3C int m_nLastEvent; +0x40 CGuiMouseInfo* m_pLastEventParam.
 * - CGuiPanel: +0xA8 int m_bHasFocusList; +0xAC int m_bSuppressFocus; CGuiPanel::ContainsControl (0x00522580).
 * - CGuiMouseInfo: +0x00 int m_nX; +0x04 int m_nY; CGuiMouseInfo::GetGUILocalCoords (0x0051C290).
 * - Diagnostics: g_pExoBase->m_pDebug->WriteAssert (0x006531F0) at exobase.h line 0x72B (1835).
 * 
 * Edge Cases & Invariants: Event 0x23 returns early without firing m_aEventHandlers when either m_pParent->GetPanel() or this->GetPanel() has m_bHasFocusList set. On event 0x24, if HitCheckMouse fails, the captured control's local coordinates are re-transformed and hit-tested before forwarding event 0x21 to m_pParent. Only the first matching non-null callback in m_aEventHandlers executes.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Caching CGuiControl* pCaptured = m_pParent->GetMouseCapture() prior to calling pMouse->GetGUILocalCoords(pCaptured->m_pParent, &nX, &nY) in both the IsOverlayControl() branch and the hit-test-miss fallback branch prevents MSVC 7.1 from pre-pushing &nY/&nX ahead of the virtual call, allowing VC7.1's cross-jumping pass to tail-merge the if/else GetGUILocalCoords calls with mov ecx,edi; push eax at L82-L83 and aligning the scratch-register round-robin phase (eax/ecx/edx) across L85-L122 for an exact 281/281 instruction match.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiControl;
struct CGuiMouseInfo;

struct CGuiObject {
};

typedef void (CGuiObject::*GuiInputCallback)(CGuiControl* pControl, CGuiMouseInfo* pMouseInfo);

struct CGuiEventEntry {
    CGuiObject* m_pReceiver;
    GuiInputCallback m_pCallback;
    int m_nEventId;
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiPanel {
    uint8_t m_pad00[0xA8];
    int m_bHasFocusList;
    int m_bSuppressFocus;

    int ContainsControl(CGuiControl* pControl);
};

struct CGuiMouseInfo {
    int m_nX;
    int m_nY;

    void GetGUILocalCoords(CGuiControl* pParent, int* pX, int* pY);
};

struct CGuiControl {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void OnChildActivated(CGuiControl* pChild, int bState) = 0; // +0x08
    virtual void VFunc0C() = 0;
    virtual CGuiPanel* GetPanel() = 0;                                  // +0x10
    virtual CGuiControl* GetMouseCapture() = 0;                         // +0x14
    virtual void HandleInputEvent(int nEvent, CGuiMouseInfo* pMouse);   // +0x18
    virtual void ReleaseMouse(CGuiControl* pChild) = 0;                 // +0x1C
    virtual void CaptureMouse(CGuiControl* pChild) = 0;                 // +0x20
    virtual int HitCheckMouse(int nX, int nY) = 0;                      // +0x24
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void SetHighlighted(int bState) = 0;                        // +0x34
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual int IsOverlayControl() = 0;                                 // +0x58

    uint8_t m_pad04[0x10];
    CGuiControl* m_pOwner;                              // +0x14
    uint8_t m_pad18[0x10];
    CGuiControl* m_pParent;                             // +0x28
    CExoArrayList<CGuiEventEntry> m_aEventHandlers;     // +0x2C
    uint32_t m_nFlags;                                  // +0x38
    int m_nLastEvent;                                   // +0x3C
    CGuiMouseInfo* m_pLastEventParam;                   // +0x40
};

void CGuiControl::HandleInputEvent(int nEvent, CGuiMouseInfo* pMouse) {
    if (pMouse != 0) {
        switch (nEvent) {
        case 0x1d:
            SetHighlighted(1);
            break;
        case 0x1e:
            SetHighlighted(0);
            break;
        case 0x29:
            if (m_nFlags & 0x20) {
                if (m_pParent != 0) {
                    m_pParent->OnChildActivated(this, 1);
                } else {
                    SetHighlighted(1);
                }
            }
            break;
        }
    }

    if (nEvent >= 0x21 && nEvent <= 0x28 && m_pParent != 0) {
        CGuiControl* pOwner = m_pParent->m_pOwner;
        CGuiControl* pCap = 0;
        if (pOwner != 0) {
            pCap = pOwner->GetMouseCapture();
        }
        if (pCap != 0) {
            if (nEvent == 0x24 && (m_nFlags & 0x8)) {
                m_pParent->CaptureMouse(this);
                int nX = pMouse->m_nX;
                int nY = pMouse->m_nY;
                if (IsOverlayControl()) {
                    CGuiControl* pCaptured = m_pParent->GetMouseCapture();
                    pMouse->GetGUILocalCoords(pCaptured->m_pParent, &nX, &nY);
                } else {
                    pMouse->GetGUILocalCoords(m_pParent, &nX, &nY);
                }
                if (HitCheckMouse(nX, nY)) {
                    HandleInputEvent(0x29, pMouse);
                } else {
                    if (m_pParent->GetMouseCapture() != 0) {
                        nX = pMouse->m_nX;
                        nY = pMouse->m_nY;
                        CGuiControl* pCaptured = m_pParent->GetMouseCapture();
                        pMouse->GetGUILocalCoords(pCaptured->m_pParent, &nX, &nY);
                        m_pParent->GetMouseCapture()->HitCheckMouse(nX, nY);
                    }
                    m_pParent->HandleInputEvent(0x21, pMouse);
                }
            }
        } else if (nEvent == 0x21) {
            if (m_nFlags & 0x10) {
                if (m_pParent->GetPanel() != 0 && m_pParent->GetPanel()->m_bHasFocusList != 0) {
                    if (m_pParent->GetPanel()->ContainsControl(this)) {
                        m_pParent->OnChildActivated(this, 1);
                    }
                } else {
                    if (m_pParent->GetPanel() != 0) {
                        m_pParent->GetPanel()->m_bSuppressFocus = 1;
                    }
                    m_pParent->OnChildActivated(this, 1);
                    if (m_pParent->GetPanel() != 0) {
                        m_pParent->GetPanel()->m_bSuppressFocus = 0;
                    }
                }
            }
        } else if (nEvent == 0x23) {
            if (m_nFlags & 0x8) {
                if (m_pParent->GetPanel() != 0 && m_pParent->GetPanel()->m_bHasFocusList != 0) {
                    if (m_pParent->GetPanel()->ContainsControl(this)) {
                        m_pParent->ReleaseMouse(this);
                    }
                    return;
                } else if (GetPanel() != 0 && GetPanel()->m_bHasFocusList != 0) {
                    if (GetPanel()->ContainsControl(this)) {
                        m_pParent->ReleaseMouse(this);
                    }
                    return;
                } else {
                    m_pParent->ReleaseMouse(this);
                }
            }
        }
    }

    int nCount = m_aEventHandlers.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        CGuiEventEntry* pHandler = &m_aEventHandlers[i];
        if (pHandler->m_nEventId == nEvent && pHandler->m_pCallback != 0) {
            m_nLastEvent = nEvent;
            m_pLastEventParam = pMouse;
            (pHandler->m_pReceiver->*(pHandler->m_pCallback))(this, pMouse);
            break;
        }
    }
}
