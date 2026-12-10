// Function: je_crt_00501620
// Address:  0x00501620 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:05:13.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501620
/*
 * Notes:
 * CreateAmpEffect (CAmpEffect::Create, 0x00501620, 394 bytes, .\AmpEffect.cpp) validates and executes an amplified/scripted visual effect resource on the active area while guarding against recursive stack overflow.
 * 
 * Parameters & Key State:
 * - pResRef (arg0, CResRef*): 16-byte resource reference naming the effect script/data.
 * - fScale (arg1, float): intensity/scale parameter pushed onto g_afAmpScaleStack and forwarded to execution.
 * - Global stack state: g_afAmpScaleStack[8] (0x0076c9d0), g_nAmpStackDepth (0x0076c9f0, cap 7), g_pPendingAmpEffect (0x0076c9f4), and g_aAmpResRefStack[8] (0x0076c9f8).
 * - CAppManager: m_pClientExoApp at +0xa0, m_cAmpEffects at +0xebb0. CGameArea: m_pScriptHost at +0x1c8.
 * 
 * Algorithm & Side Effects:
 * First verifies that g_pAppManager->m_pClientExoApp and its active CGameArea are non-null, and that pResRef->IsValid() succeeds; otherwise returns 0. If g_nAmpStackDepth >= 7, logs "CAmpEffect::Create(): Stack Overflow" (.\AmpEffect.cpp, line 39) via g_pAssertManager->m_pLogger and returns 0. Otherwise loads three 256-byte /GS-protected text buffers via LoadAmpEffectBuffers. On success, records fScale and *pResRef on the effect stacks (incrementing g_nAmpStackDepth), enables the area script host context via vtable +0x04 -> +0x04(1), executes the buffers via ExecuteAmpEffectBuffers, and if g_pPendingAmpEffect was populated, registers it into g_pAppManager->m_cAmpEffects, destroys the temporary via its virtual deleting destructor, and clears g_pPendingAmpEffect to null.
 */

struct CResRef {
    char m_szResRef[16];

    int IsValid();
    CResRef operator=(const CResRef& rhs);
};

class CAssertLogger {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

class CAssertManager {
public:
    int m_nPad0[2];
    CAssertLogger* m_pLogger;
};

class CAmpScriptContext {
public:
    virtual void VFunc00();
    virtual void SetActiveFlag(int bActive);
};

class CAmpScriptHost {
public:
    virtual void VFunc00();
    virtual CAmpScriptContext* GetContext();
};

class CGameArea {
public:
    int m_nPad0[114];
    CAmpScriptHost* m_pScriptHost;

    CAmpScriptHost* GetScriptHost() { return m_pScriptHost; }
};

class CClientExoApp {
public:
    CGameArea* GetArea();
};

class CAmpEffect {
public:
    virtual ~CAmpEffect();
};

class CAmpEffectList {
public:
    void AddEffect(CAmpEffect** ppEffect);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
    int m_nPad1[15043];
    CAmpEffectList m_cAmpEffects;
};

extern CAppManager* g_pAppManager;
extern CAssertManager* g_pAssertManager;

extern float g_afAmpScaleStack[8];
extern int g_nAmpStackDepth;
extern CAmpEffect* g_pPendingAmpEffect;
extern CResRef g_aAmpResRefStack[8];

extern "C" int LoadAmpEffectBuffers(CResRef* pResRef, char* szBuf1, char* szBuf2, char* szBuf3);
extern "C" void ExecuteAmpEffectBuffers(char* szBuf1, char* szBuf2, char* szBuf3, float fScale);

int CreateAmpEffect(CResRef* pResRef, float fScale) {
    if (!g_pAppManager->m_pClientExoApp || !g_pAppManager->m_pClientExoApp->GetArea()) {
        return 0;
    }
    if (!pResRef->IsValid()) {
        return 0;
    }
    if (g_nAmpStackDepth >= 7) {
        g_pAssertManager->m_pLogger->LogError(39, ".\\AmpEffect.cpp", "CAmpEffect::Create(): Stack Overflow");
        return 0;
    }

    char szBuf1[256];
    char szBuf2[256];
    char szBuf3[256];
    int nLoaded = LoadAmpEffectBuffers(pResRef, szBuf1, szBuf2, szBuf3);
    if (nLoaded) {
        g_afAmpScaleStack[g_nAmpStackDepth] = fScale;
        g_aAmpResRefStack[g_nAmpStackDepth++] = *pResRef;
        g_pAppManager->m_pClientExoApp->GetArea()->GetScriptHost()->GetContext()->SetActiveFlag(1);
        ExecuteAmpEffectBuffers(szBuf1, szBuf2, szBuf3, fScale);
        if (g_pPendingAmpEffect) {
            CAmpEffect* pEffect = g_pPendingAmpEffect;
            g_pAppManager->m_cAmpEffects.AddEffect(&pEffect);
            if (g_pPendingAmpEffect) {
                delete g_pPendingAmpEffect;
            }
            g_pPendingAmpEffect = 0;
        }
    }
    return nLoaded;
}
