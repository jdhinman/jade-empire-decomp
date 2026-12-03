// Function: je_ui_0051b920
// Address:  0x0051b920 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:00.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051b920
/*
 * Notes:
 * Purpose: Frame-update tick for a GUI menu/widget in UI_GUI_Menus.cpp that advances an active countdown timer, notifies a listener upon expiration, and delegates the tick to an embedded sub-object.
 * 
 * Struct Offsets:
 * - +0x28: CGuiCallback* m_pCallback — pointer to a polymorphic handler whose virtual method at vtable offset +0x4 (slot 1, __thiscall taking CGuiMenu*) is invoked when the timer expires.
 * - +0x74: float m_fTimer — countdown timer in seconds.
 * - +0x80: CGuiSubObject m_subObject — embedded component whose __thiscall update method (je_crt_0052a880) is always called with (this, fDelta).
 * 
 * ABI & Codegen Rationale:
 * - __thiscall member method (this in ECX, 1 float stack arg, callee cleanup ret 0x4) preserving ESI.
 * - Default x87 float semantics emit fld/fcomp 0.0f/fnstsw ax/test ah, 0x41/jne for `m_fTimer > 0.0f`, followed by `fsub` and `fst` keeping the result in ST(0) for `fcomp 0.0f/test ah, 0x41/jp` (`m_fTimer <= 0.0f`). Assigning 0.0f stores immediate 0x0 directly to memory, and forwarding `fDelta` copies the stack DWORD via `mov ecx, [esp+0x8]; push ecx`.
 * 
 * Edge Cases:
 * - When `m_fTimer <= 0.0f` (or NaN) on entry, the timer branch is skipped and `m_pCallback` is not invoked, while `m_subObject.Update` still executes.
 * - `m_pCallback` is dereferenced without a null check when `m_fTimer` reaches <= 0.0f, so `this+0x28` must be valid whenever `m_fTimer > 0.0f`.
 */

#include "je_common.h"

class CGuiMenu;

class CGuiCallback {
public:
    virtual void Slot0();
    virtual void OnTimerExpired(CGuiMenu* pMenu);
};

class CGuiSubObject {
public:
    void Update(CGuiMenu* pMenu, float fDelta);
};

class CGuiMenu {
public:
    uint8_t m_pad00[0x28];
    CGuiCallback* m_pCallback;
    uint8_t m_pad2C[0x48];
    float m_fTimer;
    uint8_t m_pad78[0x08];
    CGuiSubObject m_subObject;

    void sub_0051b920(float fDelta);
};

void CGuiMenu::sub_0051b920(float fDelta) {
    if (m_fTimer > 0.0f) {
        m_fTimer -= fDelta;
        if (m_fTimer <= 0.0f) {
            m_pCallback->OnTimerExpired(this);
            m_fTimer = 0.0f;
        }
    }
    m_subObject.Update(this, fDelta);
}
