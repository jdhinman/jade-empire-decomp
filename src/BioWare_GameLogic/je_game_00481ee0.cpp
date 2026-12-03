// Function: je_game_00481ee0
// Address:  0x00481ee0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:04:19.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481ee0
/*
 * Notes:
 * Purpose: Scripting VM command handler in BioWare_GameLogic.cpp (NWScript-derived virtual machine). It takes two standard VM handler stack arguments (commandId, numParams) cleaned up by the callee (stdcall, ret 0x8), pops an object ID from the VM stack, resolves the corresponding game object, queries an integer property if the object is a creature, and pushes the resulting integer (defaulting to 0) back onto the VM stack.
 * 
 * Struct & Vtable Offsets:
 * - Global singleton pointer g_pGameApp: offset +0x9c holds CVirtualMachine* (used for StackPopObject / je_crt_00694ca0 and StackPushInteger / je_crt_00694940), and offset +0xa0 holds CGameObjectTable* (used for GetObjectById / je_game_00461950).
 * - CGameObject vtable +0x18 (slot 6): AsCreature(), returning CCreature* or NULL; invoked twice without caching (once for the null check and once to retrieve the pointer).
 * - CCreature vtable +0x14c (slot 83): virtual int32_t property getter.
 * 
 * ABI & Codegen Rationale:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oy). The 8-byte local frame holds the popped objectId at [ESP0-8] and the by-value copy passed by address to GetObjectById at [ESP0-4].
 * - Loading g_pGameApp->m_pObjectTable into a local pointer inside GetGameObject(uint32_t) prevents MSVC from coalescing g_pGameApp into ecx, producing the exact mov eax, ds:<addr>; mov ecx, [eax+0xa0] sequence and matching register allocation across the subsequent vtable calls.
 * - The ternary return vm->StackPushInteger(result) ? 0 : -99 lowers cleanly to the branchless neg/sbb/and 0x63/add -99 sequence.
 * 
 * Edge Cases:
 * - Returns -100 (0xffffff9c) immediately if StackPopObject fails (VM stack underflow/type error).
 * - Pushes 0 if the object ID does not resolve to a valid CGameObject or if AsCreature() returns NULL.
 * - Returns -99 (0xffffff9d) if StackPushInteger fails, or 0 on success.
 */

#include "je_common.h"

struct VPad0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
};
struct VPad1 : VPad0 {
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
};
struct VPad2 : VPad1 {
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
};
struct VPad3 : VPad2 {
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
};
struct VPad4 : VPad3 {
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v4a(); virtual void v4b();
    virtual void v4c(); virtual void v4d(); virtual void v4e(); virtual void v4f();
};
struct CCreature : VPad4 {
    virtual void v50(); virtual void v51(); virtual void v52();
    virtual int32_t GetCreatureProperty();
};

struct CGameObject {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03(); virtual void v04(); virtual void v05();
    virtual CCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

struct CGameObjectTable {
    CGameObject* GetObjectById(const uint32_t* objectId);
};

struct CGameApp {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectTable* m_pObjectTable;
};

extern CGameApp* g_pGameApp;

static CGameObject* GetGameObject(uint32_t objectId) {
    CGameObjectTable* table = g_pGameApp->m_pObjectTable;
    return table->GetObjectById(&objectId);
}

int32_t __stdcall sub_00481ee0(int32_t commandId, int32_t numParams) {
    CVirtualMachine* vm = g_pGameApp->m_pVirtualMachine;
    uint32_t objectId;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    int32_t result = 0;
    CGameObject* obj = GetGameObject(objectId);
    if (obj != 0 && obj->AsCreature() != 0) {
        result = obj->AsCreature()->GetCreatureProperty();
    }
    return vm->StackPushInteger(result) ? 0 : -99;
}
