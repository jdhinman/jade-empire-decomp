// Function: je_ui_0043f800
// Address:  0x0043f800 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:56.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f800
/*
 * Notes:
 * Purpose: Initializes a fixed-size array of 11 (0xb) 64-byte (0x40) UI menu slot entries inside UI_GUI_Menus.cpp (invoked by caller je_crt_00441870), returning this in EAX like an MSVC __thiscall constructor/initializer.
 * 
 * Struct Layout (MenuSlot, 0x40 bytes per element, 704 bytes total):
 * - +0x00 (int32_t m_id1): set to -1 (0xffffffff)
 * - +0x04 (int32_t m_id2): set to -1 (0xffffffff)
 * - +0x08 (uint32_t m_ptr): set to 0
 * - +0x0c (uint8_t m_flag): set to 0 (byte store, leaving 3 bytes of natural alignment padding before +0x10)
 * - +0x10 (float m_scale): set to 1.0f (0x3f800000)
 * - +0x14, +0x18 (uint32_t m_f14, m_f18): set to 0
 * - +0x1c (int32_t m_state): set to 1
 * - +0x20..+0x3c (eight uint32_t fields m_f20..m_f3c): set to 0
 * 
 * ABI & Codegen Rationale: Uses __thiscall (this in ECX, 0 stack args, plain ret, returns ECX in EAX). Under /O2 /Ob2 /Oi /Oy, MSVC hoists constants -1 (edi), 0 (ebx), and 1.0f (eax = 0x3f800000) before the 11-iteration esi countdown loop and biases the induction pointer edx to ecx + 8 so fields are written via [edx-0x8] through [edx+0x34] with +0x40 stride.
 * 
 * Edge Cases: Unconditionally overwrites all 11 slots (704 bytes) with no null-pointer guard on this; mods altering slot count or MenuSlot alignment must keep the 3-byte padding after +0x0c or update callers accordingly.
 */

#include "je_common.h"

struct MenuSlot {
    int32_t m_id1;
    int32_t m_id2;
    uint32_t m_ptr;
    uint8_t m_flag;
    float m_scale;
    uint32_t m_f14;
    uint32_t m_f18;
    int32_t m_state;
    uint32_t m_f20;
    uint32_t m_f24;
    uint32_t m_f28;
    uint32_t m_f2c;
    uint32_t m_f30;
    uint32_t m_f34;
    uint32_t m_f38;
    uint32_t m_f3c;
};

struct CMenuArray {
    MenuSlot m_slots[11];
    CMenuArray* sub_0043f800();
};

CMenuArray* CMenuArray::sub_0043f800() {
    for (int i = 0; i < 11; ++i) {
        m_slots[i].m_id1 = -1;
        m_slots[i].m_id2 = -1;
        m_slots[i].m_ptr = 0;
        m_slots[i].m_flag = 0;
        m_slots[i].m_scale = 1.0f;
        m_slots[i].m_f14 = 0;
        m_slots[i].m_f18 = 0;
        m_slots[i].m_state = 1;
        m_slots[i].m_f20 = 0;
        m_slots[i].m_f24 = 0;
        m_slots[i].m_f28 = 0;
        m_slots[i].m_f2c = 0;
        m_slots[i].m_f30 = 0;
        m_slots[i].m_f34 = 0;
        m_slots[i].m_f38 = 0;
        m_slots[i].m_f3c = 0;
    }
    return this;
}
