// Function: je_game_00511f80
// Address:  0x00511f80 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:00:51.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00511f80
/*
 * Notes:
 * CVisualEffect::AddMotionBlur (companion to CVisualEffect::RemoveMotionBlur in cvisualeffect.cpp) increments the global motion blur reference counter when a motion-blur visual effect is applied to the active player object, configuring and enabling motion blur on the first active instance.
 * 
 * Algorithm: copies m_nTargetObjectId (offset +0x3C) into a stack local nObjId and looks up the target CGameObject* via g_pAppManager->m_pClientExoApp->GetGameObject(&nObjId) (m_pClientExoApp at +0xA0). If found, it increments the 16-bit global g_nMotionBlurCount and queries g_pAppManager->m_pClientExoApp->GetPlayerObject(). If a player object exists and its m_nObjectId (offset +0x08) differs from the target's m_nObjectId, it returns without enabling the effect. Otherwise, when g_nMotionBlurCount equals 1, it calls SetMotionBlurStrength(0.75f) (0x3F400000) and EnableMotionBlur().
 * 
 * Under MSVC 7.1 /O2, caching g_pAppManager->m_pClientExoApp into a local pClient before calling GetGameObject snaps the exact ecx/edx scratch-register phase and matches all 30 instructions with zero stack delta.
 */

struct CGameObject {
    int m_nPad0[2];
    int m_nObjectId;
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(unsigned int* pObjectId);
    CGameObject* GetPlayerObject();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;
extern short g_nMotionBlurCount;

extern "C" void SetMotionBlurStrength(float fStrength);
extern "C" void EnableMotionBlur();

class CVisualEffect {
public:
    int m_nPad0[15];
    unsigned int m_nTargetObjectId;

    void AddMotionBlur();
};

void CVisualEffect::AddMotionBlur() {
    unsigned int nObjId = m_nTargetObjectId;
    CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
    CGameObject* pTarget = pClient->GetGameObject(&nObjId);
    if (pTarget != 0) {
        ++g_nMotionBlurCount;
        CGameObject* pPlayer = g_pAppManager->m_pClientExoApp->GetPlayerObject();
        if (pPlayer != 0 && pPlayer->m_nObjectId != pTarget->m_nObjectId) {
            return;
        }
        if (g_nMotionBlurCount == 1) {
            SetMotionBlurStrength(0.75f);
            EnableMotionBlur();
        }
    }
}
