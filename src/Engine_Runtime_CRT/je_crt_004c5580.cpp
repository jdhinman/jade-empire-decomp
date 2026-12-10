// Function: je_crt_004c5580
// Address:  0x004c5580 (841 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:50:09.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c5580
/*
 * Notes:
 * CNWSInteractiveObject::UpdateSelectionIcons synchronizes overhead selection icons and world visual effects on an interactive game object based on quest status, cutscene suppression, and player interactability.
 * 
 * Parameters & Key Offsets:
 * - `this` (CNWSInteractiveObject*): `CObjectId m_idSelf` at +0x08, `m_bHasQuestEffect` at +0x4D8, `m_bHasSecondaryEffect` at +0x4DC, `m_bHideEffects` at +0x588, `m_nIconId` at +0x714, `m_nIconStyle` at +0x718, `m_bSelectable` at +0x71C, `m_pEffectHandle` at +0x7A4, `m_pSecondaryEffectHandle` at +0x7A8.
 * - Reads `g_pAppManager->GetClientExoApp()->m_nCutsceneCount` (+0x1EC, unsigned) and `GetPlayerCreature()->CanInteractWith(m_idSelf, 0, 0, 0)`.
 * 
 * Algorithm & Side Effects:
 * 1. Computes a 3-bit desired state mask: bit 1 (0x2) if quest effect is enabled, not hidden, and cutscene count <= 0; ORs 0x5 if selectable and player can interact, else 0x1 if selectable.
 * 2. Derives current state mask from `m_pEffectHandle` (2) or `m_nIconStyle` (0->1, 1->3, 2->5).
 * 3. On state change, destroys any active primary visual effect, removes any existing world icon via temporary `CWorldIconClient().RemoveIcon(m_nIconId, g_InvalidObjectId)`, resets `m_nIconId`/`m_nIconStyle` to -1, and either spawns a new overhead icon (`ui_select_a`, `ui_select_ad`, or `ui_select_a1`, 32x32 at offset 0.5/0.5 on hook `"camerahook"`) or creates visual effect 0x7C.
 * 4. Independently creates (effect 0xB3) or destroys `m_pSecondaryEffectHandle` based on `m_bHasSecondaryEffect` and cutscene suppression.
 * 
 * Codegen: MSVC 7.1 `/O2 /GS /EHsc` with 3 EH states (reusing slot `[esp+0xC]` for temporary `CWorldIconClient`), `CObjectId` self-check copy ctor, `CResRef::operator=` by-value return, and inline `GetClientExoApp()` aligning scratch register phase.
 */

typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef(const char* szName);
    CResRef operator=(const CResRef& rhs);
};

class CObjectId {
public:
    uint32_t m_nId;

    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
    operator uint32_t() const { return m_nId; }
};

extern const CObjectId g_InvalidObjectId;

class CGameCreature {
public:
    int CanInteractWith(uint32_t idTarget, int nParam2, int nParam3, int nParam4);
};

class CClientExoApp {
public:
    int m_nPad0[123];
    uint32_t m_nCutsceneCount;

    CGameCreature* GetPlayerCreature();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

extern void DestroyVisualEffect(void* pEffect, int bImmediate);
extern void* CreateVisualEffect(int nEffectId, CObjectId idTarget, int nParam3, int nParam4, int nParam5, int nParam6, int nParam7);

struct SWorldIconParams {
    int m_nType;
    float m_fDuration;
    float m_fOffsetX;
    float m_fOffsetY;
    int m_nPad10;
    int m_nPad14;
    void* m_pOwner;
    int m_nIconId;
    CExoString m_sHookName;
    int m_nPad2C;
    CResRef m_resIcon;
    int m_nWidth;
    int m_nHeight;

    SWorldIconParams();
};

class CWorldIconClient {
public:
    virtual ~CWorldIconClient() {}
    void RemoveIcon(int nIconId, CObjectId idTarget);
    int AddIcon(SWorldIconParams* pParams);
};

class CNWSInteractiveObject {
public:
    int m_nPad0[2];
    CObjectId m_idSelf;
    int m_nPad1[307];
    int m_bHasQuestEffect;
    int m_bHasSecondaryEffect;
    int m_nPad2[42];
    int m_bHideEffects;
    int m_nPad3[98];
    int m_nIconId;
    int m_nIconStyle;
    int m_bSelectable;
    int m_nPad4[33];
    void* m_pEffectHandle;
    void* m_pSecondaryEffectHandle;

    void UpdateSelectionIcons();
};

void CNWSInteractiveObject::UpdateSelectionIcons() {
    unsigned int nDesiredFlags = 0;
    if (m_bHasQuestEffect != 0 && m_bHideEffects == 0 &&
        g_pAppManager->GetClientExoApp()->m_nCutsceneCount <= 0) {
        nDesiredFlags = 2;
    }

    if (m_bSelectable != 0) {
        if (g_pAppManager->GetClientExoApp()->GetPlayerCreature() != 0 &&
            g_pAppManager->GetClientExoApp()->GetPlayerCreature()->CanInteractWith(m_idSelf, 0, 0, 0) != 0) {
            nDesiredFlags |= 5;
        } else {
            nDesiredFlags |= 1;
        }
    }

    unsigned int nCurrentFlags = 0;
    if (m_pEffectHandle != 0) {
        nCurrentFlags = 2;
    } else if (m_nIconStyle == 0) {
        nCurrentFlags = 1;
    } else if (m_nIconStyle == 1) {
        nCurrentFlags = 3;
    } else if (m_nIconStyle == 2) {
        nCurrentFlags = 5;
    }

    if (nDesiredFlags != nCurrentFlags) {
        if (m_pEffectHandle != 0) {
            DestroyVisualEffect(m_pEffectHandle, 0);
            m_pEffectHandle = 0;
        }

        if (m_nIconId != -1) {
            CWorldIconClient().RemoveIcon(m_nIconId, g_InvalidObjectId);
            m_nIconId = -1;
        }

        m_nIconStyle = -1;

        if (nDesiredFlags == 1 || nDesiredFlags == 3 || nDesiredFlags == 5 || nDesiredFlags == 7) {
            SWorldIconParams params;
            CResRef resIcon;
            if (nDesiredFlags == 1) {
                resIcon = CResRef("ui_select_a");
                m_nIconStyle = 0;
            } else if (nDesiredFlags == 5) {
                resIcon = CResRef("ui_select_ad");
                m_nIconStyle = 2;
            } else {
                resIcon = CResRef("ui_select_a1");
                m_nIconStyle = 1;
            }
            params.m_resIcon = resIcon;
            params.m_fOffsetX = 0.5f;
            params.m_fOffsetY = 0.5f;
            params.m_pOwner = this;
            params.m_nHeight = 32;
            params.m_nWidth = 32;

            CWorldIconClient iconClient;
            m_nIconId = iconClient.AddIcon(&params);
        } else if (nDesiredFlags == 2) {
            m_pEffectHandle = CreateVisualEffect(0x7c, m_idSelf, 0, -2, 1, 0, 1);
        }
    }

    if (m_bHasSecondaryEffect != 0 && g_pAppManager->GetClientExoApp()->m_nCutsceneCount <= 0) {
        if (m_pSecondaryEffectHandle == 0) {
            m_pSecondaryEffectHandle = CreateVisualEffect(0xb3, m_idSelf, 0, -2, 1, 0, 1);
        }
    } else if (m_pSecondaryEffectHandle != 0) {
        DestroyVisualEffect(m_pSecondaryEffectHandle, 0);
        m_pSecondaryEffectHandle = 0;
    }
}
