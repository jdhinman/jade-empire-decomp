// Function: je_game_00483f30
// Address:  0x00483f30 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:39:23.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483f30
/*
 * Notes:
 * Function sub_00483f30 (je_game_00483f30, BioWare_GameLogic.cpp) is a BioWare NWScript virtual machine command handler (__thiscall on the script command dispatcher taking unused commandId and paramCount stack arguments with ret 0x8). It reads the global GameManager pointer to fetch VirtualMachine* at offset +0x9c and pops a 32-bit object handle via StackPopObject (je_crt_00694ca0). If popping fails, it immediately returns VM error code -100 (0xffffff9c). Otherwise, it copies the handle into a local lookupId slot, reloads GameManager to retrieve GameObjectArray* at offset +0xa0, and calls GetGameObject (je_game_004610b0) with &lookupId and &obj. When the returned 8-bit status matches the global success byte and obj is non-null, it invokes GameObject virtual method slot 10 (vtable offset +0x28, an object subtype cast/query) and converts the 32-bit return value to 0 or 1 via branchless neg/sbb/neg. Finally, it pushes the integer result with StackPushInteger (je_crt_00694940), returning 0 on success or -99 (0xffffff9d) on push failure via branchless neg/sbb/and 0x63/add -99. Codegen note: keeping lookupId, array, and status as explicit locals reproduces MSVC .NET 2003's 12-byte stack layout (objectId at -0xc, lookupId at -0x8, obj at -0x4), interleaving the GameManager reload in eax before argument pushes and selecting edx for the vtable dispatch load.
 */

#include "je_common.h"

class GameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void* AsTargetType();
};

class VirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

class GameObjectArray {
public:
    uint8_t GetGameObject(uint32_t* objectId, GameObject** outObject);
};

struct GameManager {
    uint8_t pad_00[0x9c];
    VirtualMachine* virtualMachine;
    GameObjectArray* objectArray;
};

extern GameManager* g_gameManager;
extern uint8_t g_objectLookupOk;

class ScriptCommands {
public:
    int32_t sub_00483f30(int32_t commandId, int32_t paramCount);
};

int32_t ScriptCommands::sub_00483f30(int32_t commandId, int32_t paramCount) {
    uint32_t objectId;
    VirtualMachine* vm = g_gameManager->virtualMachine;
    int32_t result = 0;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    uint32_t lookupId = objectId;
    GameObjectArray* array = g_gameManager->objectArray;
    GameObject* obj;
    uint8_t status = array->GetGameObject(&lookupId, &obj);
    if (status == g_objectLookupOk && obj != 0) {
        result = (obj->AsTargetType() != 0);
    }
    return vm->StackPushInteger(result) ? 0 : -99;
}
