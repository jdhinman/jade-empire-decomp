// Function: je_game_00494c50
// Address:  0x00494c50 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:06.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494c50
/*
 * Notes:
 * Function sub_00494c50 (je_game_00494c50, BioWare_GameLogic.cpp) is a BioWare NWScript virtual-machine command handler using the standard __thiscall command dispatcher signature int32_t (int32_t commandId, int32_t numParams) with 8-byte callee stack cleanup (ret 0x8) and a 12-byte local frame (esp+0x4 = objectId, esp+0x8 = by-value lookup copy, esp+0xc = integer/scalar parameter). Through the global AppManager singleton pointer, it reads the VirtualMachine pointer at offset +0x9c and pops two arguments from the script stack via je_crt_00694ca0 (StackPopObject) and je_crt_006948f0 (StackPopInteger). If either stack pop returns 0, the handler aborts immediately with NWScript VM error code -100 (0xffffff9c). On success, it reads the ObjectArray pointer from AppManager offset +0xa0 and resolves the popped object ID via je_game_00461950 (taking a const reference/pointer to the 32-bit ID, materialized into the esp+0x8 slot by an inlined ResolveObject helper). If the returned GameObject pointer is non-null, the handler calls virtual slot 6 (vtable offset +0x18, an AsCreature-style dynamic downcast) to verify the target type; if non-null, it invokes vtable offset +0x18 a second time and passes the popped 32-bit parameter to je_crt_004b8e70 on the downcasted object. Edge cases: invalid/missing object IDs and non-matching object types silently no-op and return 0 (success), while VM stack underflow or type mismatch during popping returns -100 without touching game state. Separate if-return checks preserve the inline -100 epilogue before object lookup, and caching the ObjectArray pointer prior to the lookup call aligns MSVC .NET 2003 register allocation on ecx/edx.
 */

#include "je_common.h"

struct Creature {
    void SetValue(int32_t value);
};

struct GameObject {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual Creature* AsCreature() = 0;
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* outId);
    int32_t StackPopInteger(int32_t* outValue);
};

struct ObjectArray {
    GameObject* LookupById(const uint32_t& id);
};

struct AppManager {
    uint8_t pad_00[0x9c];
    VirtualMachine* vm;
    ObjectArray* objects;
};

extern AppManager* g_pAppManager;

static GameObject* ResolveObject(uint32_t id) {
    ObjectArray* objects = g_pAppManager->objects;
    return objects->LookupById(id);
}

struct VirtualMachineCommands {
    int32_t sub_00494c50(int32_t commandId, int32_t numParams);
};

int32_t VirtualMachineCommands::sub_00494c50(int32_t commandId, int32_t numParams) {
    (void)commandId;
    (void)numParams;
    int32_t param;
    uint32_t objectId;
    VirtualMachine* vm = g_pAppManager->vm;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    if (!vm->StackPopInteger(&param)) {
        return -100;
    }
    GameObject* obj = ResolveObject(objectId);
    if (obj && obj->AsCreature()) {
        obj->AsCreature()->SetValue(param);
    }
    return 0;
}
