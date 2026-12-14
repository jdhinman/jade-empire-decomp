// Function: je_game_004e8a50
// Address:  0x004e8a50 (505 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:41.031Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8a50
/*
 * Notes:
 * Detaches and destroys all seven player camera mode instances and the associated camera data object owned by CPlayerCameraController (cplayercreature.cpp).
 * 
 * Class & Layout (CPlayerCameraController):
 * - +0x10..+0x28: seven polymorphic CCameraMode* pointers (m_pCamera0..m_pCamera6; virtual destructor at vtable+0x00, owner back-pointer m_pOwner at +0x28).
 * - +0x2C m_pCameraData: non-virtual CCameraData* destroyed via ~CCameraData (0x00459970) and operator delete (0x006b2306).
 * 
 * Algorithm & Side Effects:
 * - Safely navigates g_pAppManager (0x0076c924) -> m_pWorld (+0xA0) -> m_pCameraMgr (+0x124). If present, queries GetActiveCamera(-1) (vtable+0x90); if the active camera matches any of the 7 owned camera pointers, clears it via SetActiveCamera(0, 1) (vtable+0x8C) so the camera manager holds no dangling pointer.
 * - Deletes each non-null camera mode in order (+0x10, +0x14, +0x18, +0x28, +0x1C, +0x24, +0x20), asserting m_pOwner == this via CExoAssert::Fail (0x006531f0) at lines 0x24FB..0x2501 of ".\cplayercreature.cpp" before invoking its scalar deleting destructor and nulling the field.
 * - Finally deletes and nulls m_pCameraData (+0x2C) if non-null.
 * 
 * Compiler Codegen Notes:
 * - Caching CCameraManager* pCamMgr before the null check reproduces the exact ecx/eax/edx scratch register phase across GetActiveCamera, SetActiveCamera, and the first assert call with zero local stack frame and ebx hoisted to 0.
 */

struct CExoAssert {
    void Fail(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssert* m_pAssert;
};

extern CExoBase* g_pExoBase;

class CPlayerCameraController;

struct CCameraMode {
    virtual ~CCameraMode();
    unsigned char m_pad04[0x24];
    CPlayerCameraController* m_pOwner; // +0x28
};

struct CCameraData {
    ~CCameraData();
};

struct CCameraManager {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34();
    virtual void SetActiveCamera(CCameraMode* pCam, int bImmediate); // +0x8C
    virtual CCameraMode* GetActiveCamera(int nSlot);                 // +0x90
};

struct CWorld {
    unsigned char m_pad00[0x124];
    CCameraManager* m_pCameraMgr;
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CWorld* m_pWorld;
};

extern CAppManager* g_pAppManager;

class CPlayerCameraController {
public:
    unsigned char m_pad00[0x10];
    CCameraMode* m_pCamera0; // +0x10
    CCameraMode* m_pCamera1; // +0x14
    CCameraMode* m_pCamera2; // +0x18
    CCameraMode* m_pCamera3; // +0x1C
    CCameraMode* m_pCamera4; // +0x20
    CCameraMode* m_pCamera5; // +0x24
    CCameraMode* m_pCamera6; // +0x28
    CCameraData* m_pCameraData; // +0x2C

    void DestroyCameras();
};

void CPlayerCameraController::DestroyCameras() {
    if (g_pAppManager && g_pAppManager->m_pWorld) {
        CCameraManager* pCamMgr = g_pAppManager->m_pWorld->m_pCameraMgr;
        if (pCamMgr) {
            CCameraMode* pActive = pCamMgr->GetActiveCamera(-1);
            if (pActive == m_pCamera0 || pActive == m_pCamera1 || pActive == m_pCamera2 ||
                pActive == m_pCamera6 || pActive == m_pCamera3 || pActive == m_pCamera4 ||
                pActive == m_pCamera5)
            {
                g_pAppManager->m_pWorld->m_pCameraMgr->SetActiveCamera(0, 1);
            }
        }
    }

    if (m_pCamera0) {
        if (m_pCamera0->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x24fb, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera0;
        m_pCamera0 = 0;
    }
    if (m_pCamera1) {
        if (m_pCamera1->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x24fc, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera1;
        m_pCamera1 = 0;
    }
    if (m_pCamera2) {
        if (m_pCamera2->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x24fd, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera2;
        m_pCamera2 = 0;
    }
    if (m_pCamera6) {
        if (m_pCamera6->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x24fe, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera6;
        m_pCamera6 = 0;
    }
    if (m_pCamera3) {
        if (m_pCamera3->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x24ff, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera3;
        m_pCamera3 = 0;
    }
    if (m_pCamera5) {
        if (m_pCamera5->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x2500, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera5;
        m_pCamera5 = 0;
    }
    if (m_pCamera4) {
        if (m_pCamera4->m_pOwner != this) {
            g_pExoBase->m_pAssert->Fail(0x2501, ".\\cplayercreature.cpp", 0);
        }
        delete m_pCamera4;
        m_pCamera4 = 0;
    }
    if (m_pCameraData) {
        delete m_pCameraData;
        m_pCameraData = 0;
    }
}
