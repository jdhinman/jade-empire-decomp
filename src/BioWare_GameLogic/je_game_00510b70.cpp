// Function: je_game_00510b70
// Address:  0x00510b70 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:29.762Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00510b70
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall class destructor (VA 0x00510B70, 149 bytes, 0 stack args, this in ECX) for a game-logic object owning two symmetric 16-byte heap-buffer pairs and an embedded render subobject. Struct layout: +0x00 m_pBufA1 (primary heap buffer A), +0x04 m_pBufA2 (secondary heap buffer A), +0x08 m_nCountA (element count for pair A, zeroed unconditionally before freeing pair A), +0x0C m_nField0C (untouched during teardown), +0x10 m_pBufB1 (primary heap buffer B), +0x14 m_pBufB2 (secondary heap buffer B), +0x18 m_nCountB (element count for pair B, zeroed unconditionally before freeing pair B), +0x1C m_nField1C and +0x20 m_nField20 (untouched 32-bit fields), and +0x24 m_renderObj (embedded subobject destroyed via je_render_005a1a50). ABI and codegen rationale: under MSVC .NET 2003 /EHsc, invoking C++ operator delete[] (je_crt_006b2306) inside a destructor that contains a member with a non-trivial destructor causes the compiler to install a standard fs:0 SEH frame, spill this to [esp+0x8] for unwind, set the EH state to 0 during the body, and transition the state back to -1 right before calling the +0x24 member destructor. Edge cases: every heap pointer is explicitly checked against null before calling delete[] and cleared to null afterward, making teardown safe when buffers are partially allocated or already released; counts at +0x08 and +0x18 are cleared even when the corresponding buffer pointers are null.
 */

#include "je_common.h"

struct RenderSubObject {
    ~RenderSubObject();
};

struct sub_00510b70 {
    uint8_t *m_pBufA1;
    uint8_t *m_pBufA2;
    uint32_t m_nCountA;
    uint32_t m_nField0C;
    uint8_t *m_pBufB1;
    uint8_t *m_pBufB2;
    uint32_t m_nCountB;
    uint32_t m_nField1C;
    uint32_t m_nField20;
    RenderSubObject m_renderObj;

    ~sub_00510b70();
};

sub_00510b70::~sub_00510b70() {
    m_nCountA = 0;
    if (m_pBufA1 != 0) {
        delete[] m_pBufA1;
        m_pBufA1 = 0;
    }
    if (m_pBufA2 != 0) {
        delete[] m_pBufA2;
        m_pBufA2 = 0;
    }
    m_nCountB = 0;
    if (m_pBufB1 != 0) {
        delete[] m_pBufB1;
        m_pBufB1 = 0;
    }
    if (m_pBufB2 != 0) {
        delete[] m_pBufB2;
        m_pBufB2 = 0;
    }
}
