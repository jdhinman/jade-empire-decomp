// Function: je_game_004820b0
// Address:  0x004820b0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:07:13.070Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004820b0
/*
 * Notes:
 * BioWare_GameLogic.cpp NWScript/Odyssey VM command handler (VA 0x004820B0, 139 bytes, 51 instructions, __stdcall / callee-cleanup ret 0x8 taking two unused 32-bit command dispatch arguments). Purpose: pops an object ID from the scripting virtual machine stack, resolves it to a game object, downcasts it to a creature interface via virtual slot +0x18, queries an integer creature property via virtual slot +0x150 (slot index 84), and pushes the resulting integer (defaulting to 0 if the object is missing or not a creature) back onto the VM stack. Key engine offsets: global engine singleton g_pGameEngine stores CVirtualMachine* at +0x9C and the CGameObjectArray/ObjectTable* at +0xA0. Direct callees are StackPopObject (0x00694CA0), ObjectTable::LookupObject (0x00461950), and StackPushInteger (0x00694940). ABI/codegen rationale: converting the popped uint32_t into a temporary const ObjectId& passed through an inline ObjectTable::GetById wrapper materializes the second 4-byte stack slot ([esp+0xC]/[esp+0x10]) before loading [eax+0xA0], preserving exact MSVC .NET 2003 register coloring (eax for g_pGameEngine, edx for the stack copy and address-of argument, and eax/edx across the repeated AsCreature() virtual calls). Edge cases: returns -100 (0xFFFFFF9C) on StackPopObject underflow without touching esi/edi; returns 0 on StackPushInteger success or -99 (0xFFFFFF9D) on stack overflow via branchless neg/sbb/and 0x63/add -99.
 */

#include "je_common.h"

struct Creature {
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual void vfn_05c();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual void vfn_0cc();
    virtual void vfn_0d0();
    virtual void vfn_0d4();
    virtual void vfn_0d8();
    virtual void vfn_0dc();
    virtual void vfn_0e0();
    virtual void vfn_0e4();
    virtual void vfn_0e8();
    virtual void vfn_0ec();
    virtual void vfn_0f0();
    virtual void vfn_0f4();
    virtual void vfn_0f8();
    virtual void vfn_0fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual int32_t GetCreatureStat();
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual Creature* AsCreature();
};

struct ObjectId {
    uint32_t value;
    ObjectId(uint32_t v) : value(v) {}
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* outId);
    int32_t StackPushInteger(int32_t value);
};

struct ObjectTable {
    GameObject* LookupObject(const ObjectId* objectId);
    GameObject* GetById(const ObjectId& id) { return LookupObject(&id); }
};

struct GameEngine {
    uint32_t m_pad[0x27];
    VirtualMachine* m_pVM;
    ObjectTable* m_pObjectTable;
};

extern GameEngine* g_pGameEngine;

int32_t __stdcall sub_004820b0(int32_t commandId, int32_t numParams) {
    VirtualMachine* vm = g_pGameEngine->m_pVM;
    uint32_t objectId;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    int32_t result = 0;
    GameObject* obj = g_pGameEngine->m_pObjectTable->GetById(objectId);
    if (obj != 0 && obj->AsCreature() != 0) {
        result = obj->AsCreature()->GetCreatureStat();
    }
    if (!vm->StackPushInteger(result)) {
        return -99;
    }
    return 0;
}
