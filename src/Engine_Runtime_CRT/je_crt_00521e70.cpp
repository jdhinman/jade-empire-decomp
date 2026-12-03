// Function: je_crt_00521e70
// Address:  0x00521e70 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:35.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521e70
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall default constructor sub_00521e70 (VA 0x00521e70, 145 bytes, returns this in EAX) for a polymorphic derived class shared by multiple UI/runtime subclasses (callers include je_game_00513d20 and je_crt_00522080..je_crt_005236e0). Struct layout: +0x00 vtable pointer (set first to BaseObj vftable, then overwritten with the derived vftable once base construction completes); +0x04..+0x13 embedded 16-byte four-dword subobject zero-initialized right-to-left via chained assignment (a = b = c = d = 0); +0x14..+0x1b two zeroed 32-bit base fields; +0x1c..+0x27 12-byte base member constructed out-of-line via je_crt_00653480; +0x28 derived 32-bit field zeroed in the constructor body; +0x2c..+0x37 12-byte dynamic array/list container {m_pData, m_nCount, m_nCap} whose default constructor is inlined to three zero stores and whose non-trivial destructor registers unwind state 1; +0x38 32-bit packed bitfield where bits 0, 2, 5 are cleared and bits 1, 3, 4 are set (combined by MSVC into `and al, 0xda; or al, 0x1a`, leaving bits 6..31 untouched); +0x44 signed 32-bit sentinel initialized to -1 (0xffffffff); +0x48 byte flag initialized to 0; +0x49 byte mode/type initialized to 4; +0x4c 32-bit field initialized to 0; and +0x54 embedded UI subobject constructed out-of-line via je_ui_00529fa0. ABI and EH rationale: compiled with MSVC .NET 2003 /EHsc, establishing a standard fs:0x0 SEH frame with unwind state 0 after inlined BaseObj construction (guarding ~BaseObj) and state 1 after inlined ArrayList construction prior to calling je_ui_00529fa0; no state 2 transition is emitted because all trailing scalar and bitfield assignments are non-throwing. Edge cases: slots +0x3c, +0x40, +0x4a..+0x4b, +0x50, and upper bits 6..31 of +0x38 are deliberately uninitialized here, so modders hooking or subclassing this type should not assume zeroed defaults for those offsets.
 */

#include "je_common.h"

struct Quad04 {
    uint32_t a, b, c, d;
    Quad04() { a = b = c = d = 0; }
};

struct Member1C {
    uint32_t m_a, m_b, m_c;
    Member1C();
};

struct BaseObj {
    Quad04 m_q04;
    uint32_t m_f14;
    uint32_t m_f18;
    Member1C m_1c;

    BaseObj() : m_f14(0), m_f18(0) {}
    virtual ~BaseObj();
};

struct ArrayList {
    void *m_pData;
    uint32_t m_nCount;
    uint32_t m_nCap;
    ArrayList() : m_pData(0), m_nCount(0), m_nCap(0) {}
    ~ArrayList();
};

struct SubObj54 {
    uint32_t m_data;
    SubObj54();
    ~SubObj54();
};

struct sub_00521e70 : public BaseObj {
    uint32_t m_f28;
    ArrayList m_list2c;
    uint32_t m_b0 : 1;
    uint32_t m_b1 : 1;
    uint32_t m_b2 : 1;
    uint32_t m_b3 : 1;
    uint32_t m_b4 : 1;
    uint32_t m_b5 : 1;
    uint32_t m_f3c;
    uint32_t m_f40;
    int32_t m_f44;
    uint8_t m_f48;
    uint8_t m_f49;
    uint16_t m_pad4a;
    uint32_t m_f4c;
    uint32_t m_f50;
    SubObj54 m_obj54;

    sub_00521e70();
    virtual ~sub_00521e70();
};

sub_00521e70::sub_00521e70() {
    m_b0 = 0;
    m_b1 = 1;
    m_b2 = 0;
    m_b3 = 1;
    m_b4 = 1;
    m_b5 = 0;
    m_f28 = 0;
    m_f4c = 0;
    m_f48 = 0;
    m_f44 = -1;
    m_f49 = 4;
}
