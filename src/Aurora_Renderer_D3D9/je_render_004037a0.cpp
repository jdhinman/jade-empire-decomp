// Function: je_render_004037a0
// Address:  0x004037a0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:42.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004037a0
/*
 * Notes:
 * Purpose: Member function sub_004037a0 in Aurora_Renderer_D3D9.cpp (90 bytes) allocates and default-initializes a dynamic array of count 12-byte records (three 32-bit fields zeroed to 0) for the D3D9 renderer. Struct offsets: on the renderer instance (this in ECX), offset +0xa0 (m_nCount, int32_t) records the requested element count before allocation, and offset +0xa4 (m_pItems, Item12*) stores the allocated array pointer (or NULL on allocation failure). ABI and codegen rationale: Non-static C++ member function uses __thiscall (ECX=this, 1 stack arg count, callee cleanup ret 0x4). Because Item12 is 12 bytes with an inline zero-initializing default constructor and a trivial destructor, MSVC 2003 computes count * 12 via lea eax, [esi+esi*2] and two add eax, eax instructions without an array cookie or SEH frame, calls operator new (je_crt_006b27aa), checks for NULL, and emits the signed constructor loop (count - 1 < 0 guard followed by zeroing all three DWORDs per element). Edge cases: If operator new returns NULL, the constructor loop is bypassed and [this+0xa4] is set to 0; if count <= 0, operator new is still invoked with count * 12 and the loop is skipped while [this+0xa4] receives the returned pointer.
 */

#include "je_common.h"

struct Item12 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Item12() : a(0), b(0), c(0) {}
};

class Renderer {
public:
    uint8_t pad[0xa0];
    int32_t m_nCount;
    Item12* m_pItems;
    void sub_004037a0(int32_t count);
};

void Renderer::sub_004037a0(int32_t count) {
    m_nCount = count;
    m_pItems = new Item12[count];
}
