// Function: je_game_0068e150
// Address:  0x0068e150 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:36.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e150
/*
 * Notes:
 * CMGEnemyTypeC::CMGEnemyTypeC (0x0068e150, 18 bytes) constructs a Flyer minigame enemy subtype instance by invoking the base CMGEnemyBase constructor (0x006866a0) and installing its derived vtable pointer (0x007148b4).
 * 
 * Parameters & Key Fields:
 * - this (CMGEnemyTypeC*): Derived minigame enemy object whose vtable pointer at offset +0x00 is updated to 0x007148b4 after base construction.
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

class CMGEnemyTypeC : public CMGEnemyBase {
public:
    CMGEnemyTypeC();
    virtual void Update();
};

CMGEnemyTypeC::CMGEnemyTypeC() : CMGEnemyBase() {
}
