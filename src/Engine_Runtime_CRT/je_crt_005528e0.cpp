// Function: je_crt_005528e0
// Address:  0x005528e0 (381 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:36:15.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005528e0
/*
 * Notes:
 * Updates the selection highlight frame around the active follower portrait on the Jade Empire Followers GUI panel (CGuiPanelFollowers::UpdateSelectedFollowerHighlight). Resolves the active follower's button extent (including Wild Flower's dual-form mapping) and expands it by the highlight border thickness.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CGuiPanelFollowers.
 *   - Offset 0x02c8: CGuiFollowerButton m_aFollowerButtons[13] (stride 0x2c4 = 708 bytes; CGuiExtent at +0x0).
 *   - Offset 0x26bc: CGuiFollowerButton m_btnNoFollower (used when no follower is active, ID 0xff).
 *   - Offset 0x31c8: CGuiHighlightControl m_highlightControl (virtual SetExtent at vtable +0x4).
 *   - Offset 0x32b8: CGuiHighlightBorder m_highlightBorder (GetBorderSize() returns border pixels).
 * - CPartyTable (via g_pGameEngine->m_pModule->GetPartyTable()): m_aFollowers at +0xa88 (stride 0x8c = 140 bytes, alternate-form byte at +0x0), m_nActiveFollower byte at +0x1144.
 * 
 * Algorithm & Codegen:
 * 1. Zero-initializes local 16-byte CGuiExtent rect (height/width/top/left).
 * 2. Reads m_nActiveFollower. If 0xff, copies m_btnNoFollower.m_extent.
 * 3. Otherwise, if m_nActiveFollower == 0xa (Wild Flower), queries inline CPartyTable::GetActiveFollowerForm() (stride 0x8c) and remaps 0 -> 7 or nonzero -> 8. Queries 2DA table 0x54 column "GUIIndex" (under single-state SEH for scoped CExoString12) into nGuiIndex and copies m_aFollowerButtons[nGuiIndex].m_extent (stride 0x2c4 via shift/sub/lea).
 * 4. Expands rect by nBorder = m_highlightBorder.GetBorderSize() (left/top -= nBorder, width/height += nBorder * 2) and calls m_highlightControl.SetExtent(&rect).
 */

#include "je_common.h"

struct CGuiExtent {
    int left;
    int top;
    int width;
    int height;

    CGuiExtent() {
        height = 0;
        width = 0;
        top = 0;
        left = 0;
    }
};

struct CExoString12 {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
    CExoString12(const char* szText);
    ~CExoString12();
};

struct CFollowerSlot {
    uint8_t m_bAlternateForm;
    unsigned char m_pad1[0x8b];
};

class CPartyTable {
public:
    unsigned char m_pad0[0xa88];
    CFollowerSlot m_aFollowers[12]; // 0xa88 (12 * 0x8c = 0x690 -> 0x1118)
    unsigned char m_pad1118[0x2c];
    uint8_t m_nActiveFollower;      // 0x1144

    uint8_t GetActiveFollowerForm() const {
        if (m_nActiveFollower == 0xff) {
            return 0;
        }
        return m_aFollowers[m_nActiveFollower].m_bAlternateForm;
    }
};

class CGameModule {
public:
    CPartyTable* GetPartyTable();
};

class CGameEngine {
public:
    unsigned char m_pad0[0xa0];
    CGameModule* m_pModule; // 0xa0
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString12& sCol, int* pnOut);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
};

extern CGameEngine* g_pGameEngine;
extern CRules* g_pRules;

struct CGuiFollowerButton {
    CGuiExtent m_extent;
    unsigned char m_pad10[0x2b4];
};

class CGuiHighlightControl {
public:
    virtual void VFunc0();
    virtual void SetExtent(CGuiExtent* pExtent); // 0x4
    unsigned char m_pad4[0xec];
};

class CGuiHighlightBorder {
public:
    int GetBorderSize();
};

class CGuiPanelFollowers {
public:
    unsigned char m_pad0[0x2c8];
    CGuiFollowerButton m_aFollowerButtons[13]; // 0x02c8 (13 * 0x2c4 = 0x23f4 -> 0x26bc)
    CGuiFollowerButton m_btnNoFollower;        // 0x26bc (0x26bc + 0x2c4 = 0x2980)
    unsigned char m_pad2980[0x848];
    CGuiHighlightControl m_highlightControl;   // 0x31c8 (size 0xf0 -> 0x32b8)
    CGuiHighlightBorder m_highlightBorder;     // 0x32b8

    void UpdateSelectedFollowerHighlight();
};

void CGuiPanelFollowers::UpdateSelectedFollowerHighlight() {
    CGuiExtent rect;
    uint8_t nActive = g_pGameEngine->m_pModule->GetPartyTable()->m_nActiveFollower;

    if (nActive == 0xff) {
        rect = m_btnNoFollower.m_extent;
    } else {
        if (nActive == 0xa) {
            if (g_pGameEngine->m_pModule->GetPartyTable()->GetActiveFollowerForm() == 0) {
                nActive = 7;
            } else {
                nActive = 8;
            }
        }

        int nGuiIndex = -1;
        C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(0x54);
        {
            CExoString12 sCol("GUIIndex");
            p2DA->GetINTEntry(nActive, sCol, &nGuiIndex);
        }
        rect = m_aFollowerButtons[nGuiIndex].m_extent;
    }

    int nBorder = m_highlightBorder.GetBorderSize();
    rect.left -= nBorder;
    rect.top -= nBorder;
    rect.width += nBorder * 2;
    rect.height += nBorder * 2;
    m_highlightControl.SetExtent(&rect);
}
