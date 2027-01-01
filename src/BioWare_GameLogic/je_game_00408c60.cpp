// Function: je_game_00408c60
// Address:  0x00408c60 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:55.576Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408c60
/*
 * Notes:
 * Creates a 0x2C8-byte child panel for this game GUI parent. The child is constructed with the parent this pointer, stored at +0x64, and attached with AddSubPanel(child, 0, 1). Unlike the 0052d3f0 sibling, the first flag is 0, so this panel is registered without the first show/enable bit. SEH covers construction. A null new result is stored and forwarded. Modders must preserve sizeof 0x2C8 and the +0x64 slot. Callers are the screen setup paths at 00409200 and 004b2dc0, so this runs when those screens build their child UI.
 */

#include "je_common.h"
class CGuiParent_8c60;
class CGuiChild_8c60 {
public:
    CGuiChild_8c60(CGuiParent_8c60* pParent);
    unsigned char m_data[0x2c8];
};
class CGuiParent_8c60 {
public:
    unsigned char m_pad[0x64];
    CGuiChild_8c60* m_pChild;
    void AddSubPanel(CGuiChild_8c60* p, int a, int b);
    void CreateChild();
};
void CGuiParent_8c60::CreateChild() {
    m_pChild = new CGuiChild_8c60(this);
    AddSubPanel(m_pChild, 0, 1);
}
