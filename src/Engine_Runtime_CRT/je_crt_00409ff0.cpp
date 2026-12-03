// Function: je_crt_00409ff0
// Address:  0x00409ff0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:27.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00409ff0
/*
 * Notes:
 * Purpose: Enables or disables an owned 4-byte helper object (`CSubObject`) on the host engine object (`CEngineOwner`) according to a 32-bit enable flag (`bEnable`), and persists the requested flag state.
 * 
 * Struct Offsets:
 * - `this+0xEB9C` (`CSubObject* m_pSubObject`): Owned pointer to a 4-byte object allocated with `operator new(4)` (`je_crt_006b27aa`) and initialized via `CSubObject::CSubObject(1)` (`je_crt_00459930`). On disable, destroyed with `CSubObject::~CSubObject()` (`je_crt_00459970`) and freed via `operator delete` (`je_crt_006b2306`), then nulled.
 * - `this+0xEBA8` (`int32_t m_bEnabled`): Updated unconditionally at function exit with the raw 32-bit `bEnable` argument.
 * 
 * ABI & Codegen Rationale: Implicit `__thiscall` member function (`ecx` = `this`, single 4-byte stack argument cleaned by `ret 0x4`). Under `/EHsc`, MSVC emits an `fs:0x0` SEH frame and transitions the unwind state to `0` across `new CSubObject(1)` so memory is freed if the constructor throws, reusing the argument stack slot (`[esp+0x1C]`) for the raw allocation pointer and reusing `ebx` (known zero in the disable branch) to clear `m_pSubObject`. Because the trailing store to `m_bEnabled` cannot throw, MSVC omits resetting the EH state to `-1` before restoring `fs:0x0`.
 * 
 * Edge Cases: Disabling when `m_pSubObject` is already null skips deletion and avoids an extra write to `0xEB9C`. Enabling when `m_pSubObject` is non-null bypasses both `CheckReady()` (`je_game_004092a0`) and reallocation. If `CheckReady()` returns 0 or `operator new` returns null, `m_pSubObject` stays null, yet `m_bEnabled` is still written with `bEnable`.
 */

#include "je_common.h"

class CSubObject {
public:
    int32_t m_value;
    CSubObject(int32_t flag);
    ~CSubObject();
};

class CEngineOwner {
public:
    uint8_t m_pad0[0xeb9c];
    CSubObject* m_pSubObject;
    uint8_t m_pad1[0x8];
    int32_t m_bEnabled;

    int32_t CheckReady();
    void sub_00409ff0(int32_t bEnable);
};

void CEngineOwner::sub_00409ff0(int32_t bEnable) {
    if (!bEnable) {
        if (m_pSubObject != 0) {
            delete m_pSubObject;
            m_pSubObject = 0;
        }
    } else if (m_pSubObject == 0 && CheckReady()) {
        m_pSubObject = new CSubObject(1);
    }
    m_bEnabled = bEnable;
}
