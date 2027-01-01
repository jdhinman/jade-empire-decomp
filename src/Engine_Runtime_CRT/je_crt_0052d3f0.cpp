// Function: je_crt_0052d3f0
// Address:  0x0052d3f0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:54.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d3f0
/*
 * Notes:
 * Creates the large 0x15C4-byte child panel owned by this GUI parent. The child is constructed with the parent pointer, stored at this+0x7C, and registered through AddSubPanel(child, 1, 1). The two flag arguments match other Jade Empire screens that show and enable a newly attached sub-panel. SEH state 0 covers operator new and the child constructor so a throw frees the block. If new returns null, null is stored and passed to AddSubPanel. Modders resizing the child must keep 0x15C4 and the pointer slot at +0x7C. Changing the 1,1 flags alters whether the panel is shown or activated on create.
 */

#include "je_common.h"
class CGuiParent_d3f0;
class CGuiChild_d3f0 {
public:
    CGuiChild_d3f0(CGuiParent_d3f0* pParent);
    unsigned char m_data[0x15c4];
};
class CGuiParent_d3f0 {
public:
    unsigned char m_pad[0x7c];
    CGuiChild_d3f0* m_pChild;
    void AddSubPanel(CGuiChild_d3f0* p, int a, int b);
    void CreateChild();
};
void CGuiParent_d3f0::CreateChild() {
    m_pChild = new CGuiChild_d3f0(this);
    AddSubPanel(m_pChild, 1, 1);
}
