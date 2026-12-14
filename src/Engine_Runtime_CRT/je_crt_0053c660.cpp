// Function: je_crt_0053c660
// Address:  0x0053c660 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:33.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c660
/*
 * Notes:
 * CGuiDialogPanel::DismissPanel (VA 0x0053c660, 27 bytes) is a `__thiscall` UI panel event handler in `Engine_Runtime_CRT.cpp` that clears flag bit 2 (0x04) in the panel's status byte at offset +0x49 and dispatches event code 0x2E (46) through an embedded polymorphic subobject at offset +0x220C.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the dialog panel instance. Offset +0x049 holds a byte flag field (`m_nPanelFlags`), and offset +0x220C contains an embedded polymorphic member (`CGuiNotificationRouter m_router`) whose vtable has `SendEvent(int)` at offset +0x18 (slot 6).
 * - `nReason` (`[esp+0x4]`, `int`): Unused incoming 32-bit argument slot, overwritten in place with the constant 0x2E for the tail-called virtual dispatch.
 * 
 * Algorithm and Side Effects:
 * 1. Clears bit 2 (`& 0xFB`) in `m_nPanelFlags` at `this+0x49` (deactivating/marking the panel dismissed).
 * 2. Loads the vtable pointer of the embedded member at `this+0x220C` into `eax`, adjusts `ecx` by `+0x220C` to point to `m_router`, overwrites `[esp+0x4]` with `0x2E`, and tail-jumps to `[eax+0x18]`.
 * 
 * Compiler Codegen:
 * Because `SendEvent(int)` shares the same 4-byte `__thiscall` stack argument layout as `DismissPanel(int)`, MSVC 7.1 `/O2 /Oy` emits a zero-overhead virtual tail call (`jmp DWORD PTR [eax+0x18]`).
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

class CGuiDialogPanel {
public:
    unsigned char m_pad00[0x49];
    unsigned char m_nPanelFlags;              // +0x049
    unsigned char m_pad4a[0x21c2];
    CGuiNotificationRouter m_router;          // +0x220c

    void DismissPanel(int nReason);
};

void CGuiDialogPanel::DismissPanel(int nReason) {
    m_nPanelFlags &= ~0x04;
    m_router.SendEvent(0x2e);
}
