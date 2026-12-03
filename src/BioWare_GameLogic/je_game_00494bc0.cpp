// Function: je_game_00494bc0
// Address:  0x00494bc0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:39.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494bc0
/*
 * Notes:
 * sub_00494bc0 (je_game_00494bc0) is a BioWare NWScript virtual machine command handler in BioWare_GameLogic.cpp using the standard __thiscall command signature int32_t (int32_t commandId, int32_t paramCount) with ret 0x8 and an unused this pointer. Purpose: pops a target object ID via CVirtualMachine::StackPopObject (je_crt_00694ca0) and a 32-bit value via CVirtualMachine::StackPopInteger (je_crt_006948f0), looks up the CGameObject in the global object array (je_game_00461950), verifies the object implements the target subtype via virtual downcast at vtable offset +0x18 (slot 6), and invokes the subtype setter method (je_crt_004b8dd0) with the popped value. Struct offsets: global pointer g_pGameApp holds CVirtualMachine* m_pVirtualMachine at +0x9c and CGameObjectArray* m_pObjectArray at +0xa0; CGameObject exposes AsGameTarget() at vtable +0x18. ABI and codegen notes: writing two separate if (!pop) return -100 checks causes MSVC .NET 2003 (/O2 /Ob2 /Oy) to tail-merge the -100 (0xFFFFFF9C) error epilogue inline right after the second pop check instead of sinking it to the function tail. Copying objectId into a local tempId and caching g_pGameApp->m_pObjectArray before calling LookupObject(&tempId) reproduces the exact 12-byte stack layout (objectId at esp+0x4, tempId at esp+0x8, value at esp+0xc), stores [esp+0x8] prior to push edx, and keeps g_pGameApp/m_pObjectArray in ecx. Invoking obj->AsGameTarget() in both the null check and dispatch reproduces the double virtual call at [vtable+0x18]. Edge cases: returns -100 on either VM stack pop failure; safely no-ops and returns 0 when the object ID does not resolve or fails the subtype check.
 */

#include "je_common.h"

class CGameTarget {
public:
    void ApplyValue(int32_t value);
};

class CGameObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual CGameTarget* AsGameTarget();
};

class CGameObjectArray {
public:
    CGameObject* LookupObject(const uint32_t* objectId);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPopInteger(int32_t* outValue);
};

class CGameApp {
public:
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CGameApp* g_pGameApp;

class CVirtualMachineCommands {
public:
    int32_t sub_00494bc0(int32_t commandId, int32_t paramCount);
};

int32_t CVirtualMachineCommands::sub_00494bc0(int32_t commandId, int32_t paramCount) {
    uint32_t objectId;
    int32_t value;
    CVirtualMachine* vm = g_pGameApp->m_pVirtualMachine;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    if (!vm->StackPopInteger(&value)) {
        return -100;
    }
    uint32_t tempId = objectId;
    CGameObjectArray* arr = g_pGameApp->m_pObjectArray;
    CGameObject* obj = arr->LookupObject(&tempId);
    if (obj && obj->AsGameTarget()) {
        obj->AsGameTarget()->ApplyValue(value);
    }
    return 0;
}
