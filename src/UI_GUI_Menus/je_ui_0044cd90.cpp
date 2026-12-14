// Function: je_ui_0044cd90
// Address:  0x0044cd90 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:49.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044cd90
/*
 * Notes:
 * Subsystem & Role:
 * UI/dialog entry default constructor CUIConversationNode::CUIConversationNode in UI_GUI_Menus.cpp. Constructs the embedded 12-byte CExoString at offset +0x00 (0x00653480), zeroes fields at +0x0C and +0x10, sets the node/index ID at +0x14 to -1 (0xFFFFFFFF), and returns this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIConversationNode* instance being constructed:
 *   - +0x00..+0x0B: CExoString12 m_sText.
 *   - +0x0C, +0x10: int fields initialized to 0.
 *   - +0x14: int m_nNodeId initialized to -1.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and calls CExoString12::CExoString12().
 * 2. Zeroes [esi+0x0C] and [esi+0x10], writes -1 to [esi+0x14], restores ESI, and returns this in EAX.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 constructor cleanly with zero stack delta.
 */

class CExoString12 {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;
    CExoString12();
};

class CUIConversationNode {
public:
    CExoString12 m_sText;
    int m_nField0C;
    int m_nField10;
    int m_nNodeId;

    CUIConversationNode();
};

CUIConversationNode::CUIConversationNode() {
    m_nField0C = 0;
    m_nField10 = 0;
    m_nNodeId = -1;
}
