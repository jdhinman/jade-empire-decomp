// Function: je_crt_00469fa0
// Address:  0x00469fa0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:59.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469fa0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp C++ destructor (VA 0x00469FA0, 165 bytes, called by je_crt_0040c5c0) for a composite engine object with implicit __thiscall ABI (this in ECX, 0 stack arguments, plain ret). Struct layout: +0x00 holds an owned heap pointer (ManagedSubObject*); +0x04 is a 20-byte subobject destroyed by je_crt_00469e90; +0x18 is a 20-byte subobject destroyed by je_anim_004053b0; +0x2c is a 4-byte helper member whose teardown method je_crt_004569c0 runs explicitly in the destructor body; +0x30 is a 36-byte subobject destroyed by je_crt_00457e80; and +0x54 is a heap-buffer owner (such as a CExoString or CExoArrayList) whose inlined destructor null-checks the buffer pointer at +0x54 before releasing it via operator delete (je_crt_006b2306). Under MSVC .NET 2003 /O2 /Ob2 /Oy /EHsc, the compiler installs a standard fs:0x0 SEH unwind frame, homes this into [esp+0x4], enters EH state 3 for the body, shrink-wraps edi inside the non-null +0x00 branch, invokes Shutdown (je_crt_0065e530), reloads +0x00 before null-checking and executing non-virtual delete (je_crt_0065e070 + je_crt_006b2306) and zeroing +0x00, calls +0x2c cleanup, and then steps EH states 3->2->1->0->-1 while tearing down +0x54, +0x30, +0x18, and +0x04 in reverse declaration order. Edge cases: safely handles null pointers at +0x00 or +0x54, tolerates Shutdown() clearing +0x00 due to the post-call reload, and guarantees deterministic reverse-order unwinding of the four subobjects if any body teardown throws.
 */

#include "je_common.h"

struct ManagedSubObject {
    void Shutdown();
    ~ManagedSubObject();
};

struct Member04 {
    uint32_t data[5];
    ~Member04();
};

struct Member18 {
    uint32_t data[5];
    ~Member18();
};

struct Member2c {
    uint32_t data;
    void Cleanup();
};

struct Member30 {
    uint32_t data[9];
    ~Member30();
};

struct Member54 {
    char *m_pData;
    uint32_t m_nLength;
    ~Member54() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct sub_00469fa0 {
    ManagedSubObject *m_pSubObj;
    Member04 m_member04;
    Member18 m_member18;
    Member2c m_member2c;
    Member30 m_member30;
    Member54 m_member54;

    ~sub_00469fa0();
};

sub_00469fa0::~sub_00469fa0() {
    if (m_pSubObj != 0) {
        m_pSubObj->Shutdown();
        delete m_pSubObj;
        m_pSubObj = 0;
    }
    m_member2c.Cleanup();
}
