// Function: je_game_00482e90
// Address:  0x00482e90 (269 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:34:43.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482e90
/*
 * Notes:
 * BioWare_GameLogic.cpp — CVirtualMachineCommands::ExecuteCommandGetDistanceBetween(int32_t nCommandId, int32_t nParameters) (VA 0x00482e90, 269 bytes, 79 instructions). Implements the NWScript built-in `GetDistanceBetween(object oObjectA, object oObjectB)` command, popping two object IDs from the script virtual machine stack, resolving both game objects, computing the 3D Euclidean distance between their world positions if both are spatial objects, and pushing the resulting float onto the VM stack.
 * 
 * Calling convention & ABI: __thiscall with `this` (CVirtualMachineCommands*) in ECX, 2 unused stack parameters (`nCommandId`, `nParameters`) cleaned via `ret 0x8`, 0x24-byte local frame (`sub esp, 0x24`, saving `esi = g_pAppManager->m_pVirtualMachine`), returning `int32_t` VM status code in EAX (`0` on success, `-99` / `0xffffff9d` on push failure via branchless `neg/sbb/and/add`, `-100` / `0xffffff9c` on pop underflow).
 * 
 * Struct layouts & callees: `g_pAppManager` holds `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CObjectStorage* / CGameObjectArray* m_pGameObjectArray` at `+0xa0`. `CObjectId` is a 4-byte handle wrapper implicitly constructible from `uint32_t`. `CGameObject` exposes virtual `AsSpatialObject()` at vtable `+0x5c` (index 23) and `GetPosition()` (`0x004123d0`, returning `const Vector3*`). Callees: `CVirtualMachine::StackPopObject` (`0x00694ca0`), `CObjectStorage::GetGameObject(const CObjectId&, CGameObject**)` (`0x004610b0`, success byte compared against `g_nObjectArraySuccess`), `VectorSubtract` (`0x00402ce0`, `__cdecl`), `VectorLength` (`0x005c09a0`, `__cdecl` returning float on x87 `ST(0)`), and `CVirtualMachine::StackPushFloat` (`0x006949c0`).
 * 
 * Edge cases & invariants: Returns `-100` immediately if either `StackPopObject` fails; safely pushes `0.0f` if either object lookup fails or either object lacks a spatial interface (`AsSpatialObject() == NULL`).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: Using the authentic `CObjectId(uint32_t)` implicit conversion constructor for `GetGameObject(const CObjectId&, CGameObject**)` together with an inline `CAppManager::GetObjectStorage()` accessor breaks the VC7.1 list-scheduler tie at insns 19-21, interleaving `mov DWORD PTR [esp+0x14], eax` between `mov ecx, ds:<addr>` and `mov ecx, [ecx+0xa0]` for a 79/79 (100%) instruction match.
 */

#include "je_common.h"

struct CGameObject {
    virtual void VFunc0() = 0;
    virtual void VFunc1() = 0;
    virtual void VFunc2() = 0;
    virtual void VFunc3() = 0;
    virtual void VFunc4() = 0;
    virtual void VFunc5() = 0;
    virtual void VFunc6() = 0;
    virtual void VFunc7() = 0;
    virtual void VFunc8() = 0;
    virtual void VFunc9() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual CGameObject* AsSpatialObject() = 0;

    const Vector3* GetPosition() const;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushFloat(float fValue);
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t id) : m_nId(id) {}
};

struct CGameObjectArray {
    uint8_t GetGameObject(const CObjectId& oid, CGameObject** ppObject);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pGameObjectArray;
    inline CGameObjectArray* GetObjectStorage() { return m_pGameObjectArray; }
};

extern CAppManager* g_pAppManager;
extern uint8_t g_nObjectArraySuccess;

extern Vector3* VectorSubtract(Vector3* pOut, const Vector3* pA, const Vector3* pB);
extern float VectorLength(const Vector3* pV);

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandGetDistanceBetween(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetDistanceBetween(int32_t nCommandId, int32_t nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject1;
    uint32_t oidObject2;
    CGameObject* pObject1;
    CGameObject* pObject2;
    float fDistance = 0.0f;

    if (!pVM->StackPopObject(&oidObject1) || !pVM->StackPopObject(&oidObject2)) {
        return -100;
    }

    if (g_pAppManager->GetObjectStorage()->GetGameObject(oidObject1, &pObject1) == g_nObjectArraySuccess) {
        if (g_pAppManager->GetObjectStorage()->GetGameObject(oidObject2, &pObject2) == g_nObjectArraySuccess) {
            if (pObject1->AsSpatialObject() && pObject2->AsSpatialObject()) {
                Vector3 vDiff;
                fDistance = VectorLength(VectorSubtract(&vDiff, pObject1->GetPosition(), pObject2->GetPosition()));
            } else {
                fDistance = 0.0f;
            }
        }
    }

    return pVM->StackPushFloat(fDistance) ? 0 : -99;
}
