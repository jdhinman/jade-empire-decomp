// Function: je_game_0049bcd0
// Address:  0x0049bcd0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:30.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bcd0
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in Jade Empire (BioWare_GameLogic.cpp, sub_0049bcd0) that updates a creature boolean state flag from script. It pops two arguments from the NWScript VM stack: a target object ID (via VirtualMachine::StackPopObject, je_crt_00694ca0) and an integer value (via VirtualMachine::StackPopInteger, je_crt_006948f0), then resolves the object in the global object array (je_game_00461950), verifies it is a creature via virtual downcast, and writes a normalized 0/1 32-bit flag to the creature.
 * 
 * Struct offsets & virtual calls:
 * - Global engine singleton pointer g_pGameEngine:
 *   - +0x9c: VirtualMachine* m_pVirtualMachine (NWScript VM instance).
 *   - +0xa0: ObjectArray* m_pObjectArray (active game object lookup table).
 * - GameObject vtable:
 *   - +0x18 (vtable slot 6): CreatureObject* AsCreature(), called twice (once for null/type guard, once to obtain the creature pointer for the write).
 * - CreatureObject:
 *   - +0x7d4: int32_t m_bFlag (32-bit boolean field set to 1 when nValue != 0, otherwise 0).
 * 
 * ABI & codegen rationale:
 * - Signature is a __thiscall member of VirtualMachineCommands taking two unused int32_t parameters (nCommandId, nParameters), matching ret 0x8 callee cleanup and standard NWScript command dispatch.
 * - Stack frame is 0xc bytes holding oidTarget ([esp+0x4]), oidLookup ([esp+0x8]), and nValue ([esp+0xc]); ebx is lazily saved/restored only around the normalized boolean write.
 * - Separate if (!StackPop...) return -100 checks cause MSVC 2003 (/O2 /Oy) to emit the tail-merged -100 (0xffffff9c) return block inline at L17-L20 rather than at the end of the function.
 * - Constructing ObjectId(oidTarget) into a local temporary before loading g_pGameEngine->m_pObjectArray produces the exact L21-L27 register assignment (eax for oidTarget, ecx for g_pGameEngine/m_pObjectArray, edx for &oidLookup) and schedules mov [esp+0x8], eax and mov ecx, [ecx+0xa0] ahead of push edx.
 * 
 * Edge cases:
 * - If either VM stack pop fails, the handler returns -100 (VM stack underflow/error code) without modifying game state.
 * - If the object ID does not resolve to a live GameObject or if AsCreature() returns nullptr (non-creature object), the command silently succeeds and returns 0.
 * - Any non-zero integer script argument is normalized to 1 via setne before storing to offset 0x7d4.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t id;
    ObjectId(uint32_t v) : id(v) {}
};

struct CreatureObject {
    uint8_t pad_000[0x7d4];
    int32_t m_bFlag;
};

struct GameObject {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4() = 0;
    virtual void vfn5() = 0;
    virtual CreatureObject* AsCreature() = 0;
};

struct ObjectArray {
    GameObject* LookupObject(const ObjectId& rObjectId);
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

struct GameEngine {
    uint8_t pad_00[0x9c];
    VirtualMachine* m_pVirtualMachine;
    ObjectArray* m_pObjectArray;
};

extern GameEngine* g_pGameEngine;

struct VirtualMachineCommands {
    int32_t sub_0049bcd0(int32_t nCommandId, int32_t nParameters);
};

int32_t VirtualMachineCommands::sub_0049bcd0(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget;
    int32_t nValue;
    VirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    ObjectId oidLookup(oidTarget);
    ObjectArray* pObjectArray = g_pGameEngine->m_pObjectArray;
    GameObject* pObject = pObjectArray->LookupObject(oidLookup);
    if (pObject && pObject->AsCreature()) {
        pObject->AsCreature()->m_bFlag = (nValue != 0);
    }
    return 0;
}
