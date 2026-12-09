// Function: je_ui_00528230
// Address:  0x00528230 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:19:34.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528230
/*
 * Notes:
 * CGuiSceneHelper::GetPlayerHookOrientation (0x00528230, 171 B, UI_GUI_Menus.cpp) retrieves the world-space orientation quaternion of the "playerhook" attachment node from the primary model in a GUI scene control (used to position and orient character preview models in menus).
 * 
 * Parameters and layout:
 * - Hidden sret pointer (arg0 at [esp+4]): destination CQuaternion* (16 B: w, x, y, z) returned by value.
 * - pSceneControl (arg1 at [esp+8]): CGuiSceneControl* whose m_pScene (CAuroraScene*) resides at offset +0x30.
 * - Callees: CAuroraScene::GetModelCount (0x005e7cf0), CAuroraScene::GetModel (0x005eb160), CAuroraModel::FindNode (vtable +0x188, slot 98), and CModelNode::GetWorldTransform (vtable +0x0c, slot 3).
 * 
 * Algorithm and edge cases:
 * - Initializes pModel = NULL; if m_pScene->GetModelCount() > 0, fetches pModel = m_pScene->GetModel(0).
 * - Default-constructs qOrientation to the identity quaternion (w=1.0f, x=0.0f, y=0.0f, z=0.0f).
 * - If pModel is non-null, queries pModel->FindNode("playerhook"). When found, constructs a zeroed local CVector vPosition (0, 0, 0) and invokes pHookNode->GetWorldTransform(&vPosition, &qOrientation), discarding vPosition and returning qOrientation by value.
 * - If the scene has no models or lacks a "playerhook" node, safely returns the identity quaternion.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) allocates a 0x1c-byte frame (CVector at +0x00, CQuaternion at +0x0c), reuses zeroed esi as the constant 0 argument to GetModel(0), interleaves the reverse-order quaternion stores (z, y, x, w) with the null test on pModel, schedules the two output pointer pushes before zeroing vPosition, and copies the 4-dword quaternion into the hidden sret buffer with ret 0x8.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CModelNode {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetWorldTransform(CVector* pPosition, CQuaternion* pOrientation);
};

struct CAuroraModel {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97();
    virtual CModelNode* FindNode(const char* szNodeName);
};

struct CAuroraScene {
    int GetModelCount();
    CAuroraModel* GetModel(int nIndex);
};

struct CGuiSceneControl {
    uint8_t m_pad00[0x30];
    CAuroraScene* m_pScene; // +0x30
};

struct CGuiSceneHelper {
    CQuaternion GetPlayerHookOrientation(CGuiSceneControl* pSceneControl);
};

CQuaternion CGuiSceneHelper::GetPlayerHookOrientation(CGuiSceneControl* pSceneControl) {
    CAuroraModel* pModel = 0;
    if (pSceneControl->m_pScene->GetModelCount() > 0) {
        pModel = pSceneControl->m_pScene->GetModel(0);
    }

    CQuaternion qOrientation;
    if (pModel != 0) {
        CModelNode* pHookNode = pModel->FindNode("playerhook");
        if (pHookNode != 0) {
            CVector vPosition;
            pHookNode->GetWorldTransform(&vPosition, &qOrientation);
        }
    }

    return qOrientation;
}
