// Function: je_crt_0052ff80
// Address:  0x0052ff80 (546 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:09:39.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052ff80
/*
 * Notes:
 * CGuiGridScreen::SetupNavigation (0x0052ff80, 546 B) wires directional focus navigation links across a 12-column Aurora GUI button grid and its seven surrounding chrome and tab buttons.
 * 
 * Parameters & layout:
 * - this (ECX): CGuiGridScreen containing 72 contiguous CGuiControl entries (0x2c4 bytes each) at m_aGridButtons (+0x0968..+0xd087), followed by m_btnBottom (+0xd088), m_btnTabMid (+0xd34c), m_btnTabLeft (+0xd610), m_btnFooter (+0xd8d4), m_btnTabRight (+0xdb98), m_btnHeader (+0xde5c), and m_btnTopBar (+0xe120).
 * - m_nRowCount (+0xe414): active row count; m_nButtonCount (+0xe418): active button count.
 * - Callee CGuiControl::SetAdjacentControl(int nDir, CGuiControl* pTarget) (0x0051e840) writes m_apAdjacentControls[nDir] (+0x98) for directions 0=Up, 1=Left, 2=Down, 3=Right.
 * 
 * Algorithm & edge cases:
 * - Configures 16 static links among header, tab, bottom, and footer controls, linking m_btnBottom Up to m_aGridButtons[m_nButtonCount - 1] and the tabs Down to m_aGridButtons[0].
 * - Loops i = 0..m_nButtonCount - 1 (skipped if <= 0) with nRow = i / 12 and nCol = i % 12: top row Up goes to m_btnTabLeft, bottom row (nRow == m_nRowCount - 1) Down goes to m_btnBottom, interior rows wrap modulo m_nRowCount, and Left/Right wrap within each 12-button row.
 * 
 * Codegen:
 * - Keeping if/else for vertical links and ternary expressions for horizontal links matches MSVC 7.1's exact branch structure (avoiding jump-threading nCol == 0 past nCol == 11) and preserves the EDI button-pointer induction variable with 0x2c4 stride.
 */

#include "je_common.h"

class CGuiControl {
public:
    unsigned char m_pad00[0x98];
    CGuiControl* m_apAdjacentControls[4];
    unsigned char m_padA8[0x21C];

    void SetAdjacentControl(int nDirection, CGuiControl* pControl);
};

class CGuiGridScreen {
public:
    unsigned char m_pad0000[0x968];
    CGuiControl m_aGridButtons[72];
    CGuiControl m_btnBottom;
    CGuiControl m_btnTabMid;
    CGuiControl m_btnTabLeft;
    CGuiControl m_btnFooter;
    CGuiControl m_btnTabRight;
    CGuiControl m_btnHeader;
    CGuiControl m_btnTopBar;
    unsigned char m_padE3E4[0x30];
    int m_nRowCount;
    int m_nButtonCount;

    void SetupNavigation();
};

void CGuiGridScreen::SetupNavigation() {
    m_btnTopBar.SetAdjacentControl(0, &m_btnFooter);
    m_btnTopBar.SetAdjacentControl(2, &m_btnHeader);
    m_btnFooter.SetAdjacentControl(2, &m_btnTopBar);
    m_btnBottom.SetAdjacentControl(0, &m_aGridButtons[m_nButtonCount - 1]);
    m_btnBottom.SetAdjacentControl(2, &m_btnFooter);
    m_btnHeader.SetAdjacentControl(2, &m_btnTabLeft);
    m_btnTabLeft.SetAdjacentControl(0, &m_btnHeader);
    m_btnTabLeft.SetAdjacentControl(2, &m_aGridButtons[0]);
    m_btnTabLeft.SetAdjacentControl(3, &m_btnTabMid);
    m_btnTabMid.SetAdjacentControl(0, &m_btnHeader);
    m_btnTabMid.SetAdjacentControl(2, &m_aGridButtons[0]);
    m_btnTabMid.SetAdjacentControl(3, &m_btnTabRight);
    m_btnTabMid.SetAdjacentControl(1, &m_btnTabLeft);
    m_btnTabRight.SetAdjacentControl(0, &m_btnHeader);
    m_btnTabRight.SetAdjacentControl(2, &m_aGridButtons[0]);
    m_btnTabRight.SetAdjacentControl(1, &m_btnTabMid);

    for (int i = 0; i < m_nButtonCount; ++i) {
        int nRow = i / 12;
        int nCol = i % 12;

        if (nRow == 0) {
            m_aGridButtons[i].SetAdjacentControl(0, &m_btnTabLeft);
        } else {
            m_aGridButtons[i].SetAdjacentControl(0, &m_aGridButtons[12 * ((nRow + m_nRowCount - 1) % m_nRowCount) + nCol]);
        }

        if (nRow == m_nRowCount - 1) {
            m_aGridButtons[i].SetAdjacentControl(2, &m_btnBottom);
        } else {
            m_aGridButtons[i].SetAdjacentControl(2, &m_aGridButtons[12 * ((nRow + 1) % m_nRowCount) + nCol]);
        }

        m_aGridButtons[i].SetAdjacentControl(1, (nCol == 0) ? &m_aGridButtons[12 * nRow + 11] : &m_aGridButtons[i - 1]);
        m_aGridButtons[i].SetAdjacentControl(3, (nCol == 11) ? &m_aGridButtons[12 * nRow] : &m_aGridButtons[i + 1]);
    }
}
