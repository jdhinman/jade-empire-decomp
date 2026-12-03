// Function: je_crt_00550130
// Address:  0x00550130 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:53:54.938Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550130
/*
 * Notes:
 * ### Overview
 * `sub_00550130` (`CSelectPanel::OnButtonEvent`) handles click events (`nEvent == 1`) for a three-button selection screen (such as character/difficulty/preset selection). When one of the three embedded `0x2C4`-byte buttons (`+0xD4`, `+0x398`, `+0x65C`) is clicked, it allocates a `0xB0`-byte configuration/character object, assigns its identifier string, hands it off to UI panel `5`, and closes panels `0x4A` and `2`.
 * 
 * ### Execution Flow
 * 1. Returns immediately if `pCtrl == NULL` or `nEvent != 1`.
 * 2. Allocates a `0xB0`-byte `CSubB0` (`sub_0040abb0`) under EH `trylevel 0`.
 * 3. Compares `pCtrl` against `&m_btn0D4`, `&m_btn398`, and `&m_btn65C`, passing the matching string literal as a by-value 12-byte `CString0C` (`sub_006534b0`) to `pObj->SetName` (`sub_00408ed0`).
 * 4. Via `m_p28->GetPanelMgr()` (vtable slot `+0x00`), opens panel `5` (`sub_005653b0(5, 0)`), stores `pObj` into `GetPanel(5)->m_p40CC` (`sub_0055d9f0`), and closes panels `0x4A` and `2` (`sub_005613a0`).
 * 
 * ### Modding Notes
 * - Ownership of the newly allocated `0xB0`-byte object transfers directly into panel `5` at offset `0x40CC`; if `pCtrl` does not match any of the three buttons, `pObj` is still allocated and assigned to panel `5` with default fields.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C(const char* szStr);
    ~CString0C();
};

struct CSubB0 {
    uint8_t m_data[0xb0];
    CSubB0();
    void SetName(CString0C sName);
};

struct CPanel5 {
    uint8_t m_pad00[0x40cc];
    CSubB0* m_p40CC;
};

struct CPanelManager {
    void OpenPanel(int32_t nId, int32_t nFlag);
    CPanel5* GetPanel(int32_t nId);
    void ClosePanel(int32_t nId);
};

class CPanelHost {
public:
    virtual CPanelManager* GetPanelMgr();
};

struct CButton2C4 {
    uint8_t m_data[0x2c4];
};

class CSelectPanel {
public:
    uint8_t m_pad00[0x28];
    CPanelHost* m_p28;
    uint8_t m_pad2C[0xa8];
    CButton2C4 m_btn0D4;
    CButton2C4 m_btn398;
    CButton2C4 m_btn65C;

    void OnButtonEvent(CButton2C4* pCtrl, int32_t nEvent);
};

void CSelectPanel::OnButtonEvent(CButton2C4* pCtrl, int32_t nEvent) {
    if (!pCtrl || nEvent != 1) {
        return;
    }
    CSubB0* pObj = new CSubB0();
    if (pCtrl == &m_btn0D4) {
        pObj->SetName("btn1");
    } else if (pCtrl == &m_btn398) {
        pObj->SetName("btn2");
    } else if (pCtrl == &m_btn65C) {
        pObj->SetName("btn3");
    }
    m_p28->GetPanelMgr()->OpenPanel(5, 0);
    CPanelManager* pMgr = m_p28->GetPanelMgr();
    pMgr->GetPanel(5)->m_p40CC = pObj;
    m_p28->GetPanelMgr()->ClosePanel(0x4a);
    m_p28->GetPanelMgr()->ClosePanel(2);
}
