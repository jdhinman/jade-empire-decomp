// Function: je_game_0048fce0
// Address:  0x0048fce0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:29.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fce0
/*
 * Notes:
 * BioWare_GameLogic.cpp NWScript virtual machine command handler (VA 0x0048FCE0, 140 bytes, 39 instructions, __thiscall with two unused 32-bit parameters commandId and numParams, ret 0x8). It allocates a 12-byte local frame (esp+0x00 = int32_t objectId initialized to -1/0xffffffff, esp+0x04 = int32_t param initialized to 0, esp+0x08 = temporary uint32_t lookup key). Through the global GameApp singleton pointer, it dereferences the script VM pointer at offset +0x9c and invokes StackPopObject (je_crt_00694ca0) followed by StackPopInt (je_crt_006948f0) in a combined logical-OR guard; if either pop fails (returns 0), both branches jump to the shared tail epilogue returning -100 (0xffffff9c, script stack underflow error). On success, it reads the object registry pointer at GameApp+0xa0 and calls FindObject (je_game_004611b0) with a const uint32_t& temporary initialized from objectId at [esp+0x8]. If the returned GameObject pointer is non-null, it invokes DispatchCommand (je_crt_004be030) with event/command code 0x58 (88), the popped integer parameter, -1 (0xffffffff), and 0x40000000 (flag bit 30 or float 2.0f). Edge cases: an invalid or missing object ID resolves to NULL and skips DispatchCommand while still returning 0 (success); stack underflow on either argument aborts before object lookup and returns -100. Codegen note: inlining GetApp(), GetVM(), and GetObjects() matches MSVC 2003 register allocation across all three global reloads (eax/edx for VM pops and ecx/edx for registry lookup), and binding int32_t objectId to const uint32_t& naturally produces the 4-byte temporary copy at [esp+0x8].
 */

#include "je_common.h"

struct GameObject {
    void DispatchCommand(int32_t eventId, int32_t value, int32_t targetId, int32_t flags);
};

struct ObjectRegistry {
    GameObject* FindObject(const uint32_t& objectId);
};

struct ScriptVM {
    int32_t StackPopObject(int32_t* pObjectId);
    int32_t StackPopInt(int32_t* pValue);
};

struct GameApp {
    uint8_t pad00[0x9c];
    ScriptVM* m_pScriptVM;
    ObjectRegistry* m_pObjects;

    ScriptVM* GetVM() { return m_pScriptVM; }
    ObjectRegistry* GetObjects() { return m_pObjects; }
};

extern GameApp* g_pGameApp;

static inline GameApp* GetApp() { return g_pGameApp; }

struct ScriptCommandHandler {
    int32_t sub_0048fce0(int32_t commandId, int32_t numParams);
};

int32_t ScriptCommandHandler::sub_0048fce0(int32_t commandId, int32_t numParams) {
    int32_t objectId = -1;
    int32_t param = 0;
    if (!GetApp()->GetVM()->StackPopObject(&objectId) ||
        !GetApp()->GetVM()->StackPopInt(&param)) {
        return -100;
    }
    GameObject* pObj = GetApp()->GetObjects()->FindObject(objectId);
    if (pObj != 0) {
        pObj->DispatchCommand(0x58, param, -1, 0x40000000);
    }
    return 0;
}
