// Function: je_game_004d97e0
// Address:  0x004d97e0 (303 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:57:28.322Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d97e0
/*
 * Notes:
 * Role: AI action handler CGameObjectActionRunner::AIActionPlaySound(CActionNode* pAction) in BioWare_GameLogic.cpp (VA 0x004d97e0, 303 B). Executes a queued play-sound action in 2D, object-attached, or 3D positional mode, returning action status 2 (complete) or 3 (error/invalid).
 * 
 * ABI & Struct Layout (`this` in ECX, __thiscall, 1 stack arg `pAction`, `ret 4`, 12-byte local CSoundResString + SEH frame):
 * - CActionNode +0x34: CSoundResString* m_pSoundName; +0x38/+0x3C/+0x40: action params (object ID or 3D coords); +0x66: uint16_t m_wParamCount (1=2D, 2=object, 4=3D).
 * - g_pSoundManager (0x0076c92c): PlaySound2D (0x0066f2f0) and PlaySound3D (0x0066f390, 12-byte CVector3i by value).
 * - g_pApp (0x0076c924) +0xA0: CGameObjectArray::GetGameObject (0x00461950); CGameObject vtable +0x70 checks audio capability before PlayObjectSound (0x00444b10).
 * 
 * Algorithm & Codegen:
 * Copies *m_pSoundName into a stack CSoundResString (ctor 0x653480, assign 0x653700, dtor 0x5a1a50 under SEH state 0). Dispatches via an if/else-if chain directly on pAction->m_wParamCount (no local copy) with `else { return 3; } return 2;` at the tail; this keeps pAction live in ESI across the param0 null check so MSVC 7.1 allocates m_nParam0 to ECX and spills it to [esp+0x20] before loading g_pApp.
 */

#include "je_common.h"

struct CSoundResString {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CSoundResString();
    ~CSoundResString();
    CSoundResString& operator=(const CSoundResString& other);
};

struct CVector3i {
    int32_t x;
    int32_t y;
    int32_t z;
};

struct CSoundManager {
    void PlaySound2D(CSoundResString* pSound, int32_t nFlag);
    void PlaySound3D(CSoundResString* pSound, CVector3i pos, int32_t nFlag);
};

struct CGameObject {
    virtual void Destruct();
    virtual void SetId();
    virtual void ResetUpdateTimes();
    virtual void AsGameObject();
    virtual void AsArea();
    virtual void AsModule();
    virtual void AsCreature();
    virtual void AsItem();
    virtual void AsTrigger();
    virtual void AsProjectile();
    virtual void AsPlaceable();
    virtual void AsDoor();
    virtual void AsAreaOfEffect();
    virtual void AsWaypoint();
    virtual void AsEncounter();
    virtual void AsStore();
    virtual void AsSoundObject();
    virtual void AsCamera();
    virtual void AsLight();
    virtual void AsEmitter();
    virtual void AsTriggerVolume();
    virtual void AsStaticMesh();
    virtual void AsDynamicObject();
    virtual void AsInteractiveObject();
    virtual void AsCombatObject();
    virtual void AsDialogueObject();
    virtual void AsScriptObject();
    virtual void AsEffectObject();
    virtual void* AsAudioCapableObject();

    void PlayObjectSound(CSoundResString* pSound, int32_t nFlag);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const uint32_t* pObjectId);
    CGameObject* FindObject(uint32_t nObjectId) {
        return GetGameObject(&nObjectId);
    }
};

struct CClientExoApp {
    int32_t m_pad00[40];
    CGameObjectArray* m_pObjectArray;
};

extern CSoundManager* g_pSoundManager;
extern CClientExoApp* g_pApp;

struct CActionNode {
    int32_t m_pad00[13];
    CSoundResString* m_pSoundName;
    uint32_t m_nParam0;
    int32_t m_nParam1;
    int32_t m_nParam2;
    int32_t m_pad44[8];
    uint16_t m_wActionType;
    uint16_t m_wParamCount;
};

struct CGameObjectActionRunner {
    int32_t AIActionPlaySound(CActionNode* pAction);
};

int32_t CGameObjectActionRunner::AIActionPlaySound(CActionNode* pAction) {
    CSoundResString sSound;
    if (!pAction->m_pSoundName) {
        return 3;
    }
    sSound = *pAction->m_pSoundName;
    if (pAction->m_wParamCount == 1) {
        g_pSoundManager->PlaySound2D(&sSound, -1);
    } else if (pAction->m_wParamCount == 2 && pAction->m_nParam0 != 0) {
        CGameObject* pObj = g_pApp->m_pObjectArray->FindObject(pAction->m_nParam0);
        if (pObj->AsAudioCapableObject()) {
            pObj->PlayObjectSound(&sSound, -1);
        }
    } else if (pAction->m_wParamCount == 4 && pAction->m_nParam0 != 0 && pAction->m_nParam1 != 0 && pAction->m_nParam2 != 0) {
        CVector3i pos;
        pos.x = pAction->m_nParam0;
        pos.y = pAction->m_nParam1;
        pos.z = pAction->m_nParam2;
        g_pSoundManager->PlaySound3D(&sSound, pos, -1);
    } else {
        return 3;
    }
    return 2;
}
