// Function: je_crt_00516ec0
// Address:  0x00516ec0 (696 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:14:21.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00516ec0
/*
 * Notes:
 * Subsystem & Role:
 * `CPanelAreaMinimap::CPanelAreaMinimap` (`Engine_Runtime_CRT.cpp`) constructs the in-game area minimap HUD panel, initializing its GUI controls, map-note storage, minimap bounds, zoom/scale defaults, and area minimap renderer.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CPanelAreaMinimap*`): derives from `CGUIPanel` (size `0xd4`) and embeds five `CGUILabel` controls (size `0x1f0` each): `m_cLabelMapImage` (`+0xd4`), `m_cLabelCompass` (`+0x2c4`), `m_cLabelPlayer` (`+0x4b4`), `m_cLabelNorth` (`+0x6a4`), and `m_cLabelMapNote` (`+0x894`); followed by `CExoArrayList<CMapNote*> m_aNotes` (`+0xa84`), `m_nFieldA90` (`+0xa90`), `CMinimapRenderer* m_pRenderer` (`+0xa94`), 16-byte `CMinimapBounds m_cBounds` (`+0xa98..+0xaa4`), `m_fZoom` (`+0xaa8`), `m_nFieldAAC` (`+0xaac`), `m_nFieldAB0` (`+0xab0`), `m_fScale` (`+0xab4`, `2.5f`), `m_bFieldABC` (`+0xabc`, `1`), and `m_bFieldAC0` (`+0xac0`, `1`).
 * - `nArg` (`int`): forwarded to `CGUIPanel::CGUIPanel(int)`.
 * 
 * Algorithm & Side Effects:
 * Constructs the base `CGUIPanel`, five `CGUILabel` controls, `m_aNotes`, and `m_cBounds`, then initializes scalar fields. Loads the `"areaminimap"` GUI layout, binds all five controls (`"LabelMapImage"`, `"LabelCompass"`, `"LabelPlayer"`, `"lNorth"`, `"lMapNote"`), hides `m_cLabelMapNote` via `SetVisible(0)` (clearing bit 1 at `+0x38`), calls `InitControls()`, sets rotation flags (`+0x158`) on map image (`1`), compass (`1`), and player (`0`), and sets `m_nFieldA90 = 0`, `m_fZoom = 1.0f`. Queries `g_pAppManager->m_pGameWorld->GetCurrentArea()`; if non-null, creates a `CMinimapRenderer` via `CreateMinimapRenderer()` and configures its bounds (`+0x194`, `+0x198`) and texture (`+0x190`). Finally registers `m_cLabelMapImage` and applies `g_pAppManager->m_pGameOptions->m_nMinimapSetting` (`+0xd0`).
 * 
 * Codegen Notes:
 * Passing string literals implicitly to `const CResRef&` / `const CExoString&` avoids `push eax` reuse and emits `lea r,[esp+0x14/0x18]; push r` across all six calls. Embedding `CMinimapBounds` with chained zeroing places the reverse-order stores (`+0xaa4..+0xa98`) before the member initializer list, and inline `CGUILabel::SetVisible(0)` keeps `&m_cLabelMapNote` in `edi`.
 */

// CPanelAreaMinimap::CPanelAreaMinimap - BioWare Aurora Engine Area Minimap HUD Panel Constructor

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    ~CExoString();
};

class CResRef {
public:
    char m_aResRef[16];

    CResRef(const char* szResRef);
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }
};

struct CMinimapBounds {
    float m_fMinX;
    float m_fMinY;
    float m_fMaxX;
    float m_fMaxY;

    CMinimapBounds() {
        m_fMinX = m_fMinY = m_fMaxX = m_fMaxY = 0.0f;
    }
};

class CGUILabel {
public:
    unsigned char m_nPad00[0x38];
    unsigned long m_nFlags;       // +0x38
    unsigned char m_nPad3c[0x11c];
    unsigned char m_bRotate;      // +0x158
    unsigned char m_nPad159[0x97]; // total size 0x1f0

    CGUILabel();
    ~CGUILabel();

    void SetVisible(int bVisible) {
        if (bVisible) {
            m_nFlags |= 2;
        } else {
            m_nFlags &= ~2;
        }
    }
};

