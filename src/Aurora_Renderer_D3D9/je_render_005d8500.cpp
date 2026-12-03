// Function: je_render_005d8500
// Address:  0x005d8500 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:27.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8500
/*
 * Notes:
 * Purpose: Looks up a D3D9 renderer resource/table entry in Aurora_Renderer_D3D9.cpp by key, delegating key search to sub_005d8420 and returning the matching 4-byte entry from one of two pointer arrays.
 * Struct Offsets: `this+0x08` (`m_arr08`) holds the secondary/flagged table pointer array (`void**`), `this+0x14` (`m_arr14`) holds the default table pointer array (`void**`), and `this+0x18` (`m_count`) holds a signed 32-bit entry count (`int32_t`).
 * ABI & Codegen Rationale: Non-static C++ member functions on x86 MSVC .NET 2003 automatically use `__thiscall` (`this` in `ecx`, callee cleans the 4-byte stack argument via `ret 0x4`). Declaring `bool found = false;` followed by `bool inPrimary = false;` before the `m_count <= 0` check places `found` at `[esp+0x6]` and `inPrimary` at `[esp+0x7]`, matching the prologue interleaving and the reversed argument pushes (`&inPrimary`, `&found`, `key`) to `sub_005d8420`. Writing `if (!inPrimary) return m_arr14[idx]; return m_arr08[idx];` causes MSVC to emit `jne` to the `[esi+0x8]` load while falling through to `[esi+0x14]`, and all three null-return guards tail-merge onto `xor eax, eax`.
 * Edge Cases: Returns `nullptr` (`0`) immediately if `m_count <= 0` (signed comparison `jle`), if `key == nullptr`, or if `sub_005d8420` leaves `found` as `false`.
 */

#include "je_common.h"

class CD3D9ResourceMap {
public:
    uint32_t m_pad00[2];
    void** m_arr08;
    uint32_t m_pad0c[2];
    void** m_arr14;
    int32_t m_count;

    int32_t sub_005d8420(const void* key, bool* found, bool* inPrimary);
    void* sub_005d8500(const void* key);
};

void* CD3D9ResourceMap::sub_005d8500(const void* key) {
    bool found = false;
    bool inPrimary = false;
    if (m_count <= 0 || key == 0) {
        return 0;
    }
    int32_t idx = sub_005d8420(key, &found, &inPrimary);
    if (!found) {
        return 0;
    }
    if (!inPrimary) {
        return m_arr14[idx];
    }
    return m_arr08[idx];
}
