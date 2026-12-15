// Function: je_ui_00586f20
// Address:  0x00586f20 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:15:54.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586f20
/*
 * Notes:
 * CGuiActionMenuPanel::~CGuiActionMenuPanel (0x00586F20, __thiscall, 0 stack args) is the non-virtual destructor for a composite UI menu panel in UI_GUI_Menus.cpp, tearing down nine embedded GUI child controls in reverse declaration order before destroying its 0xD4-byte base class.
 * 
 * Parameters & Member Layout:
 * - this (ECX): CGuiActionMenuPanel instance (total size 0x15A0 bytes).
 * - +0x0000..+0x00D3: CGuiMenuControlBase base subobject (destroyed last via 0x0051E490).
 * - +0x00D4..+0x02C3: CGuiButtonControl m_btnHeader (0x1F0 bytes, dtor 0x00513DF0).
 * - +0x02C4..+0x080F: CGuiListBoxControl m_listEntries (0x54C bytes, dtor 0x00523870).
 * - +0x0810, +0x0A00, +0x0BF0, +0x0DE0, +0x0FD0, +0x11C0, +0x13B0: seven distinct 0x1F0-byte CGuiButtonControl members (m_btnAction0..m_btnAction6, each destroyed individually via 0x00513DF0).
 * 
 * Algorithm & Compiler Codegen:
 * MSVC 7.1 (/O2 /EHsc) installs an fs:0 SEH frame with unwind state 8 (stepping down 8 -> 7 -> ... -> 0 -> -1 across each member destructor) and spills this to [esp+0x4]. Because the seven button controls are individual named members rather than a C array, MSVC emits seven direct calls instead of __ehvec_dtor, and omits a vtable store because the class introduces no virtual destructor.
 */

class CGuiMenuControlBase {
public:
    uint8_t m_baseData[0xd4];
    ~CGuiMenuControlBase();
};

class CGuiButtonControl {
public:
    uint8_t m_data[0x1f0];
    ~CGuiButtonControl();
};

class CGuiListBoxControl {
public:
    uint8_t m_data[0x54c];
    ~CGuiListBoxControl();
};

class CGuiActionMenuPanel : public CGuiMenuControlBase {
public:
    CGuiButtonControl m_btnHeader;
    CGuiListBoxControl m_listEntries;
    CGuiButtonControl m_btnAction0;
    CGuiButtonControl m_btnAction1;
    CGuiButtonControl m_btnAction2;
    CGuiButtonControl m_btnAction3;
    CGuiButtonControl m_btnAction4;
    CGuiButtonControl m_btnAction5;
    CGuiButtonControl m_btnAction6;

    ~CGuiActionMenuPanel();
};

CGuiActionMenuPanel::~CGuiActionMenuPanel() {
}
