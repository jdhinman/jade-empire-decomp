// Function: je_anim_0056d7e0
// Address:  0x0056d7e0 (359 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:19:25.859Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056d7e0
/*
 * Notes:
 * Loads and positions a 3D preview model inside a UI model-view panel (CPanelModelView::LoadModel, originally in cpanelmodelview.cpp around line 283).
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CPanelModelView.
 *   - Offset 0x016c: CSceneView* m_pSceneView (viewport scene manager; m_pCamera at offset 0x60).
 *   - Offset 0x0ff0: CSceneModel* m_pModel (created preview model instance).
 *   - Offset 0x0ff4: CRoom* m_pRoom (camera room containing CRoomCameraParams* at offset 0x19c).
 * - `sModelName` ([esp+0x34], 12-byte by-value CModelNameString, callee-cleaned via `ret 0xc`): resource/model name destroyed on function exit under a single-state SEH unwind frame.
 * 
 * Algorithm & Side Effects:
 * 1. Queries m_pSceneView->FindCameraRoom() and stores the result in m_pRoom. If NULL, reports an assertion/art error ("No room with valid camera params (Bad Art)") via g_pAppManager->m_pAssertHandler.
 * 2. Evaluates a camera reference position into local CVector vCameraPos: if m_pRoom and m_pRoom->m_pCameraParams are non-null, queries the room's camera controller at global ratio g_fCameraHeightRatio (0.75f); otherwise falls back to m_pCamera->GetDefaultPosition() (vtable offset 0x28, returning CVector by value).
 * 3. Activates the scene view (SetActive(0, 1)) and instantiates the model via CreateModel(&sModelName, -1), storing it in m_pModel.
 * 4. Computes vModelPos (zero-initialized via CVector default constructor; populated via GetRoomModelPosition(m_pRoom) when m_pRoom is non-null) and places the model via virtual SetPosition(vModelPos) (vtable offset 0xa4, returning CVector by value into a reused stack temporary).
 * 
 * Compiler Codegen:
 * Using a default-constructing CVector (zeroing x/y/z) and a local CCameraController* pointer reproduces the exact MSVC 7.1 register allocation, instruction scheduling, and 0x18-byte local stack frame (two CVector slots, reused for by-value CVector return temporaries).
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CModelNameString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
    ~CModelNameString();
};

class CAssertHandler {
public:
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

class CAppManager {
public:
    unsigned char m_pad0[0x8];
    CAssertHandler* m_pAssertHandler;
};

extern CAppManager* g_pAppManager;
extern float g_fCameraHeightRatio;

class CCameraController {
public:
    void GetPositionAtTime(int nIndex, float fRatio, CVector* pOut);
};

class CRoomCameraParams {
public:
    CCameraController* m_pController;
};

class CRoom {
public:
    unsigned char m_pad0[0x19c];
    CRoomCameraParams* m_pCameraParams;
};

class CSceneCamera {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual CVector GetDefaultPosition(); // 0x28
};

class CSceneModel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual CVector SetPosition(CVector vPos); // 0xa4
};

class CSceneView {
public:
    unsigned char m_pad0[0x60];
    CSceneCamera* m_pCamera; // 0x60

    CRoom* FindCameraRoom();
    void SetActive(int nFlag, int nEnable);
    CSceneModel* CreateModel(CModelNameString* pName, int nFlags);
    CVector GetRoomModelPosition(CRoom* pRoom);
};

class CPanelModelView {
public:
    unsigned char m_pad0[0x16c];
    CSceneView* m_pSceneView;   // 0x16c
    unsigned char m_pad170[0xe80];
    CSceneModel* m_pModel;      // 0xff0
    CRoom* m_pRoom;             // 0xff4

    void LoadModel(CModelNameString sModelName);
};

void CPanelModelView::LoadModel(CModelNameString sModelName) {
    CSceneView* pScene = m_pSceneView;
    m_pRoom = pScene->FindCameraRoom();
    if (m_pRoom == 0) {
        g_pAppManager->m_pAssertHandler->LogError(0x11b, ".\\cpanelmodelview.cpp", "No room with valid camera params (Bad Art)");
    }

    CSceneCamera* pCamera = pScene->m_pCamera;
    CVector vCameraPos;

    if (m_pRoom != 0 && m_pRoom->m_pCameraParams != 0) {
        CCameraController* pCtrl = m_pRoom->m_pCameraParams->m_pController;
        pCtrl->GetPositionAtTime(0, g_fCameraHeightRatio, &vCameraPos);
    } else {
        vCameraPos = pCamera->GetDefaultPosition();
    }

    pScene->SetActive(0, 1);
    m_pModel = pScene->CreateModel(&sModelName, -1);

    CVector vModelPos;

    if (m_pRoom != 0) {
        vModelPos = pScene->GetRoomModelPosition(m_pRoom);
    }

    m_pModel->SetPosition(vModelPos);
}
