// Function: je_ui_0051bc70
// Address:  0x0051bc70 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:13.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bc70
/*
 * Notes:
 * BioWare Aurora Engine GUI panel forwarding method `CGuiPanel::SelectListEntry(int nIndex)` (21 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Forwards a single-index selection request from a parent GUI panel to an embedded list widget member (`+0x58`) inside its child container object (`+0x60`), passing `bNotify = 0`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGuiPanel*` instance.
 *   - `+0x60`: `CGuiContainer* m_pContainer` — child container holding embedded `CGuiListWidget m_listWidget` at `+0x58`.
 * - `nIndex` (`[esp+0x4]`): Zero-based list entry index to select.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nIndex` from `[esp+0x4]` into `eax` and dereferences `m_pContainer` from `[ecx+0x60]` into `ecx`.
 * 2. Pushes `0` and `nIndex`, adjusts `ecx` by `+0x58` to point to `m_listWidget`, and invokes `CGuiListWidget::SelectItem(nIndex, 0)` (`0x00526B70`).
 * 3. Returns the callee's status and cleans 4 bytes of stack arguments (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` schedules `add ecx, 0x58` after pushing both arguments, producing the exact 7-instruction frameless sequence.
 */

class CGuiListWidget { public: int SelectItem(int nIndex, int bNotify); };
class CGuiContainer { public: unsigned char m_pad00[0x58]; CGuiListWidget m_listWidget; };
class CGuiPanel
{
public:
    unsigned char m_pad00[0x60];
    CGuiContainer* m_pContainer;
    int SelectListEntry(int nIndex);
};
int CGuiPanel::SelectListEntry(int nIndex)
{
    return m_pContainer->m_listWidget.SelectItem(nIndex, 0);
}
