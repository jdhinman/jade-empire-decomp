// Function: je_game_00490cc0
// Address:  0x00490cc0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:07:55.876Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490cc0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandRandom (0x00490CC0, 111 bytes, BioWare_GameLogic.cpp) implements the NWScript Random(int nMaxInteger) virtual machine command.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachineCmdImplementer*): NWScript command dispatcher instance.
 * - nCommandId (int), nParameters (int): standard VM command signature (unused by body; stack cleaned via ret 0x8).
 * - Global g_pAppManager (0x0076C924): provides m_pVirtualMachine (+0x9C) with StackPopInteger (0x006948F0) and StackPushInteger.
 * - Global g_pExoBase (0x0076C588): stores the 32-bit LCG PRNG seed m_nRandSeed at offset +0x24.
 * 
 * Algorithm & Side Effects:
 * The command pops the upper bound nMax from the NWScript VM stack; on pop failure it immediately returns -100 (0xFFFFFF9C, VM stack underflow error). To prevent division by zero, if nMax == 0 it clamps nMax to 1. It then advances the inline CExoBase::Rand() linear congruential generator (seed = seed * 0x015A4E35 + 1), extracts the 15-bit output ((seed >> 16) & 0x7FFF), computes nRoll = randVal % nMax, and pushes nRoll onto the VM stack. Returns 0 on push success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Modding & Codegen Notes:
 * This is the canonical script RNG entrypoint for Jade Empire; hooking CExoBase::m_nRandSeed (+0x24) or this handler allows deterministic speedrun/TAS seeding or custom RNG distribution. Holding the updated LCG seed in a local before shifting right by 16 prevents MSVC 7.1 from reloading WORD PTR [eax+2] from memory and reproduces the exact shr eax, 0x10 instruction.
 */

#include "je_common.h"

class CExoBase {
public:
    unsigned char m_pad00[0x24];
    uint32_t m_nRandSeed;

    int Rand() {
        uint32_t nSeed = m_nRandSeed * 0x015A4E35 + 1;
        m_nRandSeed = nSeed;
        return (int)((nSeed >> 16) & 0x7FFF);
    }
};

extern CExoBase* g_pExoBase;

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandRandom(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandRandom(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nMax;
    if (!pVM->StackPopInteger(&nMax)) {
        return -100;
    }
    if (nMax == 0) {
        nMax = 1;
    }
    int nRoll = g_pExoBase->Rand() % nMax;
    return pVM->StackPushInteger(nRoll) ? 0 : -99;
}
