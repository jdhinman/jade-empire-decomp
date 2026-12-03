// Function: je_anim_004fb960
// Address:  0x004fb960 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:35:53.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb960
/*
 * Notes:
 * State exit handler on an animation controller state object. It first clears the state flag at this+0x194 to 0 and calls ResetBase(). It then asserts that the owner pointer at this+0x1c is non-null (logging line 0x154 via g_pEngineApp+0x08 if null). Next, it queries the owner embedded subobject at owner+0xe0 for its tag string (index 0), receiving a 12-byte CExoString temporary via hidden sret stack space (guarded by SEH state 0), and compares it against a constant C-string tag (such as the player tag) before destroying the temporary. If the tag matches, it checks via g_pGameApp+0xb4 whether GUI panel 0x42 is currently open and, if so, closes panel 0x42. Modders adjusting HUD/panel visibility transitions when leaving special animation states can hook this routine.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    ~CExoString();
    int32_t operator==(const char* szText) const;
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CAssertLogger {
public:
    void LogAssert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CEngineApp {
    uint32_t m_pad00[2];
    CAssertLogger* m_pLogger;
};

extern CEngineApp* g_pEngineApp;

class CGuiManager {
public:
    int32_t IsPanelOpen(int32_t nPanelId);
    void ClosePanel(int32_t nPanelId);
};

struct CGameApp {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CGameApp* g_pGameApp;

class CTagSubObj {
public:
    CExoString GetTag(int32_t nIndex);
    uint32_t m_pad00;
};

struct CAnimOwner {
    uint8_t m_pad00[0xe0];
    CTagSubObj m_subE0;
};

class CAnimState {
public:
    uint8_t m_pad00[0x1c];
    CAnimOwner* m_pOwner1C;
    uint8_t m_pad20[0x174];
    int32_t m_nField194;

    void ResetBase();
    void OnExit();
};

void CAnimState::OnExit() {
    m_nField194 = 0;
    ResetBase();
    if (m_pOwner1C == 0) {
        g_pEngineApp->m_pLogger->LogAssert(0x154, "AnimState.cpp", "m_pOwner != NULL");
    }
    if (m_pOwner1C->m_subE0.GetTag(0) == "player") {
        if (g_pGameApp->m_pGuiManager->IsPanelOpen(0x42)) {
            g_pGameApp->m_pGuiManager->ClosePanel(0x42);
        }
    }
}
