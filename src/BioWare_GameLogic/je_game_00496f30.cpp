// Function: je_game_00496f30
// Address:  0x00496f30 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:49.665Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496f30
/*
 * Notes:
 * sub_00496f30 (je_game_00496f30, 134 bytes, BioWare_GameLogic.cpp) is a BioWare Odyssey/Aurora NWScript virtual machine command handler (__thiscall member function taking two unused 32-bit stack arguments, commandId and numParams, with ret 0x8 callee cleanup and a 12-byte local frame).
 * 
 * Behavior & Data Flow:
 * 1. Loads the global application/engine manager pointer and reads m_pVirtualMachine at offset +0x9c.
 * 2. Pops a 32-bit script object ID (je_crt_00694ca0, StackPopObject) into [esp+0x4] and a 32-bit integer parameter (je_crt_006948f0, StackPopInteger) into [esp+0xc]. Each pop is guarded by its own early return of -100 (0xffffff9c, VM stack underflow error), which causes MSVC 2003 to emit the -100 epilogue inline at L17-L20 and branch over it on success.
 * 3. Reloads the global engine manager pointer, fetches m_pObjectManager at offset +0xa0 via an inline GetObjectManager() accessor, and calls GetGameObject (je_game_00461950) with a const reference to a 4-byte CObjectId temporary constructed from objectId at [esp+0x8]. Using the inline accessor + converting CObjectId temporary reproduces the exact register allocation (ecx for manager chain, edx for &temp) and store ordering before push.
 * 4. If the returned CGameObject* is non-null, calls virtual method index 31 (vtable offset +0x7c, AsCreature-style dynamic downcast). If non-null, invokes the same vtable +0x7c accessor a second time as the receiver of the creature setter (je_crt_00479aa0) with the popped integer argument.
 * 5. Always returns 0 on normal completion, silently ignoring invalid/missing object IDs or non-creature objects (edge cases return 0 without raising a VM error).
 */

#include "je_common.h"

class CGameCreature {
public:
    void ApplyIntParam(int32_t value);
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual CGameCreature* AsCreature();
};

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

class CObjectManager {
public:
    CGameObject* GetGameObject(const CObjectId& objectId);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t sub_00496f30(int32_t commandId, int32_t numParams);
};

int32_t CVirtualMachineCommands::sub_00496f30(int32_t commandId, int32_t numParams) {
    int32_t value;
    uint32_t objectId;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&objectId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&value)) {
        return -100;
    }
    CGameObject* pObj = g_pAppManager->GetObjectManager()->GetGameObject(objectId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        pObj->AsCreature()->ApplyIntParam(value);
    }
    return 0;
}
