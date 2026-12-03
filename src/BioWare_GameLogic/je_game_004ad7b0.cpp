// Function: je_game_004ad7b0
// Address:  0x004ad7b0 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:17.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad7b0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall forwarding wrapper at VA 0x004ad7b0 (89 bytes, ret 0x1c). Reads a packed identifier from GameObj+0x08 (`m_nFlags`), extracts it via global mask/shift `(m_nFlags & g_nMask) >> g_nShift` (`shr` requires unsigned operand), and forwards the result plus 6 arguments to `SubSystem::je_game_00461970` on `g_pApp->m_pSub` (global pointer dereferenced at offset +0xa0). ABI & codegen: the 1st stack parameter (`[esp+0x04]` at entry) is an `sret` hidden return pointer (e.g. `Vector3` >8 bytes), preserved in ESI across the call, passed as the 1st stack arg to `je_game_00461970`, and returned in EAX via RVO without an intermediate copy. Argument `a6` is a 4-byte value type whose inlined copy constructor performs a self-assignment guard (`if (this != &other) val = other.val;`), reserving stack space via `push ecx` and emitting `cmp eax, edx; je`. Inlining both `GetId()` and `GetSubSystem()` reproduces MSVC 7.1's exact /O2 /Ob2 register schedule (keeping EAX/ECX live across the 4 sequential EDX `[esp+0x20]` pushes). Edge cases: assumes `g_pApp` and `g_pApp->m_pSub` are non-null and `g_nShift < 32`.
 */

#include "je_common.h"

struct SmallArg {
    uint32_t val;
    SmallArg(const SmallArg& other) {
        if (this != &other) {
            val = other.val;
        }
    }
};

struct SubSystem {
    Vector3 je_game_00461970(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, SmallArg a6, uint32_t a7);
};

struct CalleeObj {
    uint8_t pad[0xa0];
    SubSystem* m_pSub;
    SubSystem* GetSubSystem() { return m_pSub; }
};

extern uint32_t g_nMask;
extern uint32_t g_nShift;
extern CalleeObj* g_pApp;

class GameObj {
public:
    uint32_t pad0;
    uint32_t pad4;
    uint32_t m_nFlags;

    uint32_t GetId() const { return (m_nFlags & g_nMask) >> g_nShift; }
    Vector3 sub_004ad7b0(uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, SmallArg a6, uint32_t a7);
};

Vector3 GameObj::sub_004ad7b0(uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, SmallArg a6, uint32_t a7) {
    return g_pApp->GetSubSystem()->je_game_00461970(GetId(), a2, a3, a4, a5, a6, a7);
}
