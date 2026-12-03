// Function: je_game_004870e0
// Address:  0x004870e0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:32:03.576Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004870e0
/*
 * Notes:
 * Script VM command handler in BioWare_GameLogic.cpp (sub_004870e0 / je_game_004870e0) that queries an integer property from a creature object by object ID. Execution flow: (1) Loads the global engine singleton pointer (g_pEngine) and fetches the virtual machine pointer at offset +0x9c, then pops a 32-bit object ID from the VM stack via je_crt_00694ca0 (PopObject). On stack pop failure it immediately returns VM error -100 (0xffffff9c). (2) Copies the popped object ID into a local lookup key, reloads g_pEngine to obtain the object table pointer at offset +0xa0, and resolves the CGameObject* via je_game_00461950 (FindObject). (3) If the object exists and its virtual AsCreature() cast at vtable offset +0x18 (slot 6) returns non-null, invokes AsCreature() again and reads the 32-bit integer at creature offset +0x648; otherwise the result remains 0. (4) Pushes the integer result onto the VM stack via je_crt_00694940 (PushInt), returning 0 on success or -99 (0xffffff9d) on push failure via a branchless neg/sbb/and 0x63/add -99 sequence. ABI and codegen notes: Uses __stdcall with two unused 32-bit stack arguments (nCommandId, nParameters; ret 0x8) and an 8-byte local frame for the popped ID and lookup copy. Declaring nResult = 0 before PopObject places xor edi, edi in the prologue while MSVC 2003 shrink-wraps esi past the early return. Staging the lookup copy and CObjectTable* local before calling FindObject reproduces exact register allocation across both the lookup sequence and the two virtual calls. Edge cases: Invalid IDs or non-creature objects safely return 0 on the script stack without raising a VM error.
 */

#include "je_common.h"

struct CCreature {
    uint8_t m_pad0[0x648];
    int32_t m_nProperty;
};

struct CGameObject {
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual CCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t PopObject(uint32_t* pOutObjectId);
    int32_t PushInt(int32_t nValue);
};

struct CObjectTable {
    CGameObject* FindObject(const uint32_t& rObjectId);
};

struct CGameEngine {
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CObjectTable* m_pObjectTable;
};

extern CGameEngine* g_pEngine;

int32_t __stdcall sub_004870e0(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    uint32_t nObjectId;
    int32_t nResult = 0;

    if (!pVM->PopObject(&nObjectId)) {
        return -100;
    }

    uint32_t nLookupId = nObjectId;
    CObjectTable* pObjectTable = g_pEngine->m_pObjectTable;
    CGameObject* pObject = pObjectTable->FindObject(nLookupId);
    if (pObject != 0) {
        if (pObject->AsCreature() != 0) {
            nResult = pObject->AsCreature()->m_nProperty;
        }
    }

    return pVM->PushInt(nResult) ? 0 : -99;
}
