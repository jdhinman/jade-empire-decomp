// Function: je_ui_00586820
// Address:  0x00586820 (814 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:00:02.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586820
/*
 * Notes:
 * CPanelTargetMarker::UpdateMarker (VA 0x00586820, 814 bytes, UI_GUI_Menus.cpp) updates an animated HUD marker/transition panel that animates toward the screen-space projection of the player creature's head position.
 * 
 * Parameters and Key Offsets:
 * - `this` (`CPanelTargetMarker*`): `m_pParent` (`CGuiParent*`) at `+0x28`, `m_fField74` (timer/duration float set to `0.5f`) at `+0x74`, embedded `CGuiAnim m_anim` at `+0x80`.
 * - `rect1` (`CGuiRect`, 16 bytes by value): final panel position rectangle passed to `SetPosition` (`0x51bc70`).
 * - `rect2` (`CGuiRect`, 16 bytes by value): starting animation rectangle passed to `m_anim.StartMove` (`0x52a300`).
 * - Global `g_pApp` (`0x76c924`) -> `m_pObjectMgr` (`+0xa0`) -> `m_pCamera` (`+0x124`); player `CCreature` has `m_vPosition` at `+0x44` and `m_pModel` at `+0x524`.
 * 
 * Algorithm and Side Effects:
 * 1. Fetches the player creature (`0x424700`), copies `m_vPosition`, and adds `m_pModel->GetHeight()` (`0x4503a0`) to `vPos.z`.
 * 2. Checks whether `vPos` lies in front of the active camera by testing `(vPos - pCam->GetPosition()).Dot(pCam->GetLookDir()) >= 0.0f`.
 * 3. Retrieves the player's `CArea` (vtable `+0xcc`), its `CSceneNode` (`GetSceneNode(0xff)` at `+0x0c`), and `CScene` (`GetScene()` at `+0x180`).
 * 4. Constructs a stack `CRaycastResult rayHit(1, 0)` (size `0xac`, SEH-guarded) and casts a line-of-sight ray from camera position to `vPos` (`CScene::Raycast` at `+0x34`). If unobstructed (`== 0`), sets `bVisible = 1`.
 * 5. When visible, projects `vPos` via `CCamera::Project(vPos, 1)` (`+0x30`), converts normalized coordinates into 640x480 GUI space centered on a 100x100 target box (`(x*640 - 50, y*480 - 50, 100, 100)`), starts a 0.5s move animation and two fade animations (`0x52a640`), sets `m_fField74 = 0.5f`, applies `SetPosition(&rect1)`, and returns.
 * 6. If behind the camera, occluded, or missing area/scene pointers, hides panel ID `0x58` via `m_pParent->GetGuiManager()->HidePanel(0x58)` (`0x5613a0`).
 * 
 * Compiler Details:
 * - Returning `CVector` by value from `CCamera` virtual methods, using inline `CAppGlobal::GetObjectMgr()`, in-place `vPos.x *= 640.0f; vPos.y *= 480.0f;` before truncating `vPos.x - 50.0f`, and `__forceinline ~CRaycastResult()` reproduce the exact `0xf4` stack frame, x87 scheduling, and SEH unwind state transitions.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float Dot(const CVector& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CRefNode {
public:
    void Unlink(void** ppSlot);
};

class CRefTarget {
public:
    int m_nPad00;
    CRefNode m_refNode;
};

class CRaycastResult {
public:
    int m_nPad00[19];
    void* m_pData;
    int m_nPad50[11];
    CRefTarget* m_pObj;
    int m_nPad80[11];

    CRaycastResult(int bArg1, int bArg2);

    __forceinline ~CRaycastResult() {
        if (m_pObj != 0) {
            void* pSlot = &m_pObj;
            m_pObj->m_refNode.Unlink(&pSlot);
        }
        if (m_pData != 0) {
            operator delete(m_pData);
        }
    }
};

class CCamera {
public:
    virtual ~CCamera();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CVector GetPosition();
    virtual void VFunc2C();
    virtual CVector Project(CVector vWorld, int bFlag);
    virtual CVector GetLookDir();
};

class CScene {
public:
    virtual ~CScene();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual int Raycast(CVector vStart, CVector vEnd, int nFlags, CRaycastResult* pResult);
};

class CSceneNode {
public:
    virtual ~CSceneNode();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual CScene* GetScene();
};

class CArea {
public:
    virtual ~CArea();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CSceneNode* GetSceneNode(int nMask);
};

class CCreatureModel {
public:
    float GetHeight();
};

class CCreature {
public:
    virtual ~CCreature();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CArea* GetArea();

    int m_nPad04[16];
    CVector m_vPosition;
    int m_nPad50[309];
    CCreatureModel* m_pModel;
};

class CObjectManager {
public:
    int m_nPad00[73];
    CCamera* m_pCamera;

    CCreature* GetPlayerCreature();
};

class CAppGlobal {
public:
    int m_nPad00[40];
    CObjectManager* m_pObjectMgr;

    CObjectManager* GetObjectMgr() { return m_pObjectMgr; }
};

extern CAppGlobal* g_pApp;

class CGuiManager {
public:
    void HidePanel(int nPanelId);
};

class CGuiParent {
public:
    virtual CGuiManager* GetGuiManager();
};

class CGuiAnim {
public:
    void StartMove(const CGuiRect* pStart, const CGuiRect* pEnd, float fDuration, int nArg4, int nArg5);
    void StartFade(float fStart, float fEnd, float fStep, float fDuration, float fDelay, int nMode);
};

class CPanelTargetMarker {
public:
    int m_nPad00[10];
    CGuiParent* m_pParent;
    int m_nPad2C[18];
    float m_fField74;
    int m_nPad78[2];
    CGuiAnim m_anim;

    void SetPosition(const CGuiRect* pRect);
    void UpdateMarker(CGuiRect rect1, CGuiRect rect2);
};

void CPanelTargetMarker::UpdateMarker(CGuiRect rect1, CGuiRect rect2) {
    int bVisible = 0;

    CCreature* pPlayer = g_pApp->GetObjectMgr()->GetPlayerCreature();
    CVector vPos = pPlayer->m_vPosition;
    vPos.z += pPlayer->m_pModel->GetHeight();

    CVector vCamDir = g_pApp->GetObjectMgr()->m_pCamera->GetLookDir();
    if ((vPos - g_pApp->GetObjectMgr()->m_pCamera->GetPosition()).Dot(vCamDir) >= 0.0f) {
        CArea* pArea = pPlayer->GetArea();
        if (pArea != 0) {
            CSceneNode* pNode = pArea->GetSceneNode(0xff);
            if (pNode != 0) {
                CScene* pScene = pNode->GetScene();
                if (pScene != 0) {
                    {
                        CRaycastResult rayHit(1, 0);
                        if (pScene->Raycast(g_pApp->GetObjectMgr()->m_pCamera->GetPosition(), vPos, 0, &rayHit) == 0) {
                            bVisible = 1;
                        }
                    }

                    if (bVisible != 0) {
                        vPos = g_pApp->GetObjectMgr()->m_pCamera->Project(vPos, 1);
                        vPos.x *= 640.0f;
                        vPos.y *= 480.0f;

                        CGuiRect rectTarget;
                        rectTarget.m_nLeft = (int)(vPos.x - 50.0f);
                        rectTarget.m_nTop = (int)(vPos.y - 50.0f);
                        rectTarget.m_nWidth = 100;
                        rectTarget.m_nHeight = 100;

                        m_anim.StartMove(&rect2, &rectTarget, 0.5f, 0, 0);
                        m_anim.StartFade(0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0);
                        m_anim.StartFade(0.5f, 0.1f, 0.05f, 0.3f, 0.2f, 1);

                        m_fField74 = 0.5f;
                        SetPosition(&rect1);
                        return;
                    }
                }
            }
        }
    }

    m_pParent->GetGuiManager()->HidePanel(0x58);
}
