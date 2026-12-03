// Function: je_crt_00435d20
// Address:  0x00435d20 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:52.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435d20
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall lookup method (VA 0x00435D20, 87 bytes, this in ECX, 0 stack args) that reverse-scans a 10-element circular array of 64-byte (0x40) RingSlot entries starting at (m_nHead + 9) % 10 down to (m_nHead + 0) % 10. Struct layout: RingBufferManager holds RingSlot m_slots[10] at offset +0x00 (0x280 bytes) and int32_t m_nHead at +0x2C4; each RingSlot stores an active/valid word at +0x24, a returned handle/value at +0x2C, and a busy/lock word at +0x3C. ABI/codegen rationale: defining sub_00435d20 as a non-static member function selects __thiscall cleanly, signed int32_t arithmetic emits cdq/idiv 0xA and shl edx, 6, and inline (m_nHead + i) % 10 expressions reproduce MSVC 2003's strength-reduced esi loop counter and the second idiv in the early-return path. Edge cases: returns 0 if no slot satisfies active != 0 && busy == 0; signed % 10 assumes m_nHead >= 0 to avoid negative array indices.
 */

#include "je_common.h"

struct RingSlot {
    uint8_t pad00[0x24];
    uint32_t m_nActive;
    uint32_t pad28;
    uint32_t m_nHandle;
    uint8_t pad30[0x0c];
    uint32_t m_nBusy;
};

struct RingBufferManager {
    RingSlot m_slots[10];
    uint8_t pad280[0x44];
    int32_t m_nHead;

    uint32_t sub_00435d20();
};

uint32_t RingBufferManager::sub_00435d20() {
    for (int32_t i = 9; i >= 0; --i) {
        if (m_slots[(m_nHead + i) % 10].m_nActive != 0 &&
            m_slots[(m_nHead + i) % 10].m_nBusy == 0) {
            return m_slots[(m_nHead + i) % 10].m_nHandle;
        }
    }
    return 0;
}
