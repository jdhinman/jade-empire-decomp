// Function: je_game_004848e0
// Address:  0x004848e0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:56.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004848e0
/*
 * Notes:
 * Script VM command handler (BioWare_GameLogic.cpp, 140 bytes) using __thiscall with two unused stack arguments (commandId, numParams; ret 0x8) and a 12-byte local stack frame. Purpose: pops a target object ID (uint32_t initialized to 0xFFFFFFFF / OBJECT_INVALID at [esp+0x0]) via je_crt_00694ca0 and an integer argument (int32_t initialized to 0 at [esp+0x4]) via je_crt_006948f0. If either pop returns 0, it short-circuits to a shared error epilogue returning -100 (0xFFFFFF9C, VM stack underflow). Otherwise it copies objectId into a lookup slot at [esp+0x8], queries the object manager via je_game_004611b0, and when non-null calls je_crt_004be030(0x31, value, -1, 0x40000000) on the resolved GameObject (0x31 = 49 command/property ID; 0x40000000 = bit 30 flag or IEEE-754 2.0f), then returns 0. Struct layout: global GameApp* g_pGameApp has VirtualMachine* at offset +0x9c and ObjectManager* at offset +0xa0. Codegen rationale: inline GameApp::GetVM() and GameApp::GetObjectManager() accessors reproduce MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-) register allocation (eax/edx in prologue, ecx/edx in lookup), and an inlined by-value GetObjectById(uint32_t) wrapper generates the [esp+0x8] address-taken copy slot. Edge cases: null object lookups are ignored and still return 0; stack underflow on either pop returns -100 before touching the object manager.
 */

#include "je_common.h"

struct VirtualMachine {
    int32_t PopObject(uint32_t* outObjectId);
    int32_t PopInt(int32_t* outValue);
};

struct GameObject {
    void SetProperty(int32_t propId, int32_t value, int32_t flags, int32_t param);
};

struct ObjectManager {
    GameObject* FindObject(const uint32_t* objectId);
};

struct GameApp {
    uint8_t pad_00[0x9c];
    VirtualMachine* vm;
    ObjectManager* objectManager;
    VirtualMachine* GetVM() { return vm; }
    ObjectManager* GetObjectManager() { return objectManager; }
};

extern GameApp* g_pGameApp;

static GameObject* GetObjectById(uint32_t id) {
    return g_pGameApp->GetObjectManager()->FindObject(&id);
}

class ScriptCommands {
public:
    int32_t sub_004848e0(int32_t commandId, int32_t numParams);
};

int32_t ScriptCommands::sub_004848e0(int32_t commandId, int32_t numParams) {
    uint32_t objectId = 0xFFFFFFFFu;
    int32_t value = 0;
    if (!g_pGameApp->GetVM()->PopObject(&objectId) || !g_pGameApp->GetVM()->PopInt(&value)) {
        return -100;
    }
    GameObject* obj = GetObjectById(objectId);
    if (obj != 0) {
        obj->SetProperty(0x31, value, -1, 0x40000000);
    }
    return 0;
}
