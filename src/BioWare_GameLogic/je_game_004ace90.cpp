// Function: je_game_004ace90
// Address:  0x004ace90 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:56.560Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ace90
/*
 * Notes:
 * Creates a 0x18F0-byte child panel and stores it at this+0x6C before AddSubPanel(child, 0, 1). Same create/register pattern as 00408c60 with a larger child and a different pointer slot. SEH state 0 protects the constructor. Modders changing this screen's child layout must keep the 0x18F0 allocation size and the +0x6C pointer. The 0,1 flags match the other game-screen child create path; swapping them changes how the panel is shown when the parent at 004b2dc0 builds its UI.
 */

#include "je_common.h"
class CGuiParent_ce90;
class CGuiChild_ce90 {
public:
    CGuiChild_ce90(CGuiParent_ce90* pParent);
    unsigned char m_data[0x18f0];
};
class CGuiParent_ce90 {
public:
    unsigned char m_pad[0x6c];
    CGuiChild_ce90* m_pChild;
    void AddSubPanel(CGuiChild_ce90* p, int a, int b);
    void CreateChild();
};
void CGuiParent_ce90::CreateChild() {
    m_pChild = new CGuiChild_ce90(this);
    AddSubPanel(m_pChild, 0, 1);
}
