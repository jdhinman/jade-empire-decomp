// Function: je_ui_00534090
// Address:  0x00534090 (534 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:48:58.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534090
/*
 * Notes:
 * CGuiStorePanel::CGuiStorePanel (VA 0x00534090, UI_GUI_Menus.cpp) constructs a large GUI panel derived from CGuiPanelBase (0xd4 bytes) containing two CGuiListBox controls (0x54c bytes each at +0x00d4 and +0x0a00), twenty CGuiLabel controls (0x1f0 bytes each at +0x0620, +0x0810, and +0x0f4c through +0x303c), and a CExoString at +0x3244.
 * 
 * Member initialization: constructs CGuiPanelBase(pParent), installs the derived vtable, and default-constructs all 22 GUI widgets plus m_sField3244 under SEH unwinding (states 0 through 0x17).
 * 
 * Runtime state setup: queries the player object via g_pGameApp->m_pRules->GetPlayer() and caches the address of the player subobject at +0x998 into m_pField323C (+0x323c). Zeroes m_nField3230 (+0x3230) and m_nField3240 (+0x3240).
 * 
 * Randomized rate/timer calculation: draws rand() % 100, converts to float via fild, multiplies by scale, adds bias, and divides the numerator by the result (fdivr), storing the randomized float into m_fField3234 (+0x3234). Documents the full 0x3250-byte panel layout and member offsets.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" int32_t __cdecl rand();

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

class CGuiLabel {
public:
    uint8_t m_data[0x1f0];
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiListBox {
public:
    uint8_t m_data[0x54c];
    CGuiListBox();
    ~CGuiListBox();
};

class CPlayerObj {
public:
    uint8_t m_pad000[0x998];
    uint32_t m_sub998;
};

class CRulesManager {
public:
    CPlayerObj* GetPlayer();
};

class CGameApp {
public:
    uint8_t m_pad00[0xa0];
    CRulesManager* m_pRules;
};

extern CGameApp* g_pGameApp;
extern float g_fScale;
extern float g_fBias;
extern float g_fNumer;

class CGuiPanelBase {
public:
    uint8_t m_baseData[0xd0];

    CGuiPanelBase(void* pParent);
    virtual ~CGuiPanelBase();
};

class CGuiStorePanel : public CGuiPanelBase {
public:
    CGuiListBox m_lst0;       // 0x00d4
    CGuiLabel m_lbl0;         // 0x0620
    CGuiLabel m_lbl1;         // 0x0810
    CGuiListBox m_lst1;       // 0x0a00
    CGuiLabel m_lbl2;         // 0x0f4c
    CGuiLabel m_lbl3;         // 0x113c
    CGuiLabel m_lbl4;         // 0x132c
    CGuiLabel m_lbl5;         // 0x151c
    CGuiLabel m_lbl6;         // 0x170c
    CGuiLabel m_lbl7;         // 0x18fc
    CGuiLabel m_lbl8;         // 0x1aec
    CGuiLabel m_lbl9;         // 0x1cdc
    CGuiLabel m_lbl10;        // 0x1ecc
    CGuiLabel m_lbl11;        // 0x20bc
    CGuiLabel m_lbl12;        // 0x22ac
    CGuiLabel m_lbl13;        // 0x249c
    CGuiLabel m_lbl14;        // 0x268c
    CGuiLabel m_lbl15;        // 0x287c
    CGuiLabel m_lbl16;        // 0x2a6c
    CGuiLabel m_lbl17;        // 0x2c5c
    CGuiLabel m_lbl18;        // 0x2e4c
    CGuiLabel m_lbl19;        // 0x303c
    uint32_t m_pad322C;       // 0x322c
    int32_t m_nField3230;     // 0x3230
    float m_fField3234;       // 0x3234
    uint32_t m_pad3238;       // 0x3238
    void* m_pField323C;       // 0x323c
    int32_t m_nField3240;     // 0x3240
    CExoString m_sField3244;  // 0x3244

    CGuiStorePanel(void* pParent);
    virtual ~CGuiStorePanel();
};

CGuiStorePanel::CGuiStorePanel(void* pParent)
    : CGuiPanelBase(pParent)
    , m_lst0()
    , m_lbl0()
    , m_lbl1()
    , m_lst1()
    , m_lbl2()
    , m_lbl3()
    , m_lbl4()
    , m_lbl5()
    , m_lbl6()
    , m_lbl7()
    , m_lbl8()
    , m_lbl9()
    , m_lbl10()
    , m_lbl11()
    , m_lbl12()
    , m_lbl13()
    , m_lbl14()
    , m_lbl15()
    , m_lbl16()
    , m_lbl17()
    , m_lbl18()
    , m_lbl19()
    , m_sField3244()
{
    m_pField323C = &g_pGameApp->m_pRules->GetPlayer()->m_sub998;
    m_nField3230 = 0;
    m_nField3240 = 0;
    m_fField3234 = g_fNumer / ((float)(rand() % 100) * g_fScale + g_fBias);
}
