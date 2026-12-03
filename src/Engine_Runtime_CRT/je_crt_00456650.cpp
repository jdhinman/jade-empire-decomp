// Function: je_crt_00456650
// Address:  0x00456650 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:00:22.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456650
/*
 * Notes:
 * Updates the maximum capacity and recalculates the current value and normalized rate/ratio for a floating-point resource pool or stat bar in Engine_Runtime_CRT.cpp (VA 0x00456650, 130 bytes). Purpose: Computes delta = newMax - m_max, clamps m_max to >= 0.0f, shifts m_current by delta while clamping it into [0.0f, m_max], and updates m_ratio = (m_divisor != 0.0f) ? (m_max / m_divisor) : 0.0f. Calling convention: __thiscall with 1 float stack argument (newMax at [esp+0x8], callee cleans 4 bytes via ret 0x4). Struct layout: offset +0x04 float m_max; +0x08 float m_current; +0x0C float m_divisor; +0x10 float m_ratio. VC7.1 codegen idiom: Under MSVC .NET 2003 (/O2 /Oy /Op-), x87 intermediates remain on the FPU stack across the clamps (fst [ecx+0x4] keeps m_max in ST(1) for the subsequent fcom st(1) and fdiv [ecx+0xc]), and the zero-check uses fucompp + fnstsw ax + test ah, 0x44 + jnp with a direct 0x0 integer store for the zero branch.
 */

#include "je_common.h"

struct ResourcePool {
    uint8_t pad00[0x4];
    float m_max;
    float m_current;
    float m_divisor;
    float m_ratio;

    void sub_00456650(float newMax);
};

void ResourcePool::sub_00456650(float newMax) {
    float delta = newMax - m_max;
    m_max = (newMax > 0.0f) ? newMax : 0.0f;
    m_current = (m_current + delta > 0.0f) ? (m_current + delta) : 0.0f;
    m_current = (m_current < m_max) ? m_current : m_max;
    if (m_divisor != 0.0f) {
        m_ratio = m_max / m_divisor;
    } else {
        m_ratio = 0.0f;
    }
}
