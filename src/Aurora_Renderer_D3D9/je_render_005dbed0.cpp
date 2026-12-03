// Function: je_render_005dbed0
// Address:  0x005dbed0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:37:15.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbed0
/*
 * Notes:
 * Purpose: Non-deleting destructor (Derived::~Derived) for a polymorphic D3D9 renderer object in Aurora_Renderer_D3D9.cpp, called during teardown (e.g., from je_render_005dccf0). Struct offsets: +0x00 holds the vftable pointer (set to Derived's vftable on entry and restored to Base's vftable on exit); +0x04, +0x08, +0x0c, and +0x10 are four 32-bit fields reset to zero; +0x18 is a heap pointer freed unconditionally via CRT free (je_crt_006b423a) and cleared to zero; +0x30 and +0x3c are two 8-byte string/buffer wrapper members (matching CExoString layout with char* at +0x00 and length at +0x04) whose inline destructors execute in reverse declaration order (+0x3c before +0x30) and free their backing buffers when non-null. ABI and codegen rationale: Implemented as a __thiscall member destructor (this in ECX, 0 stack arguments, plain ret). Declaring free as extern "C" marks it non-throwing under /EHsc, allowing MSVC 2003 to omit any SEH fs:0x0 frame around member/base destruction. MSVC loads +0x18 before storing the Derived vftable, caches 0 in callee-saved EDI across all three CRT calls, defers add esp, 4 past the zeroing stores, and restores the Base vftable last. Edge cases: +0x18 relies on free(NULL) being a safe no-op, whereas +0x3c and +0x30 perform explicit null checks before calling free and leave their pointer fields unzeroed after teardown.
 */

#include "je_common.h"

extern "C" void __cdecl free(void*);

struct OwnedString {
    char* m_sString;
    uint32_t m_nBufferLength;
    ~OwnedString() {
        if (m_sString) {
            free(m_sString);
        }
    }
};

class Base {
public:
    virtual ~Base() {}
};

class Derived : public Base {
public:
    uint32_t m_04;
    uint32_t m_08;
    uint32_t m_0c;
    uint32_t m_10;
    uint32_t m_14;
    void* m_18;
    uint32_t m_1c;
    uint32_t m_20;
    uint32_t m_24;
    uint32_t m_28;
    uint32_t m_2c;
    OwnedString m_30;
    uint32_t m_38;
    OwnedString m_3c;

    virtual ~Derived();
};

Derived::~Derived() {
    free(m_18);
    m_18 = 0;
    m_04 = 0;
    m_08 = 0;
    m_0c = 0;
    m_10 = 0;
}
