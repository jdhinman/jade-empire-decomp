// Function: je_crt_0055c2a0
// Address:  0x0055c2a0 (417 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:22:50.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c2a0
/*
 * Notes:
 * CSWGuiFloatingText::CSWGuiFloatingText(void* pManager) constructs the floating text notification GUI panel (layout resource "floatingtext", vtable 0x6fd908) via __thiscall (this in ECX, 1 stack arg pManager).
 * 
 * Class layout and key offsets:
 * - 0x0000 (0x00d4 bytes): CGuiPanel base class (m_nX at +0x04, m_nY at +0x08, m_nWidth at +0x0C, m_nHeight at +0x10).
 * - 0x00d4 (0x01f0 bytes): CGuiLabel m_lblFloatingText (bound to "LabelFloatingText").
 * - 0x02c4 (0x01f0 bytes): CGuiLabel m_lblClose (bound to "LabelClose"; m_pTextObject at +0x478, CExoString m_sText at +0x47C).
 * - 0x04b4 (0x01f0 bytes): CGuiLabel m_lblBackground (constructed but unbound here).
 * - 0x06a4..0x06b0: int m_nRight, m_nBottom, m_nOrigWidth, m_nActiveIndex.
 * 
 * Initialization sequence:
 * 1. Constructs CGuiPanel and the three CGuiLabel subobjects under SEH unwind states 0..3.
 * 2. Loads layout "floatingtext" via implicit CResRef conversion, and binds m_lblFloatingText and m_lblClose via implicit CExoString conversions (reusing the same 16-byte stack temporary slot at [esp+0x20]).
 * 3. Copies m_lblClose.m_sText into a local CExoString, configures g_pAppManager->m_pTokenParser (at +0xBC) with mode=0, gamepad flag from QueryGamepadMode(), flags=1, subFlags=0, expands input/button tokens via ParseString(), and updates m_lblClose.m_pTextObject via virtual SetText() (+0x1C).
 * 4. Calls FinalizeLayout(), hides m_lblFloatingText, caches m_nRight = m_nX + m_nWidth, m_nBottom = m_nY + m_nHeight, m_nOrigWidth = m_nWidth, and sets m_nActiveIndex = -1.
 */

struct CResRef {
    CResRef(const char* szName);
    char m_resRef[16];
};

class CExoString {
public:
    CExoString();
    CExoString(const char* szText);
    CExoString(const CExoString& other);
    ~CExoString();
    const char* CStr() const;

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class CGuiTextObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void SetText(const char* szText);
};

class CGuiControl {
public:
    unsigned char m_pad00[0x1b4];
    CGuiTextObject* m_pTextObject;
    CExoString m_sText;
    unsigned char m_pad1c4[0x2c];
};

class CGuiLabel : public CGuiControl {
public:
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiPanel {
public:
    CGuiPanel(void* pManager);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRef& resRef);
    void BindControl(CGuiControl* pControl, const CExoString& sName, int nFlag);
    void FinalizeLayout();
    void SetControlVisible(CGuiControl* pControl, int bVisible);

    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
    unsigned char m_pad14[0xc0];
};

class CTokenParser {
public:
    unsigned char m_pad00[0x0c];
    unsigned char m_bUseGamepadTokens;
    unsigned char m_pad0d[0x43];
    int m_nMode;
    int m_nParseFlags;
    int m_nSubFlags;

    unsigned char QueryGamepadMode();
    void ParseString(CExoString& sText);
};

class CAppManager {
public:
    unsigned char m_pad00[0xbc];
    CTokenParser* m_pTokenParser;
};

extern CAppManager* g_pAppManager;

class CSWGuiFloatingText : public CGuiPanel {
public:
    CSWGuiFloatingText(void* pManager);

    CGuiLabel m_lblFloatingText;
    CGuiLabel m_lblClose;
    CGuiLabel m_lblBackground;
    int m_nRight;
    int m_nBottom;
    int m_nOrigWidth;
    int m_nActiveIndex;
};

CSWGuiFloatingText::CSWGuiFloatingText(void* pManager)
    : CGuiPanel(pManager) {
    LoadLayout("floatingtext");
    BindControl(&m_lblFloatingText, "LabelFloatingText", 1);
    BindControl(&m_lblClose, "LabelClose", 1);

    CExoString sCloseText(m_lblClose.m_sText);
    CTokenParser* pParser = g_pAppManager->m_pTokenParser;
    pParser->m_nMode = 0;
    pParser->m_bUseGamepadTokens = pParser->QueryGamepadMode();
    pParser->m_nParseFlags = 1;
    pParser->m_nSubFlags = 0;
    pParser->ParseString(sCloseText);
    CGuiTextObject* pTextObj = m_lblClose.m_pTextObject;
    pTextObj->SetText(sCloseText.CStr());

    FinalizeLayout();
    SetControlVisible(&m_lblFloatingText, 0);

    m_nRight = m_nX + m_nWidth;
    m_nBottom = m_nY + m_nHeight;
    m_nOrigWidth = m_nWidth;
    m_nActiveIndex = -1;
}
