// Function: je_game_00511d80
// Address:  0x00511d80 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:01:46.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00511d80
/*
 * Notes:
 * CAreaVisualElement::ClearHighlightNodes (0x00511D80, 100 bytes, BioWare_GameLogic.cpp) resets the active highlight state of an area visual element and zeroes out tint color and opacity on its attached Aurora effect nodes.
 * 
 * Parameters & Layout:
 * - this (CAreaVisualElement*): visual element controller holding CAurEffectNode* m_pPrimaryNode (+0x4C), CAurEffectNode* m_pSecondaryNode (+0x50), int m_nActiveState (+0x88), and int m_bPreservePrimary (+0x134).
 * - CAurEffectNode: provides virtual SetOpacity(int, int) at vtable +0x8C and SetTintColor(int, int, int, int) at vtable +0x90.
 * 
 * Algorithm & Side Effects:
 * Unconditionally clears m_nActiveState (+0x88) to 0. If m_bPreservePrimary (+0x134) is zero and m_pPrimaryNode (+0x4C) is non-null, invokes m_pPrimaryNode->SetTintColor(0, 0, 0, 3) (vtable +0x90) followed by m_pPrimaryNode->SetOpacity(0, 3) (vtable +0x8C). Next, unconditionally checks if m_pSecondaryNode (+0x50) is non-null and performs the identical SetTintColor(0, 0, 0, 3) and SetOpacity(0, 3) calls on it.
 * 
 * Modding & Codegen Notes:
 * Clears interactive highlight/selection tinting on world or map visual overlays while respecting m_bPreservePrimary (+0x134) for locked/pinned primary indicators. Flag value 3 instructs the Aurora node setter to propagate changes through child nodes.
 */

#include "je_common.h"

class CAurEffectNode {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void Pad27() = 0; virtual void Pad28() = 0; virtual void Pad29() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0;
    virtual void Pad33() = 0; virtual void Pad34() = 0;
    virtual void SetOpacity(int nOpacity, int nFlags) = 0;
    virtual void SetTintColor(int nR, int nG, int nB, int nFlags) = 0;
};

class CAreaVisualElement {
public:
    unsigned char m_pad00[0x4C];
    CAurEffectNode* m_pPrimaryNode;
    CAurEffectNode* m_pSecondaryNode;
    unsigned char m_pad54[0x34];
    int m_nActiveState;
    unsigned char m_pad8C[0xA8];
    int m_bPreservePrimary;

    void ClearHighlightNodes();
};

void CAreaVisualElement::ClearHighlightNodes() {
    m_nActiveState = 0;
    if (!m_bPreservePrimary && m_pPrimaryNode) {
        m_pPrimaryNode->SetTintColor(0, 0, 0, 3);
        m_pPrimaryNode->SetOpacity(0, 3);
    }
    if (m_pSecondaryNode) {
        m_pSecondaryNode->SetTintColor(0, 0, 0, 3);
        m_pSecondaryNode->SetOpacity(0, 3);
    }
}
