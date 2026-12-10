// Function: je_game_00499290
// Address:  0x00499290 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:40:44.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499290
/*
 * Notes:
 * CScriptCommands::ExecuteCommandGetCameraHookHeight (BioWare_GameLogic.cpp, 0x00499290, 296 bytes) implements a scripting VM command that queries the vertical offset of an object's "camerahook" model attachment point relative to its transform base height and pushes the resulting Z coordinate onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CScriptCommands* command dispatcher; nCommandId and nNumArgs are unused (ret 0x08).
 * - CGameObject virtuals: GetTransform() at vtable +0x74 (returning CTransformComponent* with m_fBaseZ at +0x0C), GetVisual() at vtable +0xCC (returning CVisualComponent* with virtual GetModelNode(0xFF) at vtable +0x0C -> CModelHookNode* with virtual GetHookTransform("camerahook", &vPos, &qRot) at vtable +0xE4).
 * - CObjectArray: m_nActiveAreas (+0x1EC, uint32_t) checked > 0 before resolving CObjectId(oidTarget).
 * 
 * Algorithm & Side Effects:
 * Initializes vPos = (0, 0, 0) and qRot = (1, 0, 0, 0). Pops oidTarget from g_pAppManager->m_pVM via StackPopObject(&oidTarget), returning -100 on underflow. When m_nActiveAreas > 0 and GetCreatureById(CObjectId(oidTarget)) returns a valid object whose visual component provides model node 0xFF, invokes GetHookTransform("camerahook", &vPos, &qRot); if GetTransform() is non-null, subtracts m_fBaseZ from vPos.z. Pushes vPos.z via StackPushFloat and returns 0 on success or -99 on push failure.
 * 
 * Compiler Codegen Notes:
 * Initializing CQuaternion components in reverse order (z, y, x, w) inside the constructor body and accessing m_pObjectArray via inline CAppManager::GetObjectArray() produces the exact mov ecx, edx reuse and pre-push-esi CObjectId store across all 87 instructions.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() : x(0.0f), y(0.0f), z(0.0f) {}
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

class CModelHookNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {} virtual void V37() {}
    virtual void V38() {}
    virtual void GetHookTransform(const char* szHookName, CFloatVec3* pOutPos, CQuaternion* pOutRot) {}
};

class CVisualComponent {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {}
    virtual CModelHookNode* GetModelNode(int32_t nPartId) { return 0; }
};

class CTransformComponent {
public:
    uint8_t m_pad00[0x0C];
    float m_fBaseZ;
};

class CGameObject {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {}
    virtual CTransformComponent* GetTransform() { return 0; }
    virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {}
    virtual CVisualComponent* GetVisual() { return 0; }
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOutOid);
    int32_t StackPushFloat(float fVal);
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CObjectArray {
public:
    uint8_t m_pad00[0x1EC];
    uint32_t m_nActiveAreas;

    CGameObject* GetCreatureById(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVM;
    CObjectArray* m_pObjectArray;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    int32_t ExecuteCommandGetCameraHookHeight(int32_t nCommandId, int32_t nNumArgs);
};

int32_t CScriptCommands::ExecuteCommandGetCameraHookHeight(int32_t nCommandId, int32_t nNumArgs) {
    uint32_t oidTarget;
    CFloatVec3 vPos;
    CQuaternion qRot;

    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObj;
    if (g_pAppManager->GetObjectArray()->m_nActiveAreas > 0 &&
        (pObj = g_pAppManager->GetObjectArray()->GetCreatureById(CObjectId(oidTarget))) != 0) {
        if (pObj->GetVisual() && pObj->GetVisual()->GetModelNode(0xFF)) {
            pObj->GetVisual()->GetModelNode(0xFF)->GetHookTransform("camerahook", &vPos, &qRot);
            if (pObj->GetTransform()) {
                vPos.z -= pObj->GetTransform()->m_fBaseZ;
            }
        }
    }

    return pVM->StackPushFloat(vPos.z) ? 0 : -99;
}
