// Function: je_game_0049af40
// Address:  0x0049af40 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:12.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049af40
/*
 * Notes:
 * BioWare_GameLogic.cpp NWScript virtual machine command handler (VA 0x0049AF40, 135 bytes, __thiscall with two unused 32-bit stack arguments, ret 0x8, 8-byte local stack frame). It pops a 32-bit object ID (default-initialized to 0xFFFFFFFF / OBJECT_INVALID) from the scripting VM stack via g_pGameEngine->GetVM()->StackPopObject(&nObjectId) (global engine pointer offset +0x9C, callee 0x00694CA0). On pop success, it looks up the game object through g_pGameEngine->GetObjectMgr()->GetObjectById(nObjectId) (engine offset +0xA0, callee 0x004611B0), passing a temporary ObjectHandle wrapper constructed on the stack ([esp+0xC]) by const reference; if the returned GameObject pointer is non-null, it queries its sub-component at GameObject+0x550 via GetComponent()->QueryValue(0) (callee 0x004FC770) to populate the integer result (default 0). If StackPopObject fails, it records error code -100 (0xFFFFFF9C, VM stack underflow) without aborting the push. Finally, it pushes the integer result onto the VM stack via StackPushInteger (callee 0x00694940), returning -99 (0xFFFFFF9D, VM stack overflow) on push failure or the accumulated status code (0 or -100) on success. Codegen note: the inline getters GetVM(), GetObjectMgr(), and GetComponent() are required under MSVC .NET 2003 /O2 /Ob2 to reproduce the exact eax/ecx/edx allocation and the mov eax, [eax+0x550]; push esi; mov ecx, eax call sequence.
 */

#include "je_common.h"

struct ObjectHandle {
    uint32_t m_nId;
    ObjectHandle(uint32_t id) : m_nId(id) {}
};

struct ScriptSubComponent {
    int32_t QueryValue(int32_t flag);
};

struct GameObject {
    uint8_t m_pad00[0x550];
    ScriptSubComponent *m_pComponent;
    ScriptSubComponent *GetComponent() { return m_pComponent; }
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t *outObjectId);
    int32_t StackPushInteger(int32_t value);
};

struct ObjectManager {
    GameObject *GetObjectById(const ObjectHandle &handle);
};

struct GameEngine {
    uint8_t m_pad00[0x9c];
    VirtualMachine *m_pVM;
    ObjectManager *m_pObjectMgr;
    VirtualMachine *GetVM() { return m_pVM; }
    ObjectManager *GetObjectMgr() { return m_pObjectMgr; }
};

extern GameEngine *g_pGameEngine;

struct ScriptCommandHandler {
    int32_t sub_0049af40(int32_t nCommandId, int32_t nParameters);
};

int32_t ScriptCommandHandler::sub_0049af40(int32_t nCommandId, int32_t nParameters) {
    uint32_t nObjectId = 0xFFFFFFFF;
    int32_t nError = 0;
    int32_t nResult = 0;
    if (g_pGameEngine->GetVM()->StackPopObject(&nObjectId)) {
        GameObject *pObj = g_pGameEngine->GetObjectMgr()->GetObjectById(nObjectId);
        if (pObj != 0) {
            nResult = pObj->GetComponent()->QueryValue(0);
        }
    } else {
        nError = -100;
    }
    if (!g_pGameEngine->GetVM()->StackPushInteger(nResult)) {
        return -99;
    }
    return nError;
}
