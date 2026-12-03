// Function: je_game_0048fa80
// Address:  0x0048fa80 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:06.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fa80
/*
 * Notes:
 * NWScript virtual machine command handler in Jade Empire (BioWare_GameLogic.cpp) that queries an integer property from a game object identified on the script stack. The function fetches the VM pointer at g_app + 0x9c (AppState::vm) and pops an object ID (je_crt_00694ca0, local slot at -0xc) followed by an integer parameter (je_crt_006948f0, local slot at -0x4). If either stack pop fails, it returns -100 (0xffffff9c, VM stack underflow) via the shared trailing epilogue. Otherwise, it initializes result = 0, checks g_app + 0xa0 (AppState::objMgr) for non-null, constructs a 4-byte ObjectId temporary (slot at -0x8) from the popped ID to pass by const reference to ObjectManager::FindObject (je_game_004611b0), and if a non-null GameObject* is returned, invokes GameObject::QueryValue(param) (je_crt_004c4b40). Finally, it pushes result via VirtualMachine::PushInt (je_crt_00694940) and returns 0 on success or -99 (0xffffff9d, VM stack overflow) on failure. Under MSVC 2003 /O2 /Oy, the ternary return lowers branchlessly via neg/sbb/and 0x63/add -99, push esi is shrink-wrapped past the pop checks, and the __stdcall two-argument signature emits ret 0x8 for the unused (cmdId, numParams) arguments. Edge cases: a null object manager or an unresolvable object ID safely defaults the pushed result to 0 without raising a VM error.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t value;
    ObjectId(uint32_t v) : value(v) {}
};

struct GameObject {
    int32_t QueryValue(int32_t index);
};

struct ObjectManager {
    GameObject* FindObject(const ObjectId& id);
};

struct VirtualMachine {
    int32_t PopObject(uint32_t* outId);
    int32_t PopInt(int32_t* outValue);
    int32_t PushInt(int32_t value);
};

struct AppState {
    uint8_t pad_00[0x9c];
    VirtualMachine* vm;
    ObjectManager* objMgr;
};

extern AppState* g_app;

int32_t __stdcall sub_0048fa80(int32_t cmdId, int32_t numParams) {
    VirtualMachine* vm = g_app->vm;
    uint32_t objId;
    int32_t param;
    if (vm->PopObject(&objId) && vm->PopInt(&param)) {
        int32_t result = 0;
        if (g_app->objMgr != 0) {
            GameObject* obj = g_app->objMgr->FindObject(ObjectId(objId));
            if (obj != 0) {
                result = obj->QueryValue(param);
            }
        }
        return vm->PushInt(result) ? 0 : -99;
    }
    return -100;
}
