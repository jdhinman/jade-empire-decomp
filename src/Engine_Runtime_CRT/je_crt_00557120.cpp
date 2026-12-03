// Function: je_crt_00557120
// Address:  0x00557120 (284 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:41:18.645Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557120
/*
 * Notes:
 * ### Overview
 * `sub_00557120` is the virtual destructor of a derived UI panel class (`CSubPanel`, inheriting from `CBasePanel` at offset `0x00`, size `0xD4`). When the panel is torn down, it restores a saved integer state from member offset `0x1AFC` back into the global application manager's subsystem object (`g_pApp->GetSubSystem()->m_n190`), and then destroys 12 embedded UI widget and array members in reverse declaration order under C++ exception handling (`trylevel` `0xB` down to `0x0`), followed by `CBasePanel::~CBasePanel()` at `trylevel -1`.
 * 
 * ### Class Layout & Member Breakdown
 * - `0x0000..0x00D3`: `CBasePanel` base class (destroyed via `sub_0051e490`).
 * - `0x00D4, 0x0398, 0x065C, 0x0920`: Four `0x2C4`-byte UI widgets (destroyed via `sub_00517f60`).
 * - `0x0BE4`: One `0x54C`-byte UI widget (destroyed via `sub_00523870`).
 * - `0x1130, 0x1320, 0x1510, 0x1700, 0x18F0`: Five `0x1F0`-byte UI widgets (destroyed via `sub_00513df0`).
 * - `0x1AE0, 0x1AF0`: Two `0x0C`-byte dynamic array lists (destroyed via `sub_005a1a50`), separated by a 4-byte field at `0x1AEC`.
 * - `0x1AFC`: Saved subsystem state integer written back to `g_pApp->m_pB8->m_n190` on panel destruction.
 * 
 * ### Modding Notes
 * - Modders inspecting UI state restoration when closing this screen should note that `g_pApp->m_pB8->m_n190` is unconditionally overwritten with `this->m_n1AFC` during panel destruction; modifying that global state while the panel is open will be reverted on close unless `m_n1AFC` is also updated.
 */

#include "je_common.h"

struct CSubSystem {
    uint8_t m_pad00[0x190];
    int32_t m_n190;
};

struct CAppManager {
    uint8_t m_pad00[0xb8];
    CSubSystem* m_pB8;
    CSubSystem* GetSubSystem() { return m_pB8; }
};

extern CAppManager* g_pApp;

class CBasePanel {
public:
    uint8_t m_pad04[0xd0];
    virtual ~CBasePanel();
};

struct CWidget2C4 {
    uint8_t m_data[0x2c4];
    ~CWidget2C4();
};

struct CWidget54C {
    uint8_t m_data[0x54c];
    ~CWidget54C();
};

struct CWidget1F0 {
    uint8_t m_data[0x1f0];
    ~CWidget1F0();
};

struct CArray0C {
    uint8_t m_data[0x0c];
    ~CArray0C();
};

class CSubPanel : public CBasePanel {
public:
    CWidget2C4 m_w0D4;
    CWidget2C4 m_w398;
    CWidget2C4 m_w65C;
    CWidget2C4 m_w920;
    CWidget54C m_wBE4;
    CWidget1F0 m_w1130;
    CWidget1F0 m_w1320;
    CWidget1F0 m_w1510;
    CWidget1F0 m_w1700;
    CWidget1F0 m_w18F0;
    CArray0C m_a1AE0;
    int32_t m_n1AEC;
    CArray0C m_a1AF0;
    int32_t m_n1AFC;

    virtual ~CSubPanel();
};

CSubPanel::~CSubPanel() {
    g_pApp->GetSubSystem()->m_n190 = m_n1AFC;
}
