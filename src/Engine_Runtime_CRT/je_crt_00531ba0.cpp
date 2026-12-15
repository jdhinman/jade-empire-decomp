// Function: je_crt_00531ba0
// Address:  0x00531ba0 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:49:05.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531ba0
/*
 * Notes:
 * Composite GUI panel destructor (`CGuiGridPanel::~CGuiGridPanel`, `__thiscall`, `ret`) that unwinds all embedded UI sub-controls, a 72-element slot array, two label strings, and its base panel class in reverse declaration order under MSVC 7.1 `/EHsc`.
 * 
 * Class Layout (`0xe3fc` bytes total):
 * - `CGuiPanelBase` base subobject (`+0x0000`, `0xd4` bytes): destroyed last (EH state `-1`).
 * - Three `CGuiControlBox` members (`0x1f0` bytes each): `m_headerBox` (`+0x00d4`), `m_detailBox` (`+0x02c4`), `m_footerBox` (`+0x04b4`).
 * - `m_selectedSlot` (`+0x06a4`, `0x2c4`-byte `CGuiIconSlot`).
 * - `m_aGridSlots[72]` (`+0x0968`, `0x48` x `0x2c4` = `0xc720` bytes): destroyed via CRT ``eh vector destructor iterator'' (`__ehvec_dtor`) passing `&m_aGridSlots[0]`, element size `0x2c4`, count `0x48`, and `~CGuiIconSlot`.
 * - Seven individual `CGuiIconSlot` members (`+0xd088`, `+0xd34c`, `+0xd610`, `+0xd8d4`, `+0xdb98`, `+0xde5c`, `+0xe120`).
 * - Two 12-byte `CExoStringEx` members: `m_sTitle` (`+0xe3e4`) and `m_sSubtitle` (`+0xe3f0`).
 * 
 * Codegen Details:
 * - Empty destructor body with 14 EH unwind states (`0x0d` down to `0x00`, then `-1`), using byte stores for non-negative state transitions (`0x0c..0x00`) and dword stores for entry (`0x0d`) and final base destruction (`-1`).
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;

    ~CExoStringEx();
};

struct CGuiPanelBase {
    uint8_t m_pad00[0xd4];

    ~CGuiPanelBase();
};

struct CGuiControlBox {
    uint8_t m_pad00[0x1f0];

    ~CGuiControlBox();
};

struct CGuiIconSlot {
    uint8_t m_pad00[0x2c4];

    ~CGuiIconSlot();
};

struct CGuiGridPanel : public CGuiPanelBase {
    CGuiControlBox m_headerBox;
    CGuiControlBox m_detailBox;
    CGuiControlBox m_footerBox;
    CGuiIconSlot m_selectedSlot;
    CGuiIconSlot m_aGridSlots[72];
    CGuiIconSlot m_auxSlot0;
    CGuiIconSlot m_auxSlot1;
    CGuiIconSlot m_auxSlot2;
    CGuiIconSlot m_auxSlot3;
    CGuiIconSlot m_auxSlot4;
    CGuiIconSlot m_auxSlot5;
    CGuiIconSlot m_auxSlot6;
    CExoStringEx m_sTitle;
    CExoStringEx m_sSubtitle;

    ~CGuiGridPanel();
};

CGuiGridPanel::~CGuiGridPanel() {
}
