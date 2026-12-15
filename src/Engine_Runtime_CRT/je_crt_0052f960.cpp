// Function: je_crt_0052f960
// Address:  0x0052f960 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:38:50.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052f960
/*
 * Notes:
 * CGuiModalPanel::OnConfirmClose (Engine_Runtime_CRT.cpp, VA 0x0052F960, 85 bytes, __thiscall ret 8) closes modal panel 7, invokes an optional registered member-function callback, and clears any active GUI overlay.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CGuiModalPanel instance. Owner interface pointer at +0x28 (vtable[0] returns CGuiManager*); embedded CCallbackSlot at +0x173C with target object pointer at +0x1758 (+0x1C within slot) and single-inheritance member-function pointer at +0x1760 (+0x24 within slot).
 * - `nControlId`, `nEventId` ([esp+8], [esp+0xC]): standard GUI event handler parameters (unused).
 * - Global `g_pAppMaster` (0x0076C924): overlay/GUI manager pointer at +0xB4, active overlay pointer at +0x54 (virtual ClearOverlay at vtable +0x44).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the GUI manager via `m_pOwner->GetGuiManager()` and calls `ClosePanel(7)` (0x005613A0).
 * 2. If both `m_callbackSlot.m_pTarget` and `m_callbackSlot.m_pfnCallback` are non-null, invokes `(m_pTarget->*m_pfnCallback)(&m_callbackSlot)` passing `m_pTarget` in ECX and `&m_callbackSlot` (`this + 0x173C`) on the stack.
 * 3. Checks `g_pAppMaster->m_pOverlayManager->m_pActiveOverlay`; if non-null, calls vtable +0x44 with argument `0` and resets the pointer to null.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2: 0-arg virtual `GetGuiManager()` lets `push 7` hoist ahead of `call [eax]` for `ClosePanel(7)`, and single-inheritance member-function pointer invocation emits `mov ecx, [esi+0x1758]; mov eax, [esi+0x1760]; add esi, 0x173c; push esi; call eax`.
 */

#include "je_common.h"

struct CGuiManager {
    void ClosePanel(int32_t nPanelId);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager();
};

struct CCallbackTarget;
struct CCallbackSlot;
typedef void (CCallbackTarget::*PanelCallbackFn)(CCallbackSlot*);

struct CCallbackTarget {
    int32_t m_nDummy;
};

struct CCallbackSlot {
    uint8_t m_pad00[0x1c];
    CCallbackTarget* m_pTarget;
    uint32_t m_nReserved;
    PanelCallbackFn m_pfnCallback;
};

struct CModalOverlay {
    virtual void Vf00();
    virtual void Vf04();
    virtual void Vf08();
    virtual void Vf0c();
    virtual void Vf10();
    virtual void Vf14();
    virtual void Vf18();
    virtual void Vf1c();
    virtual void Vf20();
    virtual void Vf24();
    virtual void Vf28();
    virtual void Vf2c();
    virtual void Vf30();
    virtual void Vf34();
    virtual void Vf38();
    virtual void Vf3c();
    virtual void Vf40();
    virtual void ClearOverlay(int32_t bImmediate);
};

struct CGuiOverlayManager {
    uint8_t m_pad00[0x54];
    CModalOverlay* m_pActiveOverlay;
};

struct CAppMaster {
    uint8_t m_pad00[0xb4];
    CGuiOverlayManager* m_pOverlayManager;
};

extern CAppMaster* g_pAppMaster;

class CGuiModalPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiOwner* m_pOwner;
    uint8_t m_pad2c[0x1710];
    CCallbackSlot m_callbackSlot;

    void OnConfirmClose(int32_t nControlId, int32_t nEventId);
};

void CGuiModalPanel::OnConfirmClose(int32_t nControlId, int32_t nEventId) {
    m_pOwner->GetGuiManager()->ClosePanel(7);
    if (m_callbackSlot.m_pTarget != 0 && m_callbackSlot.m_pfnCallback != 0) {
        (m_callbackSlot.m_pTarget->*m_callbackSlot.m_pfnCallback)(&m_callbackSlot);
    }
    CGuiOverlayManager* pOverlayMgr = g_pAppMaster->m_pOverlayManager;
    CModalOverlay* pOverlay = pOverlayMgr->m_pActiveOverlay;
    if (pOverlay != 0) {
        pOverlay->ClearOverlay(0);
        pOverlayMgr->m_pActiveOverlay = 0;
    }
}
