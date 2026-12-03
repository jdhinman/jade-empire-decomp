// Function: je_anim_004fb5b0
// Address:  0x004fb5b0 (577 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:27:17.894Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb5b0
/*
 * Notes:
 * CAnimController::TriggerTransition (VA 0x004fb5b0, Animation_Skeleton.cpp) handles state-5 animation transitions on an actor controller, either opening GUI panel 0x2c for special-tagged entries or dispatching an animation through either the alternate slot dispatcher or the rules manager.
 * 
 * State guard: copies the packed bitfield at +0x188 via CPackedState::operator= (including self-assignment check) and extracts ((m_nVal & g_nStateMask) >> g_nStateShift), returning immediately unless it equals 5.
 * 
 * Special UI branch: asserts m_pData1C (+0x1c) is non-null (line 0x153) and compares m_pData1C->m_sTagD4 (+0xd4) against the special tag. On match, ensures GUI panel 0x2c is open, sets its value to 0x31, shows it with flag 1, and returns.
 * 
 * Animation dispatch: copies m_pData1C->m_sAnimC8 (+0xc8) into a local CExoString (falling back to g_sDefaultAnim if empty). If m_nUseRandom1BC (+0x1bc) is non-zero, flips a coin via rand() % 2; on non-zero, queries the world position at +0x20 and calls FindSlot(&pWorld->m_pos20, GetId()). If a valid slot (!= -1) is found, dispatches via g_pAnimDispatch->SendAnim(GetId(), &sAnim, nSlot, this); otherwise logs an assertion at line 0x344 and falls back to g_pGameApp->GetRules()->PlayAnim(GetId(), &sAnim), matching both the zero-coin and non-random fallback paths.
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

    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    int32_t operator==(const char* szText) const;
    int32_t MatchesTag(const char* szText) const;
};

struct CPackedState {
    uint32_t m_nVal;
    CPackedState& operator=(const CPackedState& rhs) {
        if (this != &rhs) {
            m_nVal = rhs.m_nVal;
        }
        return *this;
    }
};

class CGuiPanel2C {
public:
    void SetValue(int32_t nVal);
    void Show(int32_t bShow);
};

class CGuiManager {
public:
    CGuiPanel2C* FindPanel(int32_t nPanelId);
    void OpenPanel(int32_t nPanelId, int32_t nFlag);
};

class CWorldSub {
public:
    uint8_t m_pad00[0x20];
    uint32_t m_pos20;
};

class CRulesManager {
public:
    CWorldSub* GetWorld();
    void PlayAnim(uint32_t nId, CExoString* pAnim);
};

class CGameApp {
public:
    uint8_t m_pad00[0xa0];
    CRulesManager* m_pRules;
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CRulesManager* GetRules() { return m_pRules; }
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

class CAnimDispatch {
public:
    void SendAnim(uint32_t nId, CExoString* pAnim, int32_t nSlot, void* pOwner);
};

class CAnimData {
public:
    uint8_t m_pad00[0xc8];
    CExoString m_sAnimC8;    // 0xc8
    CExoString m_sTagD4;     // 0xd4
};

extern uint32_t g_nStateMask;
extern uint32_t g_nStateShift;
extern CGameApp* g_pGameApp;
extern CErrorSystem* g_pErrorSystem;
extern CAnimDispatch* g_pAnimDispatch;
extern CExoString g_sDefaultAnim;

class CAnimController {
public:
    uint8_t m_pad00[0x1c];
    CAnimData* m_pData1C;       // 0x1c
    uint8_t m_pad20[0x168];
    CPackedState m_state188;    // 0x188
    uint8_t m_pad18C[0x30];
    int32_t m_nUseRandom1BC;    // 0x1bc

    uint32_t GetId();
    int32_t FindSlot(void* pPos, uint32_t nId);
    void TriggerTransition();
};

void CAnimController::TriggerTransition() {
    CPackedState state;
    state = m_state188;
    if (((state.m_nVal & g_nStateMask) >> g_nStateShift) != 5) {
        return;
    }

    if (m_pData1C == 0) {
        g_pErrorSystem->m_pLogger->Log(0x153, "Animation_Skeleton.cpp", "m_pData1C != NULL");
    }
    if (m_pData1C->m_sTagD4 == "special") {
        if (!g_pGameApp->m_pGuiManager->FindPanel(0x2c)) {
            g_pGameApp->m_pGuiManager->OpenPanel(0x2c, 0);
        }
        g_pGameApp->m_pGuiManager->FindPanel(0x2c)->SetValue(0x31);
        g_pGameApp->m_pGuiManager->FindPanel(0x2c)->Show(1);
        return;
    }

    if (m_pData1C == 0) {
        g_pErrorSystem->m_pLogger->Log(0x152, "Animation_Skeleton.cpp", "m_pData1C != NULL");
    }
    CExoString sAnim(m_pData1C->m_sAnimC8);
    if (sAnim.MatchesTag("")) {
        sAnim = g_sDefaultAnim;
    }

    if (m_nUseRandom1BC != 0) {
        state.m_nVal = (uint32_t)(rand() % 2);
        if (state.m_nVal != 0) {
            CWorldSub* pWorld = g_pGameApp->m_pRules->GetWorld();
            int32_t nSlot = FindSlot(&pWorld->m_pos20, GetId());
            if (nSlot != -1) {
                g_pAnimDispatch->SendAnim(GetId(), &sAnim, nSlot, this);
                return;
            }
            g_pErrorSystem->m_pLogger->Log(0x344, "Animation_Skeleton.cpp", "nSlot != -1");
            g_pGameApp->GetRules()->PlayAnim(GetId(), &sAnim);
        } else {
            g_pGameApp->GetRules()->PlayAnim(GetId(), &sAnim);
        }
    } else {
        g_pGameApp->GetRules()->PlayAnim(GetId(), &sAnim);
    }
}
