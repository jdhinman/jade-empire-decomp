// Function: je_ui_00528780
// Address:  0x00528780 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:29.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528780
/*
 * Notes:
 * Subsystem & Role:
 * UI widget container assignment operator CUIWidgetContainer::operator= in UI_GUI_Menus.cpp. Copies the embedded CUISubElement member at offset +0x58 from the right-hand operand via CUISubElement::operator= (0x00528500) and returns a reference to *this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIWidgetContainer* destination object with embedded CUISubElement at +0x58.
 * - rhs ([esp+0x04]): const CUIWidgetContainer& source object.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and computes &rhs.m_subElement (eax + 0x58) and &this->m_subElement (esi + 0x58).
 * 2. Invokes CUISubElement::operator= on the embedded sub-objects.
 * 3. Restores ESI and returns this in EAX (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 uses add eax, 0x58 for the source pointer and lea ecx, [esi+0x58] for the destination this pointer, matching all 10 instructions identically.
 */

class CUISubElement {
public:
    CUISubElement& operator=(const CUISubElement& rhs);
};

class CUIWidgetContainer {
public:
    unsigned char m_pad00[0x58];
    CUISubElement m_subElement;

    CUIWidgetContainer& operator=(const CUIWidgetContainer& rhs);
};

CUIWidgetContainer& CUIWidgetContainer::operator=(const CUIWidgetContainer& rhs) {
    m_subElement = rhs.m_subElement;
    return *this;
}
