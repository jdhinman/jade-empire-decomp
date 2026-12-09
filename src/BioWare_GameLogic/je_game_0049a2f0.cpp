// Function: je_game_0049a2f0
// Address:  0x0049a2f0 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:14:29.041Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a2f0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetOrientation (VA 0x0049a2f0, BioWare_GameLogic.cpp) implements a scripting command that pops a target object ID and a 3D orientation vector from the NWScript virtual machine stack and updates the facing direction of either a creature or a generic world object.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands instance (unused in body).
 * - nCommandId ([esp+4]), nParameters ([esp+8]): standard VM command dispatch arguments.
 * - g_oidInvalid (0x006e832c): uint32_t sentinel OBJECT_INVALID (0xFFFFFFFF).
 * - g_pAppManager (0x0076c924): +0x9C CVirtualMachine*, +0xA0 CObjectArray*.
 * - CObjectArray +0x1EC (uint32_t m_nObjectCount): checked > 0 before calling LookupObject (0x00461950).
 * - CGameObject vtable: +0x18 AsCreature() (type check for CSWSCreature), +0x74 AsObject() (downcast to CSWSObject).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes oidTarget = g_oidInvalid and vOrientation = (0.0f, 0.0f, 0.0f) in the 16-byte stack frame.
 * 2. Pops oidTarget via CVirtualMachine::StackPopObject (0x00694ca0) and vOrientation via StackPopVector (0x006949f0); returns -100 (0xFFFFFF9C) on stack underflow.
 * 3. Resolves pObj via inline CObjectArray::GetGameObject(oidTarget). If non-null:
 *    - If pObj->AsCreature() is non-null, calls CSWSCreature::SetOrientation(vOrientation, 1, 0, 360.0f) (0x004bf770, immediate turn at 360 deg/s) and returns 0.
 *    - Otherwise, if pObj->AsObject() is non-null, invokes pObj->AsObject()->SetOrientation(&vOrientation) (0x00418670).
 * 4. Returns 0 on completion or when object lookup yields null.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /G7) passes the 12-byte Vector3 by value via sub esp, 0xC; mov ecx, esp with three dword stores, duplicates the xor eax, eax; pop esi; add esp, 0x10; ret 8 epilogue for the creature fast path, and evaluates &vOrientation before the second vtable+0x74 call.
 */

#include "je_common.h"

class CSWSObject {
public:
    void SetOrientation(const Vector3* pOrientation);
};

class CSWSCreature;

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CSWSCreature* AsCreature();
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
    virtual CSWSObject* AsObject();
};

class CSWSCreature : public CGameObject {
public:
    void SetOrientation(Vector3 vOrientation, int32_t bImmediate, int32_t bUpdateModel, float fTurnSpeed);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPopVector(Vector3* pVector);
};

class CObjectArray {
public:
    uint8_t m_pad00[0x1EC];
    uint32_t m_nObjectCount;

    CGameObject* LookupObject(const uint32_t* pOid);

    CGameObject* GetGameObject(const uint32_t& oid) {
        if (m_nObjectCount > 0) {
            return LookupObject(&oid);
        }
        return 0;
    }
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;
extern uint32_t g_oidInvalid;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetOrientation(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetOrientation(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget = g_oidInvalid;
    Vector3 vOrientation;
    vOrientation.x = 0.0f;
    vOrientation.y = 0.0f;
    vOrientation.z = 0.0f;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopVector(&vOrientation)) {
        return -100;
    }

    CGameObject* pObj = g_pAppManager->m_pObjectArray->GetGameObject(oidTarget);
    if (pObj) {
        if (pObj->AsCreature()) {
            ((CSWSCreature*)pObj)->SetOrientation(vOrientation, 1, 0, 360.0f);
            return 0;
        }
        if (pObj->AsObject()) {
            pObj->AsObject()->SetOrientation(&vOrientation);
        }
    }

    return 0;
}
