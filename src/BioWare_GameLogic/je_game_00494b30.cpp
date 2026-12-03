// Function: je_game_00494b30
// Address:  0x00494b30 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:01:21.199Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494b30
/*
 * Notes:
 * Purpose: sub_00494b30 (je_game_00494b30) is a BioWare NWScript virtual machine command handler (__thiscall on CScriptCommands with two unused 32-bit stack arguments commandId and numParams, ret 0x8, 0xc-byte local frame) that toggles bit 0x20 on a game object's flags field from script.
 * 
 * Struct Offsets & Callees:
 * - Global CGameApp* singleton: +0x9c holds CVirtualMachine* m_vm and +0xa0 holds CObjectManager* m_objectManager.
 * - CVirtualMachine::StackPopObject (je_crt_00694ca0, __thiscall) pops a uint32_t object ID into [esp+0x4].
 * - CVirtualMachine::StackPopInteger (je_crt_006948f0, __thiscall) pops an int32_t boolean/integer flag into [esp+0xc].
 * - CObjectManager::FindObject (je_game_00461950, __thiscall) resolves the copied uint32_t lookupId at [esp+0x8] to a CGameObject*.
 * - CGameObject: vtable slot 31 (offset +0x7c) is a zero-arg virtual predicate returning a 32-bit truthy value (checked with test eax, eax); offset +0x4 is uint32_t m_flags, where bit 0x20 is set (|= 0x20) when flagValue != 0 and cleared (&= 0xffffffdf) when flagValue == 0.
 * 
 * ABI & Codegen Rationale:
 * - Caching CVirtualMachine* vm in a local keeps it live in esi across both pop calls without reloading the global pointer.
 * - Two separate early-return checks for StackPopObject and StackPopInteger keep the -100 (0xffffff9c) error epilogue inline at L17-L20 instead of sinking it to the tail.
 * - Copying objectId into lookupId and loading CObjectManager* mgr into a local before mgr->FindObject(&lookupId) matches MSVC .NET 2003's ecx/edx allocation and pre-push store scheduling at L21-L26.
 * - Branching on flagValue != 0 directly before return 0 lets MSVC tail-duplicate the short epilogue across both paths.
 * 
 * Edge Cases:
 * - If either VM stack pop fails (underflow or wrong type), the handler returns -100 (0xffffff9c) without modifying game state.
 * - If FindObject returns null or vfunc +0x7c returns 0 (ineligible object type), the command is a no-op and returns 0 (success), matching standard NWScript command behavior.
 */

#include "je_common.h"

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual int32_t IsFlagTarget() = 0;

    uint32_t m_flags;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPopInteger(int32_t* outValue);
};

struct CObjectManager {
    CGameObject* FindObject(const uint32_t* objectId);
};

struct CGameApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_vm;
    CObjectManager* m_objectManager;
};

extern CGameApp* g_gameApp;

struct CScriptCommands {
    int32_t sub_00494b30(int32_t commandId, int32_t numParams);
};

int32_t CScriptCommands::sub_00494b30(int32_t commandId, int32_t numParams) {
    (void)commandId;
    (void)numParams;

    CVirtualMachine* vm = g_gameApp->m_vm;
    int32_t flagValue;
    uint32_t lookupId;
    uint32_t objectId;

    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    if (!vm->StackPopInteger(&flagValue)) {
        return -100;
    }

    lookupId = objectId;
    CObjectManager* mgr = g_gameApp->m_objectManager;
    CGameObject* obj = mgr->FindObject(&lookupId);
    if (obj && obj->IsFlagTarget()) {
        if (flagValue != 0) {
            obj->m_flags |= 0x20;
        } else {
            obj->m_flags &= ~0x20u;
        }
    }
    return 0;
}