class CMinimapRenderer {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void SetBounds(int nWidth, int nHeight); // +0x34
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void SetTexture(int nTex);               // +0x40
};

extern CMinimapRenderer* __cdecl CreateMinimapRenderer();

class CGameArea {
public:
    unsigned char m_nPad00[0x190];
    int m_nMapTex;    // +0x190
    int m_nMapWidth;  // +0x194
    int m_nMapHeight; // +0x198
};

class CGameWorld {
public:
    CGameArea* GetCurrentArea();
};

class CGameOptions {
public:
    unsigned char m_nPad00[0xd0];
    int m_nMinimapSetting; // +0xd0
};

class CAppManager {
public:
    unsigned char m_nPad00[0xa0];
    CGameWorld* m_pGameWorld;     // +0xa0
    unsigned char m_nPadA4[0x14];
    CGameOptions* m_pGameOptions; // +0xb8
};

extern CAppManager* g_pAppManager;

class CGUIPanel {
public:
    unsigned char m_nPad04[0xd0]; // total size 0xd4 with vptr

    CGUIPanel(int nArg);
    virtual ~CGUIPanel();

    void LoadLayout(const CResRef& rResRef);
    void AddControl(CGUILabel* pControl, const CExoString& sName, int bArg);
    void InitControls();
    void RegisterMapControl(CGUILabel* pControl);
};

struct CMapNote;

class CPanelAreaMinimap : public CGUIPanel {
public:
    CGUILabel m_cLabelMapImage;         // +0xd4
    CGUILabel m_cLabelCompass;          // +0x2c4
    CGUILabel m_cLabelPlayer;           // +0x4b4
    CGUILabel m_cLabelNorth;            // +0x6a4
    CGUILabel m_cLabelMapNote;          // +0x894
    CExoArrayList<CMapNote*> m_aNotes;  // +0xa84
    int m_nFieldA90;                    // +0xa90
    CMinimapRenderer* m_pRenderer;      // +0xa94
    CMinimapBounds m_cBounds;           // +0xa98
    float m_fZoom;                      // +0xaa8
    int m_nFieldAAC;                    // +0xaac
    int m_nFieldAB0;                    // +0xab0
    float m_fScale;                     // +0xab4
    int m_nFieldAB8;                    // +0xab8
    int m_bFieldABC;                    // +0xabc
    int m_bFieldAC0;                    // +0xac0

    CPanelAreaMinimap(int nArg);
    void SetMinimapSetting(int nSetting);
};

CPanelAreaMinimap::CPanelAreaMinimap(int nArg)
    : CGUIPanel(nArg)
    , m_nFieldAAC(0)
    , m_nFieldAB0(0)
    , m_fScale(2.5f)
    , m_bFieldABC(1)
    , m_bFieldAC0(1)
{
    LoadLayout("areaminimap");
    AddControl(&m_cLabelMapImage, "LabelMapImage", 1);
    AddControl(&m_cLabelCompass, "LabelCompass", 1);
    AddControl(&m_cLabelPlayer, "LabelPlayer", 1);
    AddControl(&m_cLabelNorth, "lNorth", 1);
    AddControl(&m_cLabelMapNote, "lMapNote", 1);

    m_cLabelMapNote.SetVisible(0);
    InitControls();

    m_cLabelMapImage.m_bRotate = 1;
    m_cLabelCompass.m_bRotate = 1;
    m_cLabelPlayer.m_bRotate = 0;

    m_nFieldA90 = 0;
    m_fZoom = 1.0f;

    CGameArea* pArea = g_pAppManager->m_pGameWorld->GetCurrentArea();
    if (pArea != 0) {
        m_pRenderer = CreateMinimapRenderer();
        m_pRenderer->SetBounds(pArea->m_nMapWidth, pArea->m_nMapHeight);
        m_pRenderer->SetTexture(pArea->m_nMapTex);
    } else {
        m_pRenderer = 0;
    }

    RegisterMapControl(&m_cLabelMapImage);
    SetMinimapSetting(g_pAppManager->m_pGameOptions->m_nMinimapSetting);
}
