// Function: je_crt_00518800
// Address:  0x00518800 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:24.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518800
/*
 * Notes:
 * Purpose: Default __thiscall constructor for a derived 0x58-byte engine object (sub_00518800) that inherits a 0x30-byte base subobject (BaseObj) and initializes three 12-byte managed string/resource fields plus a unit 3-float vector.
 * 
 * Struct Layout & Offsets:
 * - +0x00..+0x1c: Eight 32-bit fields zero-initialized by the inlined BaseObj constructor; +0x00 is then set to 1 in the derived constructor body (acting as a derived type/version/active flag).
 * - +0x20..+0x2b: 12-byte subobject constructed via je_crt_006534b0(const char*) with a string literal (e.g. "").
 * - +0x2c: 32-bit field cleared to 0 in BaseObj() before the base subobject finishes construction.
 * - +0x30..+0x3b and +0x3c..+0x47: Two 12-byte subobjects default-constructed via je_crt_00653480().
 * - +0x48..+0x4b: 4-byte field intentionally left uninitialized by this constructor.
 * - +0x4c..+0x57: 3-float vector (Vec3f, likely default scale or RGB multiplier) default-initialized to (0.0f, 0.0f, 0.0f) and then overwritten with (1.0f, 1.0f, 1.0f).
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * - Standard __thiscall constructor receiving `this` in ECX and returning `this` in EAX.
 * - Compiled with /EHsc, producing an fs:0x0 SEH record and 0x10-byte local stack frame: 4 bytes for the `this` spill used by EH unwind funclets and 12 bytes for the temporary Vec3f(1.0f, 1.0f, 1.0f) copied word-by-word via implicit copy assignment.
 * - Keeping +0x00..+0x2c inside BaseObj causes MSVC to emit `mov [esi+0x2c], edi` before advancing the EH state to 0, since the base subobject is only registered for unwinding after its constructor completes. EH state advances to 1 after +0x30 is constructed and does not advance after +0x3c because no potentially throwing calls remain.
 * 
 * Edge Cases & Modding Notes:
 * - If je_crt_00653480 throws during construction of +0x30 or +0x3c, SEH unwinds already-constructed subobjects in reverse order.
 * - Hooks or callers inspecting newly constructed instances must not assume +0x48 is zeroed, and should expect +0x00 == 1 and +0x4c..+0x54 == (1.0f, 1.0f, 1.0f).
 */

#include "je_common.h"

struct CString12 {
    uint32_t m_data[3];
    CString12();
    CString12(const char* s);
    ~CString12();
};

struct Vec3f {
    float x;
    float y;
    float z;
    Vec3f() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3f(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct BaseObj {
    uint32_t m_field00;
    uint32_t m_field04;
    uint32_t m_field08;
    uint32_t m_field0c;
    uint32_t m_field10;
    uint32_t m_field14;
    uint32_t m_field18;
    uint32_t m_field1c;
    CString12 m_str20;
    uint32_t m_field2c;

    BaseObj()
        : m_field00(0)
        , m_field04(0)
        , m_field08(0)
        , m_field0c(0)
        , m_field10(0)
        , m_field14(0)
        , m_field18(0)
        , m_field1c(0)
        , m_str20("")
    {
        m_field2c = 0;
    }
};

class sub_00518800 : public BaseObj {
public:
    CString12 m_str30;
    CString12 m_str3c;
    uint32_t m_field48;
    Vec3f m_vec4c;

    sub_00518800();
};

sub_00518800::sub_00518800()
    : BaseObj()
    , m_str30()
    , m_str3c()
{
    m_field00 = 1;
    m_vec4c = Vec3f(1.0f, 1.0f, 1.0f);
}
