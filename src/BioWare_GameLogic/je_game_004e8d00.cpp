// Function: je_game_004e8d00
// Address:  0x004e8d00 (676 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:13:40.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8d00
/*
 * Notes:
 * CCameraManager::CreateCameraForMode instantiates a camera controller subclass corresponding to an engine camera mode enum (`0x106d`..`0x1074`) and binds it to the owning camera manager.
 * 
 * Parameters & Offsets:
 * - `this` (`CCameraManager*` in `ecx`/`ebp`): holds typed camera slots at `+0x10` (`m_pCam3`, `0x110` B), `+0x14` (`m_pCam5`, `0x10c` B), `+0x18` (`m_pCam4`, `0x90` B), `+0x1c` (`m_pCam2`, `0x280` B), `+0x20` (`m_pCam1`, `0x54` B), `+0x24` (`m_pCam0`, `0x4c` B), and `+0x28` (`m_pCam6`, `0xa0` B).
 * - `nMode` (`int`, `[esp+0x28]`): 8-entry dense jump table biased by `-0x106d` (`0x106d`..`0x1074`); out-of-range values return without allocating.
 * - `CBaseCamera::m_pOwner` (`+0x28`): back-pointer to `CCameraManager*`, populated via a shared tail store across all 7 valid camera cases.
 * 
 * Algorithm & Side Effects:
 * Queries `g_pAppManager->m_pObjectArray` (`+0xa0`) for `m_pSceneManager` (`+0x124`) and the active `CGameObject*`, then switches on `nMode` to `new`-allocate the matching camera controller (SEH unwind states 0..6 for `operator delete` on constructor exception), passing `pScene->GetRootNode()` (vtable `+0x04`) plus mode-specific parameters (`pObj->m_pController->GetControllerData()`, `4.0f`/`2.0f` offsets, `pObj->m_oidSelf` + `0`, or the player's `CGameObjectID` defaulting to `g_oidInvalid`).
 * 
 * Compiler Codegen Notes:
 * - `CGameObjectID`'s copy constructor performs a self-assignment guard (`if (this != &rOther) m_nID = rOther.m_nID;`) emitted inline when passed by value in cases `0x106d`/`0x1070`.
 * - Calling `g_pAppManager->GetObjectArray()->GetPlayer()` in both the null check and dereference triggers MSVC 7.1 CSE (`mov ecx, [eax+0x1e4]; test ecx, ecx; je; mov eax, ecx`) for an exact 195/195 byte match.
 */

struct CGameObjectID {
    unsigned long m_nID;

    CGameObjectID(const CGameObjectID& rOther) {
        if (this != &rOther) {
            m_nID = rOther.m_nID;
        }
    }
};

extern CGameObjectID g_oidInvalid;

struct CSceneNode;

struct CSceneManager {
    virtual void VFunc00();
    virtual CSceneNode* GetRootNode(); // +0x04
};

struct CObjectController {
    void* GetControllerData();
};

struct CGameObject {
    unsigned char m_pad00[0x08];
    CGameObjectID m_oidSelf;            // +0x08
    unsigned char m_pad0c[0x518];
    CObjectController* m_pController;   // +0x524
};

struct CGameObjectArray {
    unsigned char m_pad00[0x124];
    CSceneManager* m_pSceneManager;     // +0x124
    unsigned char m_pad128[0xbc];
    CGameObject* m_pPlayerObject;       // +0x1e4

    CGameObject* GetActiveObject();
    CGameObject* GetPlayer() { return m_pPlayerObject; }
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;   // +0xa0
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

struct CCameraManager;

struct CBaseCamera {
    unsigned char m_pad00[0x28];
    CCameraManager* m_pOwner;           // +0x28
};

struct CCamMode0 : CBaseCamera {
    unsigned char m_pad2c[0x20]; // total 0x4c
    CCamMode0(CSceneNode* pRoot, void* pData);
};

struct CCamMode1 : CBaseCamera {
    unsigned char m_pad2c[0x28]; // total 0x54
    CCamMode1(CSceneNode* pRoot, void* pData);
};

struct CCamMode2 : CBaseCamera {
    unsigned char m_pad2c[0x254]; // total 0x280
    CCamMode2(CSceneNode* pRoot, CGameObjectID oidTarget);
};

struct CCamMode3 : CBaseCamera {
    unsigned char m_pad2c[0xe4]; // total 0x110
    CCamMode3(CSceneNode* pRoot, const CGameObjectID& oidTarget, const int& rZero);
};

struct CCamMode4 : CBaseCamera {
    unsigned char m_pad2c[0x64]; // total 0x90
    CCamMode4(CSceneNode* pRoot, void* pData, int nFlag);
};

struct CCamMode5 : CBaseCamera {
    unsigned char m_pad2c[0xe0]; // total 0x10c
    CCamMode5(CSceneNode* pRoot, void* pData, float fDist, float fHeight);
};

struct CCamMode6 : CBaseCamera {
    unsigned char m_pad2c[0x74]; // total 0xa0
    CCamMode6(CSceneNode* pRoot, void* pData);
};

struct CCameraManager {
    unsigned char m_pad00[0x10];
    CCamMode3* m_pCam3;     // +0x10
    CCamMode5* m_pCam5;     // +0x14
    CCamMode4* m_pCam4;     // +0x18
    CCamMode2* m_pCam2;     // +0x1c
    CCamMode1* m_pCam1;     // +0x20
    CCamMode0* m_pCam0;     // +0x24
    CCamMode6* m_pCam6;     // +0x28

    void CreateCameraForMode(int nMode);
};

void CCameraManager::CreateCameraForMode(int nMode)
{
    CGameObjectArray* pObjArray = g_pAppManager->m_pObjectArray;
    CSceneManager* pScene = pObjArray->m_pSceneManager;
    CGameObject* pObj = pObjArray->GetActiveObject();

    switch (nMode) {
    case 0x1074:
        m_pCam0 = new CCamMode0(pScene->GetRootNode(), pObj->m_pController->GetControllerData());
        m_pCam0->m_pOwner = this;
        break;
    case 0x1073:
        m_pCam1 = new CCamMode1(pScene->GetRootNode(), pObj->m_pController->GetControllerData());
        m_pCam1->m_pOwner = this;
        break;
    case 0x106d:
    case 0x1070:
        {
            CGameObjectID oidTarget = g_oidInvalid;
            if (g_pAppManager->GetObjectArray()->GetPlayer() != 0) {
                oidTarget = g_pAppManager->GetObjectArray()->GetPlayer()->m_oidSelf;
            }
            m_pCam2 = new CCamMode2(pScene->GetRootNode(), oidTarget);
            m_pCam2->m_pOwner = this;
        }
        break;
    case 0x106f:
        m_pCam3 = new CCamMode3(pScene->GetRootNode(), pObj->m_oidSelf, 0);
        m_pCam3->m_pOwner = this;
        break;
    case 0x1071:
        m_pCam4 = new CCamMode4(pScene->GetRootNode(), pObj->m_pController->GetControllerData(), 0);
        m_pCam4->m_pOwner = this;
        break;
    case 0x106e:
        m_pCam5 = new CCamMode5(pScene->GetRootNode(), pObj->m_pController->GetControllerData(), 4.0f, 2.0f);
        m_pCam5->m_pOwner = this;
        break;
    case 0x1072:
        m_pCam6 = new CCamMode6(pScene->GetRootNode(), pObj->m_pController->GetControllerData());
        m_pCam6->m_pOwner = this;
        break;
    }
}
