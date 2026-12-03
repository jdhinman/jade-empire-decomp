// Function: je_game_00487610
// Address:  0x00487610 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:24:11.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487610
/*
 * Notes:
 * Purpose: BioWare NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_00487610 / je_game_00487610). It pops a 32-bit object ID from the scripting VM stack, resolves the corresponding GameObject pointer through the object manager, checks whether the object supports the target subtype via virtual downcast at vtable offset +0x7c (slot 31), reads an int32_t property at offset +0x0c of that subobject, and pushes the integer result (defaulting to 0) back onto the VM stack.
 * 
 * Struct Layouts & Offsets:
 * - Global singleton pointer g_pGameApp (ds:<addr>):
 *   * +0x9c: VirtualMachine* m_pVM (__thiscall helpers: StackPopObject at je_crt_00694ca0, StackPushInteger at je_crt_00694940)
 *   * +0xa0: ObjectManager* m_pObjectManager (__thiscall lookup: GetGameObject(const uint32_t*) at je_game_00461950)
 * - GameObject: vtable slot 31 (+0x7c) is a virtual downcaster returning SubObject* or NULL. As is idiomatic in BioWare's Aurora/Odyssey script handlers, AsSubObject() is invoked twice (once for the NULL guard and again to read m_nValue).
 * - SubObject: +0x0c holds the int32_t field returned to the script.
 * 
 * ABI & Codegen Notes:
 * - Uses callee-cleanup 2-parameter ABI (ret 0x8) with unused commandId and numParams stack arguments (matching NWScript command dispatch signature; ecx/this is unused because the handler reads the global app pointer).
 * - Stack frame is 0x8 bytes: objectId at -0x8 and lookupId at -0x4. Initializing result = 0 prior to StackPopObject places xor edi, edi in the prologue and preserves edi across calls. Separating lookupId = objectId and ObjectManager* mgr = g_pGameApp->m_pObjectManager reproduces MSVC .NET 2003's exact register selection (mov eax, ds:<addr>; mov [esp+0xc], edx; mov ecx, [eax+0xa0] before push esi) and causes the subsequent vtable calls to allocate eax then edx.
 * - The final ternary vm->StackPushInteger(result) ? 0 : -99 lowers to branchless neg eax / sbb eax, eax / and eax, 0x63 / add eax, 0xffffff9d.
 * 
 * Edge Cases & Return Codes:
 * - Returns -100 (0xffffff9c, VM stack underflow) immediately if StackPopObject fails.
 * - If GetGameObject returns NULL or AsSubObject() returns NULL, pushes 0 without raising a VM error.
 * - Returns 0 on success or -99 (0xffffff9d, VM stack overflow) if StackPushInteger fails.
 */

#include "je_common.h"

struct SubObject {
    uint8_t pad_00[0xc];
    int32_t m_nValue;
};

struct GameObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual SubObject* AsSubObject();
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* outId);
    int32_t StackPushInteger(int32_t value);
};

struct ObjectManager {
    GameObject* GetGameObject(const uint32_t* id);
};

struct GameApp {
    uint8_t pad_00[0x9c];
    VirtualMachine* m_pVM;
    ObjectManager* m_pObjectManager;
};

extern GameApp* g_pGameApp;

int32_t __stdcall sub_00487610(int32_t commandId, int32_t numParams) {
    VirtualMachine* vm = g_pGameApp->m_pVM;
    uint32_t objectId;
    uint32_t lookupId;
    int32_t result = 0;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    lookupId = objectId;
    ObjectManager* mgr = g_pGameApp->m_pObjectManager;
    GameObject* obj = mgr->GetGameObject(&lookupId);
    if (obj && obj->AsSubObject()) {
        result = obj->AsSubObject()->m_nValue;
    }
    return vm->StackPushInteger(result) ? 0 : -99;
}
