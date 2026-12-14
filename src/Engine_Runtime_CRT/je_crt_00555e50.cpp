// Function: je_crt_00555e50
// Address:  0x00555e50 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:45:50.324Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555e50
/*
 * Notes:
 * CGuiCompactListPanel::ForwardSelectCommand (VA 0x00555e50, 29 bytes) is a `__thiscall` UI input-forwarding handler in `Engine_Runtime_CRT.cpp` that checks whether the panel's currently focused child control (`m_pFocusedChild` at +0x2C) is distinct from its embedded primary child control at offset +0xD4, and if so, delegates command 0x0D (13) with `nParam` to `m_primaryChild.HandleCommand` via vtable slot 6 (+0x18).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the `CGuiCompactListPanel` instance. Offset +0x2C holds `CGuiChildControl* m_pFocusedChild` and offset +0xD4 holds the embedded polymorphic `CGuiChildControl m_primaryChild` whose vtable exposes `HandleCommand(int, int)` at offset +0x18.
 * - `nEventId` (`[esp+0x4]`, `int`): Incoming event/command slot overwritten in place with `0xD` for the tail-called virtual dispatch.
 * - `nParam` (`[esp+0x8]`, `int`): Second command parameter passed through unchanged on the stack.
 * 
 * Algorithm and Side Effects:
 * 1. Computes `&m_primaryChild` (`ecx = this + 0xD4`) and compares it with `m_pFocusedChild` (`[eax+0x2C]`).
 * 2. If the embedded child already holds focus (`==`), returns immediately via `ret 0x8` to avoid double-dispatching the input event.
 * 3. Otherwise loads the vtable pointer of `m_primaryChild`, writes `0xD` to `[esp+0x4]`, and tail-jumps to `[eax+0x18]`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the matching 8-byte `__thiscall` stack frames enable a direct virtual tail jump (`jmp DWORD PTR [eax+0x18]`) in 8 instructions with zero stack allocation.
 */

class CGuiChildControl {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void HandleCommand(int nCommandId, int nParam); // +0x18
};

class CGuiCompactListPanel {
public:
    unsigned char m_pad00[0x2c];
    CGuiChildControl* m_pFocusedChild; // +0x2c
    unsigned char m_pad30[0xa4];
    CGuiChildControl m_primaryChild;   // +0xd4

    void ForwardSelectCommand(int nEventId, int nParam);
};

void CGuiCompactListPanel::ForwardSelectCommand(int nEventId, int nParam) {
    if (m_pFocusedChild != &m_primaryChild) {
        m_primaryChild.HandleCommand(0xd, nParam);
    }
}
