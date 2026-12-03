// Function: je_game_00487390
// Address:  0x00487390 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:03.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487390
/*
 * Notes:
 * BioWare_GameLogic.cpp script virtual machine command handler (VA 0x00487390, 143 bytes, __thiscall with two unused int32_t parameters nCommandId and nParameters, ret 0x8). It queries an integer property from a creature object specified on the VM stack. Struct offsets: global manager pointer g_pAppManager stores VirtualMachine* at +0x9C (cached in edi across calls) and GameObjectArray* at +0xA0; GameObject vtable slot 6 (+0x18) casts/resolves the object to a CreatureObject* (called twice: once for the null check and once to read the field); CreatureObject stores the queried 32-bit integer field at +0x18C. Execution flow: pops an object ID via je_crt_00694ca0 (StackPopObject), returning VM error -100 (0xFFFFFF9C) on pop failure. Otherwise it copies the object ID to a local lookup key and calls je_game_004610b0 (GameObjectArray::GetGameObject), comparing the returned uint8_t status against global byte g_nObjectArraySuccess. If found and the vtable +0x18 creature cast is non-null, it reads [creature+0x18C]; invalid object IDs or non-creature objects gracefully fall through with the default result 0. Finally it pushes the integer via je_crt_00694940 (StackPushInteger) and returns 0 on success or -99 (0xFFFFFF9D) on push failure via MSVC 2003 branchless neg/sbb/and 0x63/add -99. ABI/codegen rationale: the 12-byte local frame holds pObject (-0x0C), oidObject (-0x08), and oidKey (-0x04); staging oidKey and pArray in locals before calling GetGameObject interleaves the g_pAppManager load with the oidKey store and places ecx=[eax+0xA0] ahead of the argument pushes, preserving edx/eax selection on the subsequent virtual calls.
 */

#include "je_common.h"

struct CreatureObject {
    uint8_t m_pad00[0x18c];
    int32_t m_nField18C;
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual CreatureObject *AsCreature();
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t *pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct GameObjectArray {
    uint8_t GetGameObject(const uint32_t *pOid, GameObject **ppObject);
};

struct AppManager {
    uint8_t m_pad00[0x9c];
    VirtualMachine *m_pVirtualMachine;
    GameObjectArray *m_pObjectArray;
};

extern AppManager *g_pAppManager;
extern uint8_t g_nObjectArraySuccess;

struct ScriptCommands {
    int32_t sub_00487390(int32_t nCommandId, int32_t nParameters);
};

int32_t ScriptCommands::sub_00487390(int32_t nCommandId, int32_t nParameters) {
    VirtualMachine *pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nResult = 0;
    uint32_t oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    uint32_t oidKey = oidObject;
    GameObject *pObject;
    GameObjectArray *pArray = g_pAppManager->m_pObjectArray;
    if (pArray->GetGameObject(&oidKey, &pObject) == g_nObjectArraySuccess) {
        if (pObject->AsCreature() != 0) {
            nResult = pObject->AsCreature()->m_nField18C;
        }
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
