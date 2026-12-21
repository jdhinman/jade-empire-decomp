// Function: je_game_00487d80
// Address:  0x00487d80 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:43:04.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487d80
/*
 * Notes:
 * Behavior: this is a script-VM opcode handler for Jade Empire's BioWare_GameLogic layer. It pops one integer from the virtual machine stack (object reached through the game app global at offset 0x9c), converts that value into an object id, and looks it up in the game object array at app offset 0xa0. When a live object is found, it invokes the object's virtual method at vtable slot +0x18 twice: the first call is a null test on the returned sub-object, and the second call is dereferenced to read an unsigned 16-bit field at offset 0x4f4. That field is then pushed back onto the VM stack as the opcode result. Return values follow the VM error convention: -100 (0xffffff9c) means the stack pop failed, -99 (0xffffff9d) means the stack push failed, and 0 means success. C++ reconstruction notes: the object at app+0x9c and app+0xa0 are separate thiscall targets; the global pointer itself is loaded via ds:<addr>; the double virtual call must be preserved verbatim because caching the pointer would remove the second call and break exact codegen. The uint16_t field type is required to emit movzx rather than a 32-bit load, and the final ternary return generates the neg/sbb/and/add idiom observed in the target.
 */

#include "je_common.h"

struct CGameObject {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual CGameObject* GetSub();   // vtable +0x18

    uint8_t m_pad04[0x4f0];
    uint16_t m_nField4F4;            // +0x4f4
};

struct CVirtualMachine {
    int Pop(int* pValue);
    int Push(int nValue);
};

struct CStorage {
    CGameObject* Lookup(int* pId);
};

struct CGameApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;  // +0x9c
    CStorage* m_pGameObjectArray;        // +0xa0
};

extern CGameApp* g_pAppManager;

int __stdcall sub_00487D80(int unused1, int unused2)
{
    int result = 0;
    CVirtualMachine* vm = g_pAppManager->m_pVirtualMachine;
    int value;
    if (!vm->Pop(&value))
        return -100;

    int id = value;
    CStorage* storage = g_pAppManager->m_pGameObjectArray;
    CGameObject* obj = storage->Lookup(&id);
    if (obj != 0) {
        if (obj->GetSub() != 0)
            result = obj->GetSub()->m_nField4F4;
    }
    return vm->Push(result) ? 0 : -99;
}
