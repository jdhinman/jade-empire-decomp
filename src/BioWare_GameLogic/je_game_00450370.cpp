// Function: je_game_00450370
// Address:  0x00450370 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:35:03.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00450370
/*
 * Notes:
 * Role & Subsystem:
 * Camera-hook attachment lookup helper (`CGameVisualObject::GetCameraHookModel`) in the Aurora/Odyssey game logic subsystem (`BioWare_GameLogic.cpp`). Called from multiple camera and cutscene/dialog targeting routines (6 call sites including 0x00412F00, 0x00468820, 0x004E8D00, 0x004F4ED0) to resolve the scene object or transform target representing a character or prop's `"CAMERAHOOK"` attachment node.
 * 
 * Parameters & Key Struct Layout:
 * - this (ECX): visual object wrapper whose first field (`+0x00`, `CAuroraModelContainer* m_pModelContainer`) holds the primary model container interface.
 * - Virtual dispatch slots used:
 *   - `CAuroraModelContainer::GetModel(0xFF)` at vtable offset `+0x0C` (slot 3).
 *   - `CAuroraSceneModel::FindNodeByName("CAMERAHOOK")` at vtable offset `+0x188` (slot 98).
 *   - `CAuroraModelNode::GetAttachedObject()` at vtable offset `+0x1C` (slot 7).
 * 
 * Algorithm & Side Effects:
 * Retrieves the base scene model from `m_pModelContainer` using part index `0xFF`, then searches that model's node hierarchy for a node named `"CAMERAHOOK"`. If the hook node exists (non-null), returns the result of its virtual getter at vtable `+0x1C`; otherwise falls back to returning the base scene model pointer itself. Read-only query with no object mutations.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves the base model pointer across the `FindNodeByName` call in callee-saved `esi`, then applies indirect sibling tail-call optimization on the non-null branch (`pop esi; jmp DWORD PTR [edx+0x1C]`).
 */

#include "je_common.h"

class CAuroraSceneModel;

class CAuroraModelNode {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual CAuroraSceneModel* GetAttachedObject() = 0; // +0x1C
};

#define DECLARE_VSLOT_PAD10(p) \
    virtual void VPad_##p##_0() = 0; virtual void VPad_##p##_1() = 0; \
    virtual void VPad_##p##_2() = 0; virtual void VPad_##p##_3() = 0; \
    virtual void VPad_##p##_4() = 0; virtual void VPad_##p##_5() = 0; \
    virtual void VPad_##p##_6() = 0; virtual void VPad_##p##_7() = 0; \
    virtual void VPad_##p##_8() = 0; virtual void VPad_##p##_9() = 0;

class CAuroraSceneModel {
public:
    DECLARE_VSLOT_PAD10(0)
    DECLARE_VSLOT_PAD10(1)
    DECLARE_VSLOT_PAD10(2)
    DECLARE_VSLOT_PAD10(3)
    DECLARE_VSLOT_PAD10(4)
    DECLARE_VSLOT_PAD10(5)
    DECLARE_VSLOT_PAD10(6)
    DECLARE_VSLOT_PAD10(7)
    DECLARE_VSLOT_PAD10(8)
    virtual void VPad_9_0() = 0;
    virtual void VPad_9_1() = 0;
    virtual void VPad_9_2() = 0;
    virtual void VPad_9_3() = 0;
    virtual void VPad_9_4() = 0;
    virtual void VPad_9_5() = 0;
    virtual void VPad_9_6() = 0;
    virtual void VPad_9_7() = 0;
    virtual CAuroraModelNode* FindNodeByName(const char* pszNodeName) = 0; // +0x188 (slot 98)
};

#undef DECLARE_VSLOT_PAD10

class CAuroraModelContainer {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual CAuroraSceneModel* GetModel(unsigned int nPartIndex) = 0; // +0x0C
};

class CGameVisualObject {
public:
    CAuroraModelContainer* m_pModelContainer;

    CAuroraSceneModel* GetCameraHookModel();
};

CAuroraSceneModel* CGameVisualObject::GetCameraHookModel() {
    CAuroraSceneModel* pModel = m_pModelContainer->GetModel(0xFF);
    CAuroraModelNode* pCameraHook = pModel->FindNodeByName("CAMERAHOOK");
    if (pCameraHook != 0) {
        return pCameraHook->GetAttachedObject();
    }
    return pModel;
}
