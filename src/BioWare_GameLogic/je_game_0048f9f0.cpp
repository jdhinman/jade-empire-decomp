// Function: je_game_0048f9f0
// Address:  0x0048f9f0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:47.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f9f0
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_0048f9f0) that pops a target object ID (je_crt_00694ca0) and an integer parameter/index (je_crt_006948f0) from the script VM stack, resolves the object through the engine's object manager (je_game_004611b0), queries an integer property on that game object (je_crt_004c47d0), and pushes the integer result back onto the VM stack (je_crt_00694940).
 * 
 * Struct Offsets & Layout: Global engine pointer g_pGameEngine exposes CVirtualMachine* m_pVirtualMachine at offset +0x9c and CObjectManager* m_pObjectManager at offset +0xa0. The 12-byte local stack frame (sub esp, 0xc) holds uint32_t objId at -0xc, the compiler-materialized 4-byte CObjectId temporary at -0x8, and int32_t param at -0x4.
 * 
 * ABI & Codegen Rationale: Uses __stdcall with two unused 32-bit stack arguments (commandId, numParams) matching the BioWare VM command dispatch signature and emitting ret 0x8. Passing uint32_t objId to CObjectManager::GetGameObject(const CObjectId&) forces MSVC 7.1 to materialize a temporary CObjectId copy on the stack and pass its address. Placing both stack pops in a positive if (StackPopObject && StackPopInteger) guard positions the -100 (0xffffff9c, VM stack underflow) exit at the end of the function, while returning StackPushInteger(result) ? 0 : -99 lowers to the branchless neg/sbb/and 0x63/add -99 sequence.
 * 
 * Edge Cases: If either stack pop fails, the handler immediately returns -100 without querying the object manager or pushing a result. If m_pObjectManager is null or GetGameObject returns null for an invalid or destroyed object ID, result defaults to 0 and is still pushed onto the VM stack. If pushing the result overflows the VM stack, the function returns -99 (0xffffff9d); otherwise it returns 0.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

class CGameObject {
public:
    int32_t GetIntProperty(int32_t index);
};

class CObjectManager {
public:
    CGameObject* GetGameObject(const CObjectId& id);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushInteger(int32_t value);
};

struct CGameEngine {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
};

extern CGameEngine* g_pGameEngine;

int32_t __stdcall sub_0048f9f0(int32_t commandId, int32_t numParams) {
    CVirtualMachine* pVM = g_pGameEngine->m_pVirtualMachine;
    uint32_t objId;
    int32_t param;
    if (pVM->StackPopObject(&objId) && pVM->StackPopInteger(&param)) {
        int32_t result = 0;
        if (g_pGameEngine->m_pObjectManager != 0) {
            CGameObject* pObj = g_pGameEngine->m_pObjectManager->GetGameObject(objId);
            if (pObj != 0) {
                result = pObj->GetIntProperty(param);
            }
        }
        return pVM->StackPushInteger(result) ? 0 : -99;
    }
    return -100;
}
