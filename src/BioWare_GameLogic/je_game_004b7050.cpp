// Function: je_game_004b7050
// Address:  0x004b7050 (1106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:12.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7050
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004B7050, 1106 bytes, 197 instructions, ret 0xc) that resolves the target world position (*outPos) and approach/interaction distance (*outDist) for an actor (ECX) targeting another game object by targetId. It looks up targetId via g_pAppManager->m_pObjectArray (+0xA0) using je_game_00461950 (taking a pointer to a local copy of targetId, which reuses the dead arg1 stack slot [esp+0x20]), initializes *outDist from virtual slot +0xDC (GetBaseRange, returning float in ST(0)), and returns 0 if the target pointer is null or fails its validity/in-area check (je_game_004d8180). Otherwise it extracts the target object type from bitfield [pTarget+0x08] via (m_nTypeFlags & g_nTypeMask) >> g_nTypeShift and dispatches through an 8-entry jump table covering enum values 2..9. The first case overrides *outDist to 0.6f, copies pTarget->GetPosition() (je_game_004123d0) into *outPos, and adds 0.9f to *outDist. The second case queries pTarget vtable slot +0x3C (GetModel) and searches for the nearest use/attach node from this->GetPosition() via je_anim_004a8a50; if found, it transforms the node using the model's position at +0x44 and orientation quaternion (16-byte hidden return value at [esp+0x0C] from je_anim_0045eb80) via je_render_004033a0, otherwise it falls back directly to model+0x44. The third case downcasts via vtable slot +0x24 (AsSubObject), checks je_anim_0045eb40 to either take its center position directly or compute the closest surface point via je_game_004b60b0 while adding 0.5f to *outDist. All other object types fall through to default and copy pTarget->GetPosition(), returning 1. Keeping each switch case's if/else before a per-case return 1 prevents MSVC 7.1 cross-jumping from merging case tails into the default block.
 */

#include "je_common.h"

struct Node {
    const Vector3 &TransformPos(Vector3 pos, Quaternion rot);
};

struct TargetModel {
    uint8_t m_pad[0x44];
    Vector3 m_vPos;

    Node *FindNode(Vector3 pos);
    Quaternion GetOrientation();
};

struct SubObject {
    const Vector3 &GetPosition();
    int32_t IsSimpleTarget();
    void GetClosestPoint(Vector3 fromPos, Vector3 *outPos);
};

struct ObjectId {
    uint32_t val;
    ObjectId(uint32_t v) : val(v) {}
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual SubObject *AsSubObject();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual TargetModel *GetModel();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual float GetBaseRange();

    uint32_t m_nField04;
    uint32_t m_nTypeFlags;

    int32_t IsValid();
    const Vector3 &GetPosition();

    int32_t sub_004b7050(uint32_t targetId, Vector3 *outPos, float *outDist);
};

struct ObjectArray {
    GameObject *GetObjectById(const uint32_t *id);
};

struct AppManager {
    uint8_t m_pad[0xa0];
    ObjectArray *m_pObjectArray;
};

extern AppManager *g_pAppManager;
extern uint32_t g_nTypeMask;
extern uint32_t g_nTypeShift;

int32_t GameObject::sub_004b7050(uint32_t targetId, Vector3 *outPos, float *outDist) {
    uint32_t id = targetId;
    ObjectArray *pArray = g_pAppManager->m_pObjectArray;
    GameObject *pTarget = pArray->GetObjectById(&id);

    *outDist = GetBaseRange();
    if (!pTarget || !pTarget->IsValid()) {
        return 0;
    }
    switch ((pTarget->m_nTypeFlags & g_nTypeMask) >> g_nTypeShift) {
    case 2:
    case 3:
        *outDist = 0.6f;
        *outPos = pTarget->GetPosition();
        *outDist += 0.9f;
        return 1;
    case 5:
    case 6: {
        Node *pNode = pTarget->GetModel()->FindNode(GetPosition());
        if (pNode) {
            TargetModel *pModel = pTarget->GetModel();
            *outPos = pNode->TransformPos(pModel->m_vPos, pTarget->GetModel()->GetOrientation());
        } else {
            *outPos = pTarget->GetModel()->m_vPos;
        }
        return 1;
    }
    case 9: {
        SubObject *pSub = pTarget->AsSubObject();
        if (pSub->IsSimpleTarget()) {
            *outPos = pSub->GetPosition();
        } else {
            pSub->GetClosestPoint(GetPosition(), outPos);
            *outDist += 0.5f;
        }
        return 1;
    }
    default:
        *outPos = pTarget->GetPosition();
        return 1;
    }
}
