// Function: je_crt_0058ad50
// Address:  0x0058ad50 (349 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:00:58.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ad50
/*
 * Notes:
 * CGuiTextTwoImage::CGuiTextTwoImage (349 B, __thiscall, 1 stack arg, ret 0x4) constructs the "lti_texttwoimage" GUI panel in Jade Empire, initializing its CGuiPanel base class and four embedded CGuiLabel controls, loading the GUI layout resource, binding named controls, and hiding the two image labels initially.
 * 
 * Parameters & Layout:
 * - `this` (CGuiTextTwoImage*, ECX -> ESI):
 *   - `+0x00`: `CGuiPanel` base class (`0xd4` B, vtable overwritten at `[esi]`).
 *   - `+0xd4`: `CGuiLabel m_cImage1` (EDI, `0x1f0` B; `+0x38` `uint32_t m_nFlags`).
 *   - `+0x2c4`: `CGuiLabel m_cImage2` (EBP, `0x1f0` B).
 *   - `+0x4b4`: `CGuiLabel m_cText` (EBX, `0x1f0` B).
 *   - `+0x6a4`: `CGuiLabel m_cBackground` (`0x1f0` B).
 *   - `+0x894`: `int m_nState` (initialized to 0).
 * - `pGuiManager` (CGuiManager*, [esp+0x24]): forwarded to `CGuiPanel::CGuiPanel`.
 * 
 * Behavior:
 * Constructs `CGuiPanel(pGuiManager)` and the four `CGuiLabel` members, sets `m_nState = 0`, calls `LoadFromResRef("lti_texttwoimage")`, binds `"lImage1"`, `"lImage2"`, and `"lText"` (with required flag `1`), calls `FinishBinding()`, clears visibility bit 1 (`&= ~2u`, `0xfffffffd`) on `m_cImage1` and `m_cImage2`, and returns `this`.
 * 
 * Codegen: MSVC 7.1 emits an 8-state SEH unwind table (states 0..4 for base/members, 5..7 for temporary `CExoString` args) and shares a single 16-byte stack slot in the `0x14`-byte local frame across the implicit `CResRef` and `CExoString` temporaries without a `/GS` cookie.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nMemoryPool;

    CExoString(const char* sText);
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const char* sResRef);
};

class CGuiManager;

class CGuiLabel {
public:
    unsigned char m_pad00[0x38];
    uint32_t m_nFlags;
    unsigned char m_pad3C[0x1b4];

    CGuiLabel();
    ~CGuiLabel();

    void SetVisible(int bVisible) {
        if (bVisible) {
            m_nFlags |= 2u;
        } else {
            m_nFlags &= ~2u;
        }
    }
};

class CGuiPanel {
public:
    unsigned char m_pad04[0xd0];

    CGuiPanel(CGuiManager* pGuiManager);
    virtual ~CGuiPanel();

    void LoadFromResRef(const CResRef& cResRef);
    void BindControl(CGuiLabel* pControl, const CExoString& sName, int bRequired);
    void FinishBinding();
};

class CGuiTextTwoImage : public CGuiPanel {
public:
    CGuiLabel m_cImage1;
    CGuiLabel m_cImage2;
    CGuiLabel m_cText;
    CGuiLabel m_cBackground;
    int m_nState;

    CGuiTextTwoImage(CGuiManager* pGuiManager);
    virtual ~CGuiTextTwoImage();
};

CGuiTextTwoImage::CGuiTextTwoImage(CGuiManager* pGuiManager)
    : CGuiPanel(pGuiManager) {
    m_nState = 0;
    LoadFromResRef("lti_texttwoimage");
    BindControl(&m_cImage1, "lImage1", 1);
    BindControl(&m_cImage2, "lImage2", 1);
    BindControl(&m_cText, "lText", 1);
    FinishBinding();
    m_cImage1.SetVisible(0);
    m_cImage2.SetVisible(0);
}
