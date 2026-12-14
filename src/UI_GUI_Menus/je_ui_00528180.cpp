// Function: je_ui_00528180
// Address:  0x00528180 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:26.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528180
/*
 * Notes:
 * CGuiScenePanel::GetPlayerHookPosition (0x00528180, 164 B) locates the `"playerhook"` attachment node on a UI scene's primary model and returns its world position as a `Vector3`.
 * 
 * Subsystem & Role:
 * Part of the Aurora UI 3D preview / character-stage panel (`CGuiScenePanel`). Queries the first model in `pModel->m_pModels` (`+0x30`), searches its node hierarchy for `"playerhook"`, and extracts its world-space position into a returned `Vector3` (defaulting to `(0, 0, 0)` if absent).
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused).
 * - Hidden sret pointer (`[esp+0x28]`): destination `Vector3*` for the by-value return.
 * - `pModel` (`[esp+0x2c]`): `CScenePanelModel*` with `m_pModels` at `+0x30`.
 * - `CModelRoot::FindChildNode("playerhook")` (vtable `+0x188`), `CHookNode::GetWorldTransform(Vector3*, Quaternion*)` (vtable `+0x0c`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `pModel->m_pModels->GetCount() > 0`; if so, retrieves `pRoot = GetAt(0)`.
 * 2. Zero-initializes `vPos = (0, 0, 0)`.
 * 3. If `pRoot != 0` and `pHook = pRoot->FindChildNode("playerhook")` is non-null, initializes an identity quaternion `(1, 0, 0, 0)` and calls `pHook->GetWorldTransform(&vPos, &qRot)`.
 * 4. Copies `vPos` into the caller's sret buffer and returns via `ret 0x8`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates 28 bytes (`sub esp, 0x1c`) for `vPos` (12 B) and `qRot` (16 B), stores `(0,0,0,1)` directly as integer bit patterns (`0` and `0x3f800000`), and returns the sret pointer in `eax`.
 */

struct Vector3 {
    float x, y, z;
};

struct Quaternion {
    float w, x, y, z;
};

class CHookNode {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02();
    virtual void GetWorldTransform(Vector3* pPos, Quaternion* pRot);
};

class CModelRoot {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69(); virtual void VFunc70(); virtual void VFunc71();
    virtual void VFunc72(); virtual void VFunc73(); virtual void VFunc74(); virtual void VFunc75();
    virtual void VFunc76(); virtual void VFunc77(); virtual void VFunc78(); virtual void VFunc79();
    virtual void VFunc80(); virtual void VFunc81(); virtual void VFunc82(); virtual void VFunc83();
    virtual void VFunc84(); virtual void VFunc85(); virtual void VFunc86(); virtual void VFunc87();
    virtual void VFunc88(); virtual void VFunc89(); virtual void VFunc90(); virtual void VFunc91();
    virtual void VFunc92(); virtual void VFunc93(); virtual void VFunc94(); virtual void VFunc95();
    virtual void VFunc96(); virtual void VFunc97();
    virtual CHookNode* FindChildNode(const char* szName);
};

struct CModelList {
    int GetCount();
    CModelRoot* GetAt(int nIndex);
};

struct CScenePanelModel {
    unsigned char m_pad00[0x30];
    CModelList* m_pModels;
};

class CGuiScenePanel {
public:
    Vector3 GetPlayerHookPosition(CScenePanelModel* pModel);
};

Vector3 CGuiScenePanel::GetPlayerHookPosition(CScenePanelModel* pModel) {
    CModelRoot* pRoot = 0;
    if (pModel->m_pModels->GetCount() > 0) {
        pRoot = pModel->m_pModels->GetAt(0);
    }

    Vector3 vPos;
    vPos.x = 0.0f;
    vPos.y = 0.0f;
    vPos.z = 0.0f;

    if (pRoot != 0) {
        CHookNode* pHook = pRoot->FindChildNode("playerhook");
        if (pHook != 0) {
            Quaternion qRot;
            qRot.z = 0.0f;
            qRot.y = 0.0f;
            qRot.x = 0.0f;
            qRot.w = 1.0f;
            pHook->GetWorldTransform(&vPos, &qRot);
        }
    }

    return vPos;
}
