// Function: je_ui_0051bcd0
// Address:  0x0051bcd0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:06.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bcd0
/*
 * Notes:
 * Subsystem & Role:
 * Owned-pointer teardown method (`CGuiPanel::ReleaseSubObject`, from `cgui.cpp` in `UI_GUI_Menus.cpp`) that deletes a polymorphic sub-object stored at offset `+0xc4` on `CGuiPanel` and clears the pointer to `NULL`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0xc4` (`m_pSubObject`): pointer to a polymorphic `CGuiPanelSubObject` with a virtual destructor in vtable slot 0.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI`, caches `this` (`ECX`) in `ESI`, and loads `m_pSubObject` from `[esi+0xc4]` into `ECX`.
 * 2. If `m_pSubObject` is non-null, loads its vtable pointer (`[ecx]`), pushes `1` (scalar delete flag), dispatches through vtable slot 0 (`call DWORD PTR [eax]`), and zeroes `[esi+0xc4]`.
 * 3. Restores `ESI` and returns.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, `if (m_pSubObject != 0) { delete m_pSubObject; m_pSubObject = 0; }` on a polymorphic type emits this exact 11-instruction, 31-byte function with zero stack delta.
 */

class CGuiPanelSubObject {
public:
    virtual ~CGuiPanelSubObject();
};

class CGuiPanel {
public:
    unsigned char m_pad00[0xc4];
    CGuiPanelSubObject* m_pSubObject;

    void ReleaseSubObject();
};

void CGuiPanel::ReleaseSubObject() {
    if (m_pSubObject != 0) {
        delete m_pSubObject;
        m_pSubObject = 0;
    }
}
