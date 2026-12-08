// Function: je_crt_00556140
// Address:  0x00556140 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:19:39.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556140
/*
 * Notes:
 * Purpose: asks an embedded widget (+0xbe4) to handle event 0x19, but only when that widget is not already the screen's focused control. Layout facts: the focus pointer lives at +0x2c of the screen (the common UI focus slot); the widget is polymorphic and its virtual slot 6 (offset 0x18) takes (int nEvent, int nParam). Signature: void __thiscall Forward(int nUnused, int nParam), ret 8. The first argument is discarded and replaced by 0x19; nParam is passed through untouched. If the widget already has focus the function returns without doing anything. Compiler notes (MSVC 2003 /O2): comparing the focus pointer to &m_Widget (not a computed offset) yields the lea + cmp form, and the early-out structure makes the compiler emit a tail jmp followed by a ret 8 for the no-op path. Sibling with the same shape: 0x00555e30 (widget at +0xd4). The unconditional 23-byte thunks nearby (0x00556100, 0x00556120) target the same +0xbe4 widget with events 0x2e/0x2f.
 */

struct CWidget {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void Notify(int nEvent, int nParam);
};
struct CScreenG {
    char m_aPad0[0x2c];
    void* m_pFocus;
    char m_aPad[0xbe4 - 0x30];
    CWidget m_Widget;
    void Forward(int nUnused, int nParam);
};
void CScreenG::Forward(int nUnused, int nParam)
{
    if (m_pFocus != &m_Widget) {
        m_Widget.Notify(0x19, nParam);
    }
}
