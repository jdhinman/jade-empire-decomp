// Function: je_crt_00582f40
// Address:  0x00582f40 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:30:27.214Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582f40
/*
 * Notes:
 * Main menu 3D background scene loader in Engine_Runtime_CRT.cpp (Jade Empire UI / main menu subsystem) that loads the "aui1" background area and configures its active camera.
 * 
 * Signature & Struct Offsets:
 * - __thiscall on CMainMenuController (this in ECX, 0 stack args, void return).
 * - CMainMenuController+0x16c: CMenuBackgroundScene* m_pBackgroundScene.
 * - CMenuBackgroundScene+0x5c: CSceneNode* m_pCameraTarget (virtual SetPosition(Vector3) at vtable+0x40).
 * - CMenuBackgroundScene+0x60: CSceneNode* m_pCameraNode (virtual Vector3 GetPosition() at vtable+0x28).
 * - CMenuBackgroundScene+0x70: CSceneCameraEntry* m_pCameras (stride 0x1b4 per entry).
 * - CMenuBackgroundScene+0x78: int m_nNumCameras.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a 12-byte CExoString("aui1") under SEH state 0 and invokes m_pBackgroundScene->LoadScene(sAreaName).
 * 2. On success, iterates 0..m_nNumCameras-1, computing pCamera = m_pCameras ? m_pCameras + i : 0, and returns early if TryActivateCamera(pCamera) succeeds.
 * 3. If no scene camera activates, falls back to SetDefaultCamera(Vector3(-10.607f, -16.225f, -16.301f), 0, Vector3(-28.169f, -29.261f, -15.276f)) and syncs m_pCameraTarget's position to m_pCameraNode->GetPosition().
 * 4. Destroys sAreaName on exit. Keeping vLookAt as a local and reading m_pCameraNode before m_pCameraTarget reproduces the exact 0x24-byte stack frame and esi/edi register coloring.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nCategory;

    CExoString(const char* szSource);
    ~CExoString();
};

struct CSceneCameraEntry {
    unsigned char m_data[0x1b4];
};

class CSceneNode {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual Vector3 GetPosition();
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void SetPosition(Vector3 vPos);
};

class CMenuBackgroundScene {
public:
    unsigned char m_pad00[0x5c];
    CSceneNode* m_pCameraTarget;
    CSceneNode* m_pCameraNode;
    unsigned char m_pad64[0x0c];
    CSceneCameraEntry* m_pCameras;
    unsigned char m_pad74[0x04];
    int m_nNumCameras;

    int LoadScene(const CExoString& sAreaName);
    int TryActivateCamera(CSceneCameraEntry* pCamera);
    void SetDefaultCamera(Vector3 vPos, int nMode, const Vector3& vLookAt);
};

class CMainMenuController {
public:
    unsigned char m_pad00[0x16c];
    CMenuBackgroundScene* m_pBackgroundScene;

    void LoadMainMenuScene();
};

void CMainMenuController::LoadMainMenuScene() {
    CExoString sAreaName("aui1");
    CMenuBackgroundScene* pScene = m_pBackgroundScene;

    if (pScene->LoadScene(sAreaName)) {
        for (int i = 0; i < pScene->m_nNumCameras; ++i) {
            CSceneCameraEntry* pCamera = pScene->m_pCameras;
            if (pCamera != 0) {
                pCamera += i;
            }
            if (pScene->TryActivateCamera(pCamera)) {
                return;
            }
        }

        Vector3 vLookAt(-28.169f, -29.261f, -15.276f);
        pScene->SetDefaultCamera(Vector3(-10.607f, -16.225f, -16.301f), 0, vLookAt);
        CSceneNode* pNode = pScene->m_pCameraNode;
        CSceneNode* pTarget = pScene->m_pCameraTarget;
        pTarget->SetPosition(pNode->GetPosition());
    }
}
