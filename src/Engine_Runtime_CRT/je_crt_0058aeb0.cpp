// Function: je_crt_0058aeb0
// Address:  0x0058aeb0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:30.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058aeb0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x0058AEB0, 82 bytes, 32 instructions, plain ret) computing a padded maximum across two optional sub-sections and an embedded container. Reads the owner pointer at `this+0x60` via an inline `GetOwner()` getter into a local variable, invokes `je_crt_00526c10` on the subobject at `owner+0x58`, and doubles the result (`add ebx, ebx`). Checks bit 1 (`0x2`) in flag fields at `this+0x10C` and `this+0x2FC` (register-hoisted into `al=2` for both `test byte ptr` checks) to conditionally accumulate signed 32-bit values at `this+0xE4` and `this+0x2D4`. Calls `je_ui_005277c0(-1)` on the embedded object at `this+0x610`, takes the signed maximum (`cmp edi, eax; jle`) between the accumulated sum and the returned value, and adds the doubled metric before returning. Edge cases: if neither flag bit `0x2` is set, the sum remains 0 and still participates in the signed `>` comparison against `GetCount(-1)` (so a negative return value yields `0 + 2 * metric`).
 */

#include "je_common.h"

struct InnerMetric {
    int32_t GetMetric();
};

struct OwnerData {
    uint8_t pad00[0x58];
    InnerMetric m_metric;
};

struct ListContainer {
    int32_t GetCount(int32_t index);
};

struct TargetObject {
    uint8_t pad00[0x60];
    OwnerData *m_pOwner;
    uint8_t pad64[0x80];
    int32_t m_nValueA;
    uint8_t padE8[0x24];
    uint32_t m_nFlagsA;
    uint8_t pad110[0x1c4];
    int32_t m_nValueB;
    uint8_t pad2D8[0x24];
    uint32_t m_nFlagsB;
    uint8_t pad300[0x310];
    ListContainer m_list;

    OwnerData *GetOwner() { return m_pOwner; }
    int32_t sub_0058aeb0();
};

int32_t TargetObject::sub_0058aeb0() {
    OwnerData *pOwner = GetOwner();
    int32_t doubled = pOwner->m_metric.GetMetric() * 2;
    int32_t total = 0;
    if (m_nFlagsA & 0x2) {
        total = m_nValueA;
    }
    if (m_nFlagsB & 0x2) {
        total += m_nValueB;
    }
    int32_t count = m_list.GetCount(-1);
    if (total > count) {
        return total + doubled;
    }
    return count + doubled;
}
