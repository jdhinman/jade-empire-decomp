// Function: je_crt_00428d50
// Address:  0x00428d50 (357 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:12:39.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00428d50
/*
 * Notes:
 * Triggers the module end/transition script and configures the overlay notification GUI screen (CGameModule::TriggerEndScript) in the Aurora game engine.
 * 
 * Parameters & Key Structures:
 * - Implicit this (CGameModule* in ECX):
 *   - +0x2fc: CResRef m_resOnEndScript (16-byte resource reference)
 *   - +0x30c: int m_bRunningEndScript (re-entrancy/active guard flag)
 * - g_pClientExoApp: CScriptVM* m_pScriptVM (+0x9c), CGuiManager* m_pGuiManager (+0xb4).
 * - CGuiScreen (screen ID 0x5d): float m_fBasePos (+0x50), float m_fAlpha (+0x74), CGuiAnimTrack m_animTrack (+0x80), CGuiImageControl m_imgControl (+0x1c4), CGuiTextControl m_txtControl (+0x47c).
 * 
 * Algorithm & Side Effects:
 * 1. Checks m_resOnEndScript.IsValid(); returns early if empty.
 * 2. Converts m_resOnEndScript to a stack CExoString, sets m_bRunningEndScript = 1, resolves the player object ID via GetPlayerObject(0, 5, 0, 1)->m_nObjectId, executes the script on g_pClientExoApp->m_pScriptVM->RunScript, and resets m_bRunningEndScript = 0.
 * 3. Fetches GUI screen 0x5d (lazily creating it via CreateScreen(0x5d, 0) if absent), clears its image texture with an empty CResRef(""), sets text StrRef 0x8561, sets m_fAlpha = 1.0f, and queues two 0.05s fade/slide keyframes on m_animTrack.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) emits a 0x20-byte stack frame (float fPos, 12-byte CExoString, 16-byte CResRef without /GS cookie) with SEH state 0 guarding sScriptName. Storing nObjId in a local preserves the exact eax/ecx/edx scratch register phase through the remaining calls.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnk;

    CExoString();
    ~CExoString();
};

struct CResRef {
    unsigned int m_nData[4];

    CResRef(const char* szName);
    int IsValid() const;
    void GetResRefStr(CExoString* pOut) const;
};

struct CGameObject {
    unsigned char m_pad00[0x08];
    unsigned int m_nObjectId;
};

struct CScriptVM {
    void RunScript(CExoString* pScriptName, unsigned int nObjectId, int bValid);
};

struct CGuiImageControl {
    void SetTexture(CResRef* pResRef, int nFlags);
};

struct CGuiTextControl {
    void SetStrRef(int nStrRef);
};

struct CGuiAnimTrack {
    void AddKeyframe(float fStart, float fEnd, float fDuration, float fDelay, int nEase, int nFlags);
};

struct CGuiScreen {
    unsigned char m_pad00[0x50];
    float m_fBasePos;
    unsigned char m_pad54[0x20];
    float m_fAlpha;
    unsigned char m_pad78[0x08];
    CGuiAnimTrack m_animTrack;
    unsigned char m_pad81[0x143];
    CGuiImageControl m_imgControl;
    unsigned char m_pad1c5[0x2b7];
    CGuiTextControl m_txtControl;
};

struct CGuiManager {
    CGuiScreen* GetScreen(int nScreenId);
    void CreateScreen(int nScreenId, int nArg);
};

struct CClientExoApp {
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;
};

extern CClientExoApp* g_pClientExoApp;

class CGameModule {
public:
    unsigned char m_pad00[0x2fc];
    CResRef m_resOnEndScript;
    int m_bRunningEndScript;

    CGameObject* GetPlayerObject(int nArg0, int nArg1, int nArg2, int nArg3);
    void TriggerEndScript();
};

void CGameModule::TriggerEndScript() {
    CScriptVM* pVM = g_pClientExoApp->m_pScriptVM;
    if (m_resOnEndScript.IsValid()) {
        CExoString sScriptName;
        m_resOnEndScript.GetResRefStr(&sScriptName);
        m_bRunningEndScript = 1;
        unsigned int nObjId = GetPlayerObject(0, 5, 0, 1)->m_nObjectId;
        pVM->RunScript(&sScriptName, nObjId, 1);
        m_bRunningEndScript = 0;

        CGuiScreen* pScreen = g_pClientExoApp->m_pGuiManager->GetScreen(0x5d);
        if (pScreen == 0) {
            g_pClientExoApp->m_pGuiManager->CreateScreen(0x5d, 0);
            pScreen = g_pClientExoApp->m_pGuiManager->GetScreen(0x5d);
        }

        CResRef resEmpty("");
        pScreen->m_imgControl.SetTexture(&resEmpty, 0);
        pScreen->m_txtControl.SetStrRef(0x8561);
        pScreen->m_fAlpha = 1.0f;
        float fPos = pScreen->m_fBasePos;
        pScreen->m_animTrack.AddKeyframe(fPos, fPos, 0.05f, 0.0f, 0, 0);
        pScreen->m_animTrack.AddKeyframe(fPos, 0.0f, 0.05f, 0.5f, 0, 1);
    }
}
