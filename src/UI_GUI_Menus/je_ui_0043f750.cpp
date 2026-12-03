// Function: je_ui_0043f750
// Address:  0x0043f750 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:22.367Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f750
/*
 * Notes:
 * Purpose (UI_GUI_Menus.cpp): Looks up menu slot `idx` in `this->m_pSub`, resolves its inner object at `+0x0C`, invokes `je_crt_0046a570(arg1)` on that inner object, and returns the 32-bit value at offset `+0xC0` (or `0` on invalid/empty slots).
 * 
 * Struct Offsets:
 * - `CUIMenu` (`this` in `ECX`): `CSub* m_pSub` at `+0x0C`.
 * - `CSub`: `CSlot* m_pSlots` at `+0x4C`, `uint32_t m_nCount` at `+0x50`.
 * - `CSlot` (`sizeof == 0xBC` / 188 bytes, scaled as `((idx*3)<<4 - idx)*4`): `CItem* m_pItem` at `+0x00`.
 * - `CItem`: `CInner* m_pInner` at `+0x0C`.
 * - `CTarget` (returned by `je_crt_0046a570`): `uint32_t m_value` at `+0xC0`.
 * 
 * ABI & Codegen Rationale:
 * - `__thiscall` method taking 2 stack arguments (`arg1` at `[esp+0x4]`, `idx` at `[esp+0x8]`, callee cleanup `ret 0x8`).
 * - Using `uint32_t` for `idx` / `m_nCount` produces unsigned `jae` bounds checks.
 * - Inlining `HasItem(idx)` before `GetItem(idx)` reproduces the direct memory `cmp DWORD PTR [eax+esi], 0` check, the redundant second bounds check with `0xBC * idx` CSE, and the `xor eax, eax` fallback.
 * - Assigning `CInner* pInner` emits `mov eax, [eax+0xc]; mov edx, [esp+0x4]; push edx; mov ecx, eax` before calling `je_crt_0046a570`.
 * 
 * Edge Cases:
 * - Returns `0` when `idx >= m_nCount` or `m_pSlots[idx].m_pItem == 0`.
 * - Assumes `m_pSub`, `m_pInner`, and the pointer returned by `je_crt_0046a570` are non-null whenever the slot is populated.
 */

#include "je_common.h"

struct CTarget {
    uint8_t pad0[0xC0];
    uint32_t m_value;
};

struct CInner {
    CTarget* je_crt_0046a570(uint32_t arg1);
};

struct CItem {
    uint8_t pad0[0x0C];
    CInner* m_pInner;
};

struct CSlot {
    CItem* m_pItem;
    uint8_t pad[0xBC - 4];
};

struct CSub {
    uint8_t pad0[0x4C];
    CSlot* m_pSlots;
    uint32_t m_nCount;

    bool HasItem(uint32_t idx) {
        return idx < m_nCount && m_pSlots[idx].m_pItem != 0;
    }

    CItem* GetItem(uint32_t idx) {
        return (idx < m_nCount) ? m_pSlots[idx].m_pItem : 0;
    }
};

class CUIMenu {
public:
    uint8_t pad0[0x0C];
    CSub* m_pSub;

    uint32_t sub_0043f750(uint32_t arg1, uint32_t idx);
};

uint32_t CUIMenu::sub_0043f750(uint32_t arg1, uint32_t idx) {
    if (m_pSub->HasItem(idx)) {
        CInner* pInner = m_pSub->GetItem(idx)->m_pInner;
        return pInner->je_crt_0046a570(arg1)->m_value;
    }
    return 0;
}
