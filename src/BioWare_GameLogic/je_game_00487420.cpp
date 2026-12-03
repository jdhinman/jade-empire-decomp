// Function: je_game_00487420
// Address:  0x00487420 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:28:09.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487420
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops an object ID from the script VM stack, resolves the corresponding CGameObject through the global object array, validates the object via virtual method slot 31 (vtable offset +0x7c), checks flag bit 0x20 at CGameObject+0x4, and pushes a boolean integer result (1 if all checks pass, 0 otherwise) back onto the VM stack.
 * 
 * Struct & Vtable Offsets:
 * - Global CAppManager* g_pAppManager: +0x9c = CVirtualMachine* m_pVirtualMachine; +0xa0 = CGameObjectArray* m_pObjectArray.
 * - CGameObject: +0x00 = vtable pointer (slot 31 at +0x7c is a 32-bit predicate/cast check returning non-zero when the object supports this query); +0x04 = m_flags bitfield (tested against mask 0x20 via test BYTE PTR [esi+0x4], 0x20).
 * 
 * ABI, Return Codes & Codegen Rationale:
 * - Callee-cleanup __stdcall taking two unused NWScript command dispatch parameters (commandId, numParams), emitting ret 0x8 with an 8-byte local stack frame (objId at -0x8 and CObjectId key at -0x4).
 * - Returns standard BioWare VM status codes: -100 (0xffffff9c) if StackPopObject (je_crt_00694ca0) fails, -99 (0xffffff9d) if StackPushInteger (je_crt_00694940) fails, and 0 on success. MSVC 2003 lowers the final push-status check into the branchless neg/sbb/and 0x63/add -99 sequence.
 * - Initializing result = 0 before StackPopObject forces ebx to be saved in the prologue and zeroed before the first call; constructing CObjectId key(objId) before calling the inline CGameObjectArray::GetGameObject wrapper (forwarding &key to je_game_00461950) preserves the exact memory-aliasing schedule so mov DWORD PTR [esp+0xc], edx precedes mov ecx, DWORD PTR [eax+0xa0] while keeping eax for the global reload and vtable fetch, and delaying push esi past the early return.
 * 
 * Edge Cases:
 * - Invalid/unknown object IDs (Lookup returning NULL), objects failing the vtable +0x7c check, or objects with bit 0x20 cleared all push 0 and return 0 (VM success) rather than failing the script command.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t id;
    CObjectId(uint32_t v) : id(v) {}
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual int32_t IsValidTarget();

    uint32_t m_flags;
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjId);
    int32_t StackPushInteger(int32_t value);
};

class CGameObjectArray {
public:
    CGameObject* Lookup(const CObjectId* objIdPtr);
    CGameObject* GetGameObject(const CObjectId& key) {
        return Lookup(&key);
    }
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_00487420(int32_t commandId, int32_t numParams) {
    CVirtualMachine* vm = g_pAppManager->m_pVirtualMachine;
    uint32_t objId;
    int32_t result = 0;
    if (!vm->StackPopObject(&objId)) {
        return -100;
    }
    CObjectId key(objId);
    CGameObject* obj = g_pAppManager->m_pObjectArray->GetGameObject(key);
    if (obj != 0 && obj->IsValidTarget() != 0 && (obj->m_flags & 0x20) != 0) {
        result = 1;
    }
    if (!vm->StackPushInteger(result)) {
        return -99;
    }
    return 0;
}
