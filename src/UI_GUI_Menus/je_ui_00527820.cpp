// Function: je_ui_00527820
// Address:  0x00527820 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:36:42.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527820
/*
 * Notes:
 * CCharacterPreviewWidget::UpdateAndRender (UI_GUI_Menus.cpp, 0x00527820) advances the 3D character-preview widget's sub-controller, GUI clock, preview area positioning, actor animation, and Direct3D viewport render pass for a frame step of nDeltaMs.
 * 
 * Parameters (__thiscall, ret 0x4):
 * - this (ECX): CCharacterPreviewWidget storing viewport bounds m_nViewX/Y/W/H (+0x04..+0x10), m_subCtrl (+0x14), m_pActor (+0x5C), m_pScene (+0x60), m_pArea (+0x74), and m_vClearColor (+0x88).
 * - nDeltaMs (esp+0x4): elapsed frame delta passed to sub-controller update (0x0052B2A0), global GUI clock (g_pAppManager + 0xEBB0, 0x00474580), and actor animation.
 * 
 * Algorithm and side effects:
 * 1. Updates m_subCtrl and g_pAppManager->m_guiClock.
 * 2. If m_pArea is non-null, reads the scene camera position (m_pScene->GetCameraPos, vtable +0x28), snaps vPos.z to ground height via m_pArea->GetGroundHeight(vPos, 0, 0) (0x00467F20), and if the area room (+0x30) contains at least one model (0x005E7CF0) whose first model (0x005EB160) exposes a "playerhook" node (vtable +0x188), overrides vPos via GetWorldTransform(&vPos, &qRot) (vtable +0x0C). Then advances actor animation (vtable +0x30) and applies SetPosition(vPos) (vtable +0x40).
 * 3. If m_pArea is NULL, only advances actor animation.
 * 4. Opens the viewport (0x005DA590), runs BeginScene/m_pScene->Render()/EndScene (0x005DA940, vtable +0x08, 0x005DA9C0), and closes the viewport (0x005DA890).
 * 
 * Codegen notes:
 * Initializing CQuaternion components in z, y, x, w order inside the default constructor body reproduces the exact four stack stores ([esp+0x28], +0x24, +0x20, +0x1C) and achieves a 100% match across all 111 instructions.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion()
    {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

class CModelHookNode {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void GetWorldTransform(CVector3* pOutPos, CQuaternion* pOutRot); // +0x0C
};

class CSceneModel {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual void Unused66();
    virtual void Unused67();
    virtual void Unused68();
    virtual void Unused69();
    virtual void Unused70();
    virtual void Unused71();
    virtual void Unused72();
    virtual void Unused73();
    virtual void Unused74();
    virtual void Unused75();
    virtual void Unused76();
    virtual void Unused77();
    virtual void Unused78();
    virtual void Unused79();
    virtual void Unused80();
    virtual void Unused81();
    virtual void Unused82();
    virtual void Unused83();
    virtual void Unused84();
    virtual void Unused85();
    virtual void Unused86();
    virtual void Unused87();
    virtual void Unused88();
    virtual void Unused89();
    virtual void Unused90();
    virtual void Unused91();
    virtual void Unused92();
    virtual void Unused93();
    virtual void Unused94();
    virtual void Unused95();
    virtual void Unused96();
    virtual void Unused97();
    virtual CModelHookNode* FindNode(const char* szName); // +0x188 (slot 98)
};

class CPreviewRoom {
public:
    int GetModelCount();
    CSceneModel* GetModel(int nIndex);
};

class CPreviewArea {
public:
    uint32_t m_pad00[0x30 / 4];
    CPreviewRoom* m_pRoom; // 0x30

    float GetGroundHeight(CVector3 vPos, int nArg1, int nArg2);
};

class CPreviewScene {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Render();                      // +0x08
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void GetCameraPos(CVector3* pOut);  // +0x28
};

class CPreviewActor {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void UpdateAnimation(uint32_t nDeltaMs, int bFlag); // +0x30 (slot 12)
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void SetPosition(CVector3 vPos);                    // +0x40 (slot 16)
};

class CMenuSubController {
public:
    void Update(void* pOwner, uint32_t nDeltaMs);
};

class CAppGuiClock {
public:
    void Advance(uint32_t nDeltaMs);
};

class CAppManager {
public:
    uint32_t m_pad00[0xEBB0 / 4];
    CAppGuiClock m_guiClock; // 0xEBB0
};

extern CAppManager* g_pAppManager;

extern int __cdecl BeginViewportRender(int nX, int nY, int nW, int nH, CVector3* pClearColor, int bClearDepth, float fDepth);
extern bool __cdecl BeginSceneRender();
extern void __cdecl EndSceneRender();
extern void __cdecl EndViewportRender();

class CCharacterPreviewWidget {
public:
    uint32_t m_pad00;               // 0x00
    int m_nViewX;                   // 0x04
    int m_nViewY;                   // 0x08
    int m_nViewW;                   // 0x0C
    int m_nViewH;                   // 0x10
    CMenuSubController m_subCtrl;   // 0x14
    uint32_t m_pad18[(0x5C - 0x18) / 4];
    CPreviewActor* m_pActor;        // 0x5C
    CPreviewScene* m_pScene;        // 0x60
    uint32_t m_pad64[4];
    CPreviewArea* m_pArea;          // 0x74
    uint32_t m_pad78[4];
    CVector3 m_vClearColor;         // 0x88

    void UpdateAndRender(uint32_t nDeltaMs);
};

void CCharacterPreviewWidget::UpdateAndRender(uint32_t nDeltaMs)
{
    m_subCtrl.Update(this, nDeltaMs);
    g_pAppManager->m_guiClock.Advance(nDeltaMs);

    if (m_pArea != 0) {
        CVector3 vPos;
        m_pScene->GetCameraPos(&vPos);
        vPos.z = m_pArea->GetGroundHeight(vPos, 0, 0);
        if (m_pArea->m_pRoom->GetModelCount() > 0) {
            CSceneModel* pModel = m_pArea->m_pRoom->GetModel(0);
            if (pModel != 0) {
                CModelHookNode* pHook = pModel->FindNode("playerhook");
                if (pHook != 0) {
                    CQuaternion qRot;
                    pHook->GetWorldTransform(&vPos, &qRot);
                }
            }
        }
        m_pActor->UpdateAnimation(nDeltaMs, 1);
        m_pActor->SetPosition(vPos);
    } else {
        m_pActor->UpdateAnimation(nDeltaMs, 1);
    }

    if (BeginViewportRender(m_nViewX, m_nViewY, m_nViewW, m_nViewH, &m_vClearColor, 1, 1.0f)) {
        if (BeginSceneRender()) {
            m_pScene->Render();
            EndSceneRender();
        }
        EndViewportRender();
    }
}
