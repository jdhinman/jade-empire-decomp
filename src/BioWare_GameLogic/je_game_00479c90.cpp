// Function: je_game_00479c90
// Address:  0x00479c90 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:34.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479c90
/*
 * Notes:
 * CGameObject::ForwardEffectParams (0x00479c90, 164 bytes) checks whether the game object supports the subtype interface at vtable slot +0x7c (AsEffectTarget) and, if non-null, forwards all 26 32-bit stack parameters (0x68 bytes total) to CNWSEffectTarget::ApplyParams (0x004da670).
 * 
 * Parameters & Key Fields:
 * - this (CGameObject*): Game object providing virtual AsEffectTarget() at vtable +0x7c.
 * - a0..a25 (26 x 4-byte stack arguments, ret 0x68): Effect/action descriptor fields forwarded verbatim to 0x004da670.
 * 
 * Algorithm & Side Effects:
 * 1. Calls this->AsEffectTarget() (vtable +0x7c); if NULL, returns immediately without modifying state.
 * 2. Otherwise pushes all 26 incoming stack words in reverse order, calls this->AsEffectTarget() a second time to obtain the target this pointer, and invokes CNWSEffectTarget::ApplyParams (0x004da670).
 * 
 * Compiler & Codegen Notes:
 * - Saves only esi (this) with zero local stack frame; cycles eax/ecx/edx to copy all 26 32-bit arguments onto the outgoing call frame cleanly.
 */

#include "je_common.h"

class CNWSEffectTarget {
public:
    void ApplyParams(
        int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
        int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
        int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23,
        int a24, int a25);
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78();
    virtual CNWSEffectTarget* AsEffectTarget();

    void ForwardEffectParams(
        int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
        int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
        int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23,
        int a24, int a25);
};

void CGameObject::ForwardEffectParams(
    int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
    int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
    int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23,
    int a24, int a25) {
    if (AsEffectTarget() != 0) {
        AsEffectTarget()->ApplyParams(
            a0, a1, a2, a3, a4, a5, a6, a7,
            a8, a9, a10, a11, a12, a13, a14, a15,
            a16, a17, a18, a19, a20, a21, a22, a23,
            a24, a25);
    }
}
