// Function: je_crt_00531340
// Address:  0x00531340 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:01:38.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531340
/*
 * Notes:
 * CGuiCompositeControl::operator= (VA 0x00531340, 123 B, Engine_Runtime_CRT.cpp / GUI control hierarchy) is the compiler-generated or explicitly chained copy-assignment operator for a composite GUI widget derived from CGuiControlBase.
 * 
 * Parameters & Layout:
 * - this (ECX): destination CGuiCompositeControl* containing:
 *   - +0x000..+0x097: CGuiControlBase base subobject (copied via CGuiControlBase::operator= at VA 0x00516bf0)
 *   - +0x098..+0x0a7: four 32-bit scalar fields (m_nField98, m_nField9c, m_nFielda0, m_nFielda4)
 *   - +0x0a8..+0x16b: m_subPanelA (0xc4-byte CGuiSubPanel, copied via VA 0x00528780)
 *   - +0x16c..+0x22f: m_subPanelB (0xc4-byte CGuiSubPanel, copied via VA 0x00528780)
 *   - +0x230+: m_textBlock (CGuiTextBlock, copied via VA 0x00529b50)
 * - rhs (const CGuiCompositeControl&, [esp+0x4]): source object to copy from.
 * - Returns: *this (CGuiCompositeControl&) in EAX.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes CGuiControlBase::operator=(rhs) to copy inherited control state (bounds, visibility, parent links).
 * 2. Copies the four 32-bit scalar fields at +0x98..+0xa4 directly in register order (EAX, ECX, EDX, EAX).
 * 3. Assigns both 0xc4-byte embedded CGuiSubPanel members at +0xa8 and +0x16c, then assigns the trailing CGuiTextBlock member at +0x230.
 * 4. Returns this in EAX.
 * 
 * Modding & Codegen Notes:
 * This exact copy layout documents the embedded sub-control offsets (+0xa8, +0x16c, +0x230) and 0xc4-byte subpanel stride used across Jade Empire's composite UI controls. MSVC 7.1 schedules the +0xa4 store interleaved with the lea/push setup for m_subPanelA::operator= and advances EDI by 0x230 for the final member assignment.
 */

class CGuiControlBase {
public:
    CGuiControlBase& operator=(const CGuiControlBase& rhs);
    unsigned char m_pad00[0x98];
};

class CGuiSubPanel {
public:
    CGuiSubPanel& operator=(const CGuiSubPanel& rhs);
    unsigned char m_pad00[0xc4];
};

class CGuiTextBlock {
public:
    CGuiTextBlock& operator=(const CGuiTextBlock& rhs);
};

class CGuiCompositeControl : public CGuiControlBase {
public:
    int m_nField98;                   // +0x98
    int m_nField9c;                   // +0x9c
    int m_nFielda0;                   // +0xa0
    int m_nFielda4;                   // +0xa4
    CGuiSubPanel m_subPanelA;         // +0xa8 (size 0xc4)
    CGuiSubPanel m_subPanelB;         // +0x16c (size 0xc4)
    CGuiTextBlock m_textBlock;        // +0x230

    CGuiCompositeControl& operator=(const CGuiCompositeControl& rhs);
};

CGuiCompositeControl& CGuiCompositeControl::operator=(const CGuiCompositeControl& rhs) {
    CGuiControlBase::operator=(rhs);
    m_nField98 = rhs.m_nField98;
    m_nField9c = rhs.m_nField9c;
    m_nFielda0 = rhs.m_nFielda0;
    m_nFielda4 = rhs.m_nFielda4;
    m_subPanelA = rhs.m_subPanelA;
    m_subPanelB = rhs.m_subPanelB;
    m_textBlock = rhs.m_textBlock;
    return *this;
}
