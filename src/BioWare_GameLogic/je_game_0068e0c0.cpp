// Function: je_game_0068e0c0
// Address:  0x0068e0c0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:34.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e0c0
/*
 * Notes:
 * CMGEnemyTypeA::CMGEnemyTypeA (0x0068e0c0, 18 bytes) constructs a Flyer minigame enemy subtype instance by invoking the base CMGEnemyBase constructor (0x006866a0) and installing its derived vtable pointer (0x00714824).
 * 
 * Parameters & Key Fields:
 * - this (CMGEnemyTypeA*): Derived minigame enemy object whose vtable pointer at offset +0x00 is updated to 0x00714824 after base construction.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in esi, invokes CMGEnemyBase::CMGEnemyBase() (0x006866a0), writes the derived vtable pointer to [esi], and returns this in eax.
 * 
 * Compiler & Codegen Notes:
 * - Standard MSVC 7.1 single-inheritance derived default constructor (7 instructions, zero local stack frame, esi preserved).
 */

#include "je_common.h"

class CMGEnemyBase {
public:
    CMGEnemyBase();
    virtual void Update();
};

class CMGEnemyTypeA : public CMGEnemyBase {
public:
    CMGEnemyTypeA();
    virtual void Update();
};

CMGEnemyTypeA::CMGEnemyTypeA() : CMGEnemyBase() {
}
