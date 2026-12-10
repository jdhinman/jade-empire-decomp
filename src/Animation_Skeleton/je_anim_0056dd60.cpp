// Function: je_anim_0056dd60
// Address:  0x0056dd60 (654 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:46:55.835Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056dd60
/*
 * Notes:
 * CPanelModelView::Update(float fDeltaTime) (cpanelmodelview.cpp) updates the 3D character preview panel used in character creation and the main menu/status screens.
 * 
 * Parameters & Key Offsets:
 * - this (CPanelModelView, subclass of CPanelBase):
 *   +0x10C: m_nPanelFlags (bit 1 = 0x2 set once delay timer expires)
 *   +0x16C: m_pSceneState (CModelSceneState*; +0x70 = m_bInitialized flag)
 *   +0xE50: m_LightCtrl (CModelLightController configured with two SetLightParams calls)
 *   +0xFF0: m_pModel (CModelVisual* with vtable+0x18 PlayAnim, +0x28 PlayStartAnim, +0x34 GetAnimQueueCount)
 *   +0xFF8: m_pCharData (CModelPreviewData*; +0x08 = CExoString m_sModelName, +0x14 = m_bIsFemale)
 *   +0xFFC: m_bIsRotating, +0x1000: m_nViewMode (0 = character select, 1 = alignment-aware status view)
 *   +0x1014: m_bNeedsModelReload, +0x1024: m_fDelayTimer
 * - fDeltaTime: elapsed frame delta in seconds, forwarded to CPanelBase::Update at exit.
 * 
 * Algorithm & Behavior:
 * Decrements m_fDelayTimer by fDeltaTime (clamping at 0.0f). Once <= 0.0f, sets panel flag 0x2, lazily initializes the preview scene and two light channels (white key light and dim warm fill 0.05/0.5), and if m_bNeedsModelReload is set, loads either m_pCharData->m_sModelName or fallback "p_blossom_", applies equipment, plays "start_" in mode 0, and clears the reload flag. When m_pModel has at most 1 queued animation, selects a blend time (-1.0f if 1 queued, 0.0f if empty) and queues an idle loop: in mode 0 (when not rotating) plays "pausef"/"pausem" by gender; in mode 1 queries the main character's alignment (+0x4E8, asserting at cpanelmodelview.cpp:216 if null) and plays "pausee" (<85, Closed Fist), "pauseg" (>170, Open Palm), or neutral "pause".
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /EHsc with one SEH unwind state for local CExoString sAnim. Using an if/else branch for LoadCharacterModel("p_blossom_") vs LoadCharacterModel(m_pCharData->m_sModelName) triggers tail-merged in-place CExoString construction on esp without a temporary bitflag, while inline GetSceneState() and reference accessor Flags() reproduce the exact instruction schedule and vtable register alternation.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    CExoString(const CExoString& other);
    ~CExoString();
    CExoString& operator=(const char* pText);
    const char* CStr() const;
};

struct CErrorLogger {
    void AssertFail(int nLine, const char* pFile, const char* pMsg);
};

struct CErrorSystem {
    int m_pad00[2];
    CErrorLogger* m_pLogger;
};

struct CCreature {
    int m_pad00[314]; // 0x00..0x4E7
    int m_nAlignment; // 0x4E8
};

struct CServerExoApp {
    CCreature* GetMainCharacter();
};

struct CAppManager {
    int m_pad00[40];             // 0x00..0x9F
    CServerExoApp* m_pServerApp; // 0xA0
};

extern CAppManager* g_pAppManager;
extern CErrorSystem* g_pErrorSystem;

struct CModelVisual {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnim(const char* pAnim, float fSpeed, int nFlags, int nLoop, float fBlend, int nP6); // 0x18
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void PlayStartAnim(const char* pAnim, int nFlag); // 0x28
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual int GetAnimQueueCount(); // 0x34
};

struct CModelPreviewData {
    int m_pad00[2];          // 0x00..0x07
    CExoString m_sModelName; // 0x08..0x13
    int m_bIsFemale;         // 0x14
};

struct CModelSceneState {
    int m_pad00[28]; // 0x00..0x6F
    int m_bInitialized; // 0x70
};

struct CModelLightController {
    void SetLightParams(float f1, float f2, float f3, float f4, float f5, int nFlag);
};

struct CPanelBase {
    void Update(float fDeltaTime);
};

struct CPanelModelView : CPanelBase {
    int m_pad00[67];                      // 0x000..0x10B
    uint32_t m_nPanelFlags;               // 0x10C
    int m_pad110[23];                     // 0x110..0x16B
    CModelSceneState* m_pSceneState;      // 0x16C
    int m_pad170[824];                    // 0x170..0xE4F
    CModelLightController m_LightCtrl;    // 0xE50 (size 1..padded to 0xFF0)
    int m_padE54[103];                    // 0xE54..0xFEF
    CModelVisual* m_pModel;               // 0xFF0
    int m_padFF4;                         // 0xFF4
    CModelPreviewData* m_pCharData;       // 0xFF8
    int m_bIsRotating;                    // 0xFFC
    int m_nViewMode;                      // 0x1000
    int m_pad1004[4];                     // 0x1004..0x1013
    int m_bNeedsModelReload;              // 0x1014
    int m_pad1018[3];                     // 0x1018..0x1023
    float m_fDelayTimer;                  // 0x1024

    uint32_t& Flags() { return m_nPanelFlags; }
    CModelSceneState* GetSceneState() { return m_pSceneState; }
    void SetupModelScene();
    void UpdateLighting();
    void LoadCharacterModel(CExoString sModelName);
    void ApplyEquipment();
    void Update(float fDeltaTime);
};

void CPanelModelView::Update(float fDeltaTime)
{
    if (m_fDelayTimer > 0.0f) {
        m_fDelayTimer -= fDeltaTime;
        if (m_fDelayTimer < 0.0f) {
            m_fDelayTimer = 0.0f;
        }
    }

    if (m_fDelayTimer <= 0.0f) {
        Flags() |= 2;
        if (GetSceneState()->m_bInitialized == 0) {
            SetupModelScene();
            UpdateLighting();
            m_LightCtrl.SetLightParams(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1);
            m_LightCtrl.SetLightParams(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1);
        }
        if (m_bNeedsModelReload != 0) {
            if (m_pCharData == 0) {
                LoadCharacterModel("p_blossom_");
            } else {
                LoadCharacterModel(m_pCharData->m_sModelName);
            }
            ApplyEquipment();
            if (m_nViewMode == 0 && m_pModel != 0) {
                m_pModel->PlayStartAnim("start_", 0);
            }
            m_bNeedsModelReload = 0;
        }
    }

    if (m_pModel != 0 && m_pModel->GetAnimQueueCount() <= 1) {
        float fBlend = (m_pModel->GetAnimQueueCount() != 0) ? -1.0f : 0.0f;

        if (m_nViewMode == 0) {
            if (m_bIsRotating == 0) {
                const char* pAnim = (m_pCharData->m_bIsFemale != 0) ? "pausef" : "pausem";
                m_pModel->PlayAnim(pAnim, 1.0f, 0x61, 0, fBlend, 0);
            }
        } else if (m_nViewMode == 1) {
            CCreature* pPlayer = g_pAppManager->m_pServerApp->GetMainCharacter();
            if (pPlayer == 0) {
                g_pErrorSystem->m_pLogger->AssertFail(0xd8, ".\\cpanelmodelview.cpp", 0);
            }
            int nAlignment = pPlayer->m_nAlignment;
            CExoString sAnim;
            if (nAlignment < 0x55) {
                sAnim = "pausee";
            } else if (nAlignment > 0xaa) {
                sAnim = "pauseg";
            } else {
                sAnim = "pause";
            }
            m_pModel->PlayAnim(sAnim.CStr(), 1.0f, 0, 0, fBlend, 0);
        }
    }

    CPanelBase::Update(fDeltaTime);
}
