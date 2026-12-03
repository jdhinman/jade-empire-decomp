// Function: je_crt_0051a920
// Address:  0x0051a920 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:26:44.322Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a920
/*
 * Notes:
 * ### Overview
 * `sub_0051a920` (`CDerived::CDerived`) constructs a HUD/UI widget controller derived from `CBase` (called from `sub_0051ae50`), creates and registers a `0x530`-byte companion panel (`sub_0056ed80`) with the global UI panel manager (`g_pApp->m_pB4`), loads initialization data via `sub_0051a350`, and syncs an initial integer value truncated from a float at `m_p24->GetObj18()->m_f470`.
 * 
 * ### Initialization Details
 * - Inline-constructs `CBase(pInit->m_p18)`: sets `m_n08 = 0`, `m_n10 = -1`, `m_n14 = -1`, constructs `CString0C m_s18` (`sub_00653480`), and stores `m_p24 = pInit->m_p18`.
 * - Initializes `m_n30` from a global, allocates `m_p28 = new CPanel530(g_pApp->m_pB4)` (`0x530` bytes, EH `trylevel 1`), and registers it via `AddPanel(m_p28, 0, 1)` (`sub_0051d6e0`).
 * - Calls `LoadInit(pInit)` (`sub_0051a350`), then queries virtual `m_p24->GetObj18()` (vtable `+0x18`); if non-null, truncates `m_f470` to `int32_t` and passes it to `m_p28->SetVal(nVal, 0)` (`sub_0056ed00`).
 * 
 * ### Modding Notes
 * - The float at `+0x470` (such as a meter, timer, or stat value) is truncated toward zero via `fistp` before initializing the `0x530`-byte panel.
 */

#include "je_common.h"

extern int32_t g_nVal;

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
};

struct CObj470 {
    uint8_t m_pad00[0x470];
    float m_f470;
};

class COwner {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CObj470* GetObj18();
};

struct CInitData {
    uint8_t m_pad00[0x18];
    COwner* m_p18;
};

struct CPanel530;

struct CPanelMgr {
    void AddPanel(CPanel530* pPanel, int32_t a2, int32_t a3);
};

struct CPanel530 {
    uint8_t m_data[0x530];
    CPanel530(CPanelMgr* pMgr);
    void SetVal(int32_t nVal, int32_t nFlag);
};

struct CAppManager {
    uint8_t m_pad00[0xb4];
    CPanelMgr* m_pB4;
    CPanelMgr* GetPanelMgr() { return m_pB4; }
};

extern CAppManager* g_pApp;

class CBase {
public:
    int32_t m_n04;
    int32_t m_n08;
    int32_t m_n0C;
    int32_t m_n10;
    int32_t m_n14;
    CString0C m_s18;
    COwner* m_p24;

    CBase(COwner* pOwner) : m_n08(0), m_n10(-1), m_n14(-1), m_p24(pOwner) {}
    virtual ~CBase();
};

class CDerived : public CBase {
public:
    CPanel530* m_p28;
    int32_t m_n2C;
    int32_t m_n30;

    CDerived(CInitData* pInit);
    virtual ~CDerived();
    int32_t LoadInit(CInitData* pInit);
};

CDerived::CDerived(CInitData* pInit) : CBase(pInit->m_p18) {
    m_n30 = g_nVal;
    m_p28 = new CPanel530(g_pApp->GetPanelMgr());
    CPanelMgr* pMgr = g_pApp->m_pB4;
    pMgr->AddPanel(m_p28, 0, 1);
    LoadInit(pInit);
    if (m_p24->GetObj18()) {
        int32_t nVal = (int32_t)m_p24->GetObj18()->m_f470;
        m_p28->SetVal(nVal, 0);
    }
}
