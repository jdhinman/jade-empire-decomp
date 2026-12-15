// Function: je_game_004685d0
// Address:  0x004685d0 (359 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:17:47.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004685d0
/*
 * Notes:
 * CModelAnimController::UpdateModelAnimation updates looping animation playback and binds an associated sound/event emitter for a CAuroraModel based on its animation state byte.
 * 
 * Parameters & Key Offsets:
 * - this (ECX, CModelAnimController*): owns FindEmitterHandle(const CExoString*).
 * - pModel (arg1, CAuroraModel*): +0xb0 m_sModelName (12-byte CExoString), +0xf0 m_nAnimState (unsigned char).
 * - g_pAppManager (+0xa0 m_pSoundSystem): GetEmitter(int) returns CSoundEmitter*, whose AttachModel(int nMode, CAuroraModel*) binds the model with mode 2.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pModel is NULL.
 * 2. Reads pModel->m_nAnimState:
 *    - State 1: starts looping playback of "animloop1", "animloop2", and "animloop3" via PlayAnimation(name, 1.0f, 8, 0.0f, -1.0f), copies m_sModelName into a local CExoString, resolves nHandle = FindEmitterHandle(&sName), and if nHandle >= 0 calls g_pAppManager->m_pSoundSystem->GetEmitter(nHandle)->AttachModel(2, pModel).
 *    - State 0: stops animations by calling PlayAnimation("null", 1.0f, 0, 0.0f, -1.0f) and returns via an inline epilogue without constructing any CExoString.
 *    - Any other state: skips PlayAnimation and performs the same CExoString lookup and AttachModel(2, pModel) binding.
 * 
 * Codegen: Separate block-scoped CExoString locals in the state==1 and else branches produce two 12-byte stack slots (EH states 0 and 1) that share a tail call to ~CExoString().
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const CExoString& sOther);
    ~CExoString();
};

class CAuroraModel {
public:
    unsigned char m_pad00[0xb0];
    CExoString m_sModelName;
    unsigned char m_padBC[0x34];
    unsigned char m_nAnimState;

    void PlayAnimation(const char* szAnimName, float fSpeed, int nFlags, float fStartTime, float fDuration);
};

class CSoundEmitter {
public:
    void AttachModel(int nMode, CAuroraModel* pModel);
};

class CSoundSystem {
public:
    CSoundEmitter* GetEmitter(int nHandle);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CSoundSystem* m_pSoundSystem;
};

extern CAppManager* g_pAppManager;

class CModelAnimController {
public:
    int FindEmitterHandle(const CExoString* pModelName);
    void UpdateModelAnimation(CAuroraModel* pModel);
};

void CModelAnimController::UpdateModelAnimation(CAuroraModel* pModel) {
    if (!pModel) {
        return;
    }

    unsigned char nState = pModel->m_nAnimState;
    if (nState == 1) {
        pModel->PlayAnimation("animloop1", 1.0f, 8, 0.0f, -1.0f);
        pModel->PlayAnimation("animloop2", 1.0f, 8, 0.0f, -1.0f);
        pModel->PlayAnimation("animloop3", 1.0f, 8, 0.0f, -1.0f);

        CExoString sName(pModel->m_sModelName);
        int nHandle = FindEmitterHandle(&sName);
        if (nHandle >= 0) {
            g_pAppManager->m_pSoundSystem->GetEmitter(nHandle)->AttachModel(2, pModel);
        }
    } else if (nState == 0) {
        pModel->PlayAnimation("null", 1.0f, 0, 0.0f, -1.0f);
    } else {
        CExoString sName(pModel->m_sModelName);
        int nHandle = FindEmitterHandle(&sName);
        if (nHandle >= 0) {
            g_pAppManager->m_pSoundSystem->GetEmitter(nHandle)->AttachModel(2, pModel);
        }
    }
}
