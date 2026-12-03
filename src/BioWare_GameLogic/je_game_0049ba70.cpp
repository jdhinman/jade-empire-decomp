// Function: je_game_0049ba70
// Address:  0x0049ba70 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:21:42.613Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049ba70
/*
 * Notes:
 * Purpose: Script VM command dispatcher method (BioWare_GameLogic.cpp, CScriptCommands::sub_0049ba70) implementing a two-argument NWScript command taking an object handle and an integer value. Calling convention & signature: __thiscall member function taking two 32-bit stack parameters (commandId, numParams; callee-cleaned via ret 0x8), returning int32_t status code (0 on success, -100 / 0xFFFFFF9C on VM stack underflow/type-pop failure). Local frame (0x0C bytes): [esp+0x00] = objectId (uint32_t, initialized to OBJECT_INVALID = 0xFFFFFFFF), [esp+0x04] = value (int32_t, initialized to 0), [esp+0x08] = lookupId copy passed by reference to the object-manager lookup routine. Struct offsets on global app manager (g_pAppManager): +0x9C = CVirtualMachine* (m_pVirtualMachine), exposing StackPopObject(uint32_t&) [je_crt_00694ca0] and StackPopInteger(int32_t&) [je_crt_006948f0]; +0xA0 = CObjectManager* (m_pObjectManager), exposing FindObject(uint32_t&) [je_game_004611b0] returning CGameObject*. If the object lookup returns non-null, it invokes CGameObject::SetProperty(int32_t) [je_crt_004cd940] with the popped integer. Edge cases: invalid or non-existent object IDs silently no-op and still return 0 (success) as long as both VM stack pops succeed; failing either pop immediately aborts and returns -100 without touching the object manager. Codegen rationale: inline singleton/field getters (GetAppManager()->GetVM() / GetObjectManager()) combined with the positive && condition and explicit lookupId copy cause MSVC .NET 2003 (/O2 /Ob2 /Oy) to emit the exact register allocation and epilogue layout.
 */

#include "je_common.h"

class CGameObject {
public:
    void SetProperty(int32_t value);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t& outObjectId);
    int32_t StackPopInteger(int32_t& outValue);
};

class CObjectManager {
public:
    CGameObject* FindObject(uint32_t& objectId);
};

class CAppManager {
public:
    uint8_t m_pad[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CAppManager* g_pAppManager;
inline CAppManager* GetAppManager() { return g_pAppManager; }

class CScriptCommands {
public:
    int32_t sub_0049ba70(int32_t commandId, int32_t numParams);
};

int32_t CScriptCommands::sub_0049ba70(int32_t commandId, int32_t numParams) {
    uint32_t objectId = 0xFFFFFFFFu;
    int32_t value = 0;
    if (GetAppManager()->GetVM()->StackPopObject(objectId) &&
        GetAppManager()->GetVM()->StackPopInteger(value)) {
        uint32_t lookupId = objectId;
        CGameObject* object = GetAppManager()->GetObjectManager()->FindObject(lookupId);
        if (object != 0) {
            object->SetProperty(value);
        }
        return 0;
    }
    return -100;
}
