// Function: je_crt_00435aa0
// Address:  0x00435aa0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:19:18.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435aa0
/*
 * Notes:
 * CCombatActionData::CCombatActionData (VA 0x00435aa0, 68 B, Engine_Runtime_CRT.cpp) is a default `__thiscall` constructor that initializes a 64-byte (`0x40`) engine action/state record to default sentinel and zero values and returns `this` in `EAX`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, no stack arguments; returned in EAX): pointer to the 64-byte `CCombatActionData` instance.
 * - `+0x00` (`m_nActionId`), `+0x04` (`m_nTargetId`): initialized to `-1` (`0xffffffff`), marking invalid/unassigned handles or indices.
 * - `+0x08` (`m_nFlags`): `uint32_t`, initialized to `0`.
 * - `+0x0c` (`m_bActive`): `bool` (1 byte; 3 bytes padding at `+0x0d..+0x0f` left untouched), initialized to `false` (`0`).
 * - `+0x10` (`m_fScale`): `float`, initialized to `1.0f` (`0x3f800000`).
 * - `+0x14` (`m_fElapsed`), `+0x18` (`m_fDuration`): initialized to `0.0f` (`0`).
 * - `+0x1c` (`m_nState`): `int`, initialized to `1`.
 * - `+0x20..+0x3c`: eight 32-bit fields (`m_vOrigin`, `m_vDirection`, `m_nParam0`, `m_nParam1`) zero-initialized.
 * 
 * Algorithm & Side Effects:
 * Pure leaf constructor with no heap allocation, no virtual base/vtable pointer, and no external calls. Invoked from six callers across the `0x00437b90..0x00447ff0` game/UI runtime subsystem.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` moves `this` from `ecx` to `eax` (serving as both base pointer and constructor return value), zeroes `ecx` once with `xor ecx, ecx`, and emits straight-line stores using `ecx`/`cl` for all zeroed fields and immediate operands for `-1`, `0x3f800000` (`1.0f`), and `1`.
 */

#include "je_common.h"

class CCombatActionData {
public:
    int m_nActionId;       // 0x00
    int m_nTargetId;       // 0x04
    uint32_t m_nFlags;     // 0x08
    bool m_bActive;        // 0x0c
    float m_fScale;        // 0x10
    float m_fElapsed;      // 0x14
    float m_fDuration;     // 0x18
    int m_nState;          // 0x1c
    Vector3 m_vOrigin;     // 0x20..0x28
    Vector3 m_vDirection;  // 0x2c..0x34
    int m_nParam0;         // 0x38
    int m_nParam1;         // 0x3c

    CCombatActionData();
};

CCombatActionData::CCombatActionData() {
    m_nActionId = -1;
    m_nTargetId = -1;
    m_nFlags = 0;
    m_bActive = false;
    m_fScale = 1.0f;
    m_fElapsed = 0.0f;
    m_fDuration = 0.0f;
    m_nState = 1;
    m_vOrigin.x = 0.0f;
    m_vOrigin.y = 0.0f;
    m_vOrigin.z = 0.0f;
    m_vDirection.x = 0.0f;
    m_vDirection.y = 0.0f;
    m_vDirection.z = 0.0f;
    m_nParam0 = 0;
    m_nParam1 = 0;
}
