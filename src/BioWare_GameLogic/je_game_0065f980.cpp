// Function: je_game_0065f980
// Address:  0x0065f980 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:25.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f980
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall derived constructor (VA 0x0065F980, 79 bytes, plain ret, 0 stack args, `this` in ECX, returns `this` in EAX; called from CRT static initializer `je_crt_0066a3e0`). Inlines the 0x34-byte base class constructor: first stores the base vtable pointer at +0x00 and caches `&m_res` (+0x0C, 20 bytes) in EBX while calling `je_res_00654d20` to default-construct the embedded resource helper. Next, it zeroes +0x08 right before invoking `je_res_00655210` with a global string/resource identifier and an implicit 16-byte sret stack buffer (`sub esp, 0x10`; `CResRef` returned by value and discarded). Because `ResHelper` has no non-trivial destructor, `/EHsc` omits any `fs:0x0` SEH unwind frame, and because the 16-byte `CResRef` is wrapped inside a struct return temporary, `/GS` omits a stack security cookie. Finally, fields +0x04, +0x24, +0x28, +0x2C, +0x20, and +0x30 are zero-initialized via EDI before overwriting +0x00 with the derived vtable pointer. Edge case: callers or mod hooks extending this 52-byte object must preserve `m_res` construction/Load ordering so +0x08 is cleared prior to `je_res_00655210` and the derived vtable is installed last.
 */

#include "je_common.h"

struct ResHelper {
    uint32_t data[5];
    ResHelper();
    CResRef Load(const char *name);
};

extern const char g_szDefaultRes[];

struct GameLogicBase {
    virtual void vfn_00();
    uint32_t m_nField04;
    uint32_t m_nField08;
    ResHelper m_res;
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2c;
    uint32_t m_nField30;

    GameLogicBase() {
        m_nField08 = 0;
        m_res.Load(g_szDefaultRes);
        m_nField04 = 0;
        m_nField24 = 0;
        m_nField28 = 0;
        m_nField2c = 0;
        m_nField20 = 0;
        m_nField30 = 0;
    }
};

struct GameLogicDerived : public GameLogicBase {
    virtual void vfn_00();
    GameLogicDerived();
};

GameLogicDerived::GameLogicDerived() {
}
