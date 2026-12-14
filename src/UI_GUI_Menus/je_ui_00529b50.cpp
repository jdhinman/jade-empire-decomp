// Function: je_ui_00529b50
// Address:  0x00529b50 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:32.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00529b50
/*
 * Notes:
 * Subsystem & Role:
 * UI text widget container assignment operator CUITextContainer::operator= in UI_GUI_Menus.cpp. Assigns the embedded CUITextSubElement member at offset +0x5C from rhs via CUITextSubElement::operator= (0x00529AD0) and returns a reference to *this.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUITextContainer* destination object with embedded CUITextSubElement at +0x5C.
 * - rhs ([esp+0x04]): const CUITextContainer& source object.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and offsets both rhs and this by +0x5C.
 * 2. Calls CUITextSubElement::operator=(rhs.m_textElement) to copy the embedded text state.
 * 3. Returns this in EAX and cleans 4 bytes via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 embedded-member assignment wrapper with zero stack delta.
 */

class CUITextSubElement {
public:
    CUITextSubElement& operator=(const CUITextSubElement& rhs);
};

class CUITextContainer {
public:
    unsigned char m_pad00[0x5c];
    CUITextSubElement m_textElement;

    CUITextContainer& operator=(const CUITextContainer& rhs);
};

CUITextContainer& CUITextContainer::operator=(const CUITextContainer& rhs) {
    m_textElement = rhs.m_textElement;
    return *this;
}
