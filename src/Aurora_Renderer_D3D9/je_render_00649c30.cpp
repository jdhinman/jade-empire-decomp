// Function: je_render_00649c30
// Address:  0x00649c30 (600 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:11:19.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00649c30
/*
 * Notes:
 * Purpose: Computes how many pointer-table entries in an Aurora D3D9 renderer queue/span list fit within a floating-point budget starting from a pivot index (`m_nStartIndex`), scanning forward to the end of the array and then backward from `m_nStartIndex - 1` down to 0. If `m_fMaxBudget > -5e-6f`, the effective budget is `m_fMaxBudget + 0.001f`; otherwise a sentinel cap of `10000000.0f` (`0x4b189680`) is used.
 * 
 * Struct offsets (`this` in `ECX`, `__thiscall`, 0 stack args, 8-byte local frame):
 * - `0x2c0`: `RenderSpanItem** m_pItems` (array of pointers to items with `float m_fCost` at `+0x18`)
 * - `0x2c4`: `int32_t m_nItemCount` (signed item count)
 * - `0x2e0`: `int32_t m_nStartIndex` (signed starting pivot index)
 * - `0x2e4`: `int32_t m_nForwardCount` (count accepted in the forward pass, reset to 0)
 * - `0x2e8`: `int32_t m_nTotalCount` (total count across forward + backward passes)
 * - `0x2f0`: `float m_fMaxBudget` (base budget; negative values <= -5e-6f disable clamping via `1e7f`)
 * - `0x2f8`: `float m_fAccumulated` (accumulated cost from the forward pass, reset to 0.0f)
 * - `0x2fc`: `float m_fSlack` (extra tolerance added to `limit` when `m_bIncludeOverflow != 0`)
 * - `0x300`: `uint8_t m_bIncludeOverflow` (0 = strict stop before exceeding `limit`; non-zero = include overflowing entry and compare against `limit + m_fSlack`)
 * 
 * ABI & codegen rationale: Compiled with MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /G7`). Declaring `float sum = 0.0f` at entry keeps the running accumulator on x87 `ST(0)` across both passes, while `/G7` hoists `1` into `ebp` (`add ..., ebp` instead of `inc`) and unrolls the strict backward `for` loop 4x. Using `!(sum <= ...)` produces `test ah, 0x41; jp` (parity check) rather than `je`. In the overflow branch (`m_bIncludeOverflow != 0`), using a guarded `do { ... if (!(sum <= limit + m_fSlack)) return; j--; } while (j >= 0)` preserves the exact strength-reduced non-unrolled loop and shared epilogue while hoisting `limit + m_fSlack` into `[esp+0x10]` in both loop preheaders.
 * 
 * Edge cases: In strict mode (`m_bIncludeOverflow == 0`), the forward loop guards `if (i < 0) break` to avoid negative indexing if `m_nStartIndex < 0`, whereas the overflow branch omits that guard. Note that if the strict forward loop terminates by exceeding `limit`, `sum` retains that overflowing sum into the backward loop, causing the backward loop to break on its first non-negative item; NaN item costs also trigger `jp` and terminate the loops immediately.
 */

#include "je_common.h"

struct RenderSpanItem {
    uint8_t pad0[0x18];
    float m_fCost;
};

class AuroraRenderQueue {
public:
    uint8_t pad0[0x2c0];
    RenderSpanItem** m_pItems;
    int32_t m_nItemCount;
    uint8_t pad1[0x18];
    int32_t m_nStartIndex;
    int32_t m_nForwardCount;
    int32_t m_nTotalCount;
    uint8_t pad2[0x4];
    float m_fMaxBudget;
    uint8_t pad3[0x4];
    float m_fAccumulated;
    float m_fSlack;
    uint8_t m_bIncludeOverflow;

    void sub_00649c30();
};

void AuroraRenderQueue::sub_00649c30() {
    float sum = 0.0f;
    m_fAccumulated = 0.0f;

    float limit;
    if (m_fMaxBudget > -5e-6f) {
        limit = m_fMaxBudget + 0.001f;
    } else {
        limit = 10000000.0f;
    }

    m_nForwardCount = 0;

    if (!m_bIncludeOverflow) {
        int32_t i = m_nStartIndex;
        while (i < m_nItemCount) {
            if (i < 0) break;
            sum = m_fAccumulated + m_pItems[i]->m_fCost;
            if (!(sum <= limit)) break;
            m_nForwardCount++;
            m_fAccumulated = sum;
            i++;
        }
        m_nTotalCount = m_nForwardCount;
        for (int32_t j = m_nStartIndex - 1; j >= 0; j--) {
            sum += m_pItems[j]->m_fCost;
            if (!(sum <= limit)) break;
            m_nTotalCount++;
        }
    } else {
        int32_t i = m_nStartIndex;
        while (i < m_nItemCount) {
            sum = m_fAccumulated + m_pItems[i]->m_fCost;
            m_nForwardCount++;
            m_fAccumulated = sum;
            if (!(sum <= limit + m_fSlack)) break;
            i++;
        }
        m_nTotalCount = m_nForwardCount;
        int32_t j = m_nStartIndex - 1;
        if (j >= 0) {
            do {
                sum += m_pItems[j]->m_fCost;
                m_nTotalCount++;
                if (!(sum <= limit + m_fSlack)) return;
                j--;
            } while (j >= 0);
        }
    }
}
