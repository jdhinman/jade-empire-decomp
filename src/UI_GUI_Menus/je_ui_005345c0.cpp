// Function: je_ui_005345c0
// Address:  0x005345c0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:58.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005345c0
/*
 * Notes:
 * CGuiMenuOverlay::DismissOverlay (VA 0x005345c0, 27 bytes) is a `__thiscall` UI menu handler in `UI_GUI_Menus.cpp` (sibling to `CGuiDialogPanel::DismissPanel` at 0x0053c660) that clears bit 2 (0x04) in the overlay's status byte at offset +0x49 and dispatches event code 0x2E (46) through an embedded polymorphic router member at offset +0xA00.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the menu overlay instance. Offset +0x049 stores a byte flag field (`m_nOverlayFlags`), and offset +0xA00 holds an embedded polymorphic member (`CGuiNotificationRouter m_router`) whose vtable exposes `SendEvent(int)` at offset +0x18 (slot 6).
 * - `nReason` (`[esp+0x4]`, `int`): Unused 32-bit stack parameter slot reused in place for the tail-called virtual dispatch argument `0x2E`.
 * 
 * Algorithm and Side Effects:
 * 1. Clears bit 2 (`& 0xFB`) in `m_nOverlayFlags` at `this+0x49`.
 * 2. Loads the vtable pointer at `this+0xA00` into `eax`, adjusts `ecx` to `this+0xA00`, writes `0x2E` into `[esp+0x4]`, and tail-jumps to `[eax+0x18]`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, the matching single-argument `__thiscall` signatures allow a direct virtual tail jump (`jmp DWORD PTR [eax+0x18]`) in 5 instructions with zero stack allocation.
 */

class CGuiNotificationRouter {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void SendEvent(int nEventId); // +0x18
};

class CGuiMenuOverlay {
public:
    unsigned char m_pad00[0x49];
    unsigned char m_nOverlayFlags;            // +0x049
    unsigned char m_pad4a[0x9b6];
    CGuiNotificationRouter m_router;          // +0xa00

    void DismissOverlay(int nReason);
};

void CGuiMenuOverlay::DismissOverlay(int nReason) {
    m_nOverlayFlags &= ~0x04;
    m_router.SendEvent(0x2e);
}
