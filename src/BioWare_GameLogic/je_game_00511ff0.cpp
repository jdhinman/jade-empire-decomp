// Function: je_game_00511ff0
// Address:  0x00511ff0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:41:14.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00511ff0
/*
 * Notes:
 * CVisualEffect::RemoveMotionBlur (from .\cvisualeffect.cpp, line 2045) decrements the global reference-counted motion blur counter when a visual effect targeting a valid game object terminates, disabling the screen-space motion blur effect once the counter reaches zero.
 * 
 * First, it copies m_nTargetObjectId (offset +0x3C on CVisualEffect) into a stack local nObjId and queries g_pAppManager->m_pClientExoApp->GetGameObject(&nObjId) (m_pClientExoApp at offset +0xA0). If the target object still exists, it decrements the 16-bit signed global counter g_nMotionBlurCount. If the counter underflows below zero, it reports an assertion via g_pExoBase->m_pErrorHandler->AssertFailed(2045, ".\\cvisualeffect.cpp", ...) and clamps g_nMotionBlurCount back to 0. Whenever g_nMotionBlurCount equals zero (either after clamping or after a normal decrement), it calls DisableMotionBlur().
 * 
 * Under MSVC 7.1 /O2, caching g_pAppManager->m_pClientExoApp into a local pointer before passing &nObjId snaps the ecx/edx scratch-register phase on instructions 2..6, and MSVC jump-threads the zero check after the negative-underflow clamp to match all 27 instructions with zero stack delta.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

class CGameObject;

class CClientExoApp {
public:
    CGameObject* GetGameObject(unsigned int* pObjectId);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;
extern short g_nMotionBlurCount;

void DisableMotionBlur();

class CVisualEffect {
public:
    int m_nPad0[15];
    unsigned int m_nTargetObjectId;

    void RemoveMotionBlur();
};

void CVisualEffect::RemoveMotionBlur() {
    unsigned int nObjId = m_nTargetObjectId;
    CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
    if (pClient->GetGameObject(&nObjId) != 0) {
        --g_nMotionBlurCount;
        if (g_nMotionBlurCount < 0) {
            g_pExoBase->m_pErrorHandler->AssertFailed(2045, ".\\cvisualeffect.cpp", "CVisualEffect::RemoveMotionBlur(): Motion blur count is negative somehow...Capping at 0...I suppose you should tell Howard about this...");
            g_nMotionBlurCount = 0;
        }
        if (g_nMotionBlurCount == 0) {
            DisableMotionBlur();
        }
    }
}
