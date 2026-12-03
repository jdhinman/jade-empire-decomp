// Function: je_ai_0044b940
// Address:  0x0044b940 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:16.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0044b940
/*
 * Notes:
 * Purpose: Constructor for an AI walkmesh pathfinding object in AI_Pathing_WalkMesh.cpp. It initializes two embedded subobjects and resets scalar pathing/search state plus a 7-entry identity-mapped table.
 * 
 * Struct Layout & Offsets:
 * - +0x00, +0x04, +0x0c (int32_t): Zero-initialized pathing state/list fields (pointers/counts).
 * - +0x08 (int32_t): Initialized to 200 (0xc8), likely a default node/capacity or search step limit.
 * - +0x10..+0x47 (0x38 bytes): Uninitialized storage left untouched by this constructor.
 * - +0x48 (int32_t): Stores the single constructor argument (owner/walkmesh handle or configuration value).
 * - +0x4c (12 bytes): Embedded subobject constructed first via je_game_0046f040 (has a non-trivial destructor, triggering SEH unwind registration).
 * - +0x58 (int32_t): Initialized to 9999 (0x270f), a sentinel value (such as invalid node/cost or max search threshold).
 * - +0x5c..+0x74 (int32_t[7]): Initialized to 0, 1, 2, 3, 4, 5, 6 via a for loop (for (int32_t i = 0; i < 7; ++i) m_5c[i] = i;), likely an identity permutation or priority/surface index table.
 * - +0x78 (int32_t): Zero-initialized scalar field.
 * - +0x7c: Embedded subobject constructed second via je_res_00654d20.
 * 
 * ABI & Codegen Rationale:
 * - Standard MSVC .NET 2003 __thiscall constructor returning `this` in `eax` with `ret 0x4` callee cleanup for the single 4-byte stack argument.
 * - Under /EHsc, constructing the member at +0x4c (which has a destructor) followed by the potentially-throwing constructor at +0x7c emits an fs:0 SEH frame, saves `this` at [esp+0x8], and writes EH state 0 via `edi` (zeroed with `xor edi, edi`) right before calling je_res_00654d20. No subsequent throwing calls occur, so the compiler elides any further EH state updates before restoring fs:0.
 * - All scalar fields are assigned in the constructor body rather than the member initializer list, ensuring both subobject constructors run first. Writing the 7-element table as a for loop allows MSVC 2003 (/O2 /Ob2) to unroll it into sequential stores while keeping the zero store at +0x5c anchored immediately before +0x60..+0x74 rather than hoisting it alongside the earlier zero stores.
 * 
 * Edge Cases:
 * - If the subobject constructor at +0x7c throws an exception, the SEH unwind table destroys the already-constructed subobject at +0x4c. Fields in the +0x10..+0x47 range are not zeroed here and must be initialized before use if read elsewhere.
 */

#include "je_common.h"

struct Member4C {
    int32_t data[3];
    Member4C();
    ~Member4C();
};

struct Member7C {
    int32_t data[4];
    Member7C();
    ~Member7C();
};

struct sub_0044b940 {
    int32_t m_00;
    int32_t m_04;
    int32_t m_08;
    int32_t m_0c;
    uint8_t m_pad10[0x38];
    int32_t m_48;
    Member4C m_4c;
    int32_t m_58;
    int32_t m_5c[7];
    int32_t m_78;
    Member7C m_7c;

    sub_0044b940(int32_t arg1);
};

sub_0044b940::sub_0044b940(int32_t arg1) {
    m_04 = 0;
    m_0c = 0;
    m_00 = 0;
    m_78 = 0;
    m_48 = arg1;
    m_08 = 200;
    m_58 = 9999;
    for (int32_t i = 0; i < 7; ++i) {
        m_5c[i] = i;
    }
}
