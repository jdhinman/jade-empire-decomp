// Function: je_crt_006446b0
// Address:  0x006446b0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:20.711Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006446b0
/*
 * Notes:
 * Purpose: This function is MSVC .NET 2003 (Dinkumware STL) std::list<T>::_Incsize(size_type _Count) instantiated for a 36-byte value type (e.g. a rendering/list record called from je_render_00646440). It guards against element count overflow before incrementing the container's cached size.
 * 
 * Struct Layout & Offsets (32-bit x86 MSVC 7.1 std::list<T>):
 * - +0x00 (4 bytes): allocator base storage (_Alnod/_Alptr/_Alval padded to 4 bytes).
 * - +0x04 (4 bytes): _Myhead sentinel node pointer.
 * - +0x08 (4 bytes): _Mysize cached element count (size_t / uint32_t).
 * 
 * ABI & Codegen Rationale:
 * - Non-static member function uses __thiscall (this in ECX, single size_t argument count on stack, callee cleans 4 bytes via ret 0x4).
 * - max_size() evaluates (size_t)(-1) / 36 = 0x071C71C7 (119,304,647). The unsigned overflow check computes (0x071C71C7 - _Mysize) in ESI and branches to the fast path on jae (no overflow), adding count to _Mysize at [ecx+0x8].
 * - Under /EHsc, constructing the temporary std::string (0x1C bytes, inlined SSO init with _Myres=15, _Mysize=0, _Bx._Buf[0]=0 followed by assign(..., 0x10) at je_render_00626400) and std::length_error (0x28 bytes, via logic_error ctor je_render_006264f0 and vtable override) allocates a 0x44-byte local frame with a standard fs:0x0 SEH unwind frame (state -1 -> 0) before calling _CxxThrowException (je_crt_006b4c4e).
 * 
 * Edge Cases:
 * - Uses subtraction (max_size() - m_size < count) rather than addition (m_size + count > max_size()) so large count values near UINT_MAX cannot wrap around and bypass the length check.
 * - If count == 0 and m_size <= max_size(), the check succeeds and m_size is unchanged; if m_size already exceeded max_size(), unsigned underflow could wrap, which STL invariants prevent.
 */

#include "je_common.h"
#include <stdexcept>

struct ListEntry36 {
    uint32_t data[9];
};

struct StdListLike {
    uint32_t m_allocator;
    void* m_head;
    size_t m_size;

    size_t max_size() const {
        return static_cast<size_t>(-1) / sizeof(ListEntry36);
    }

    void sub_006446b0(size_t count);
};

void StdListLike::sub_006446b0(size_t count) {
    if (max_size() - m_size < count) {
        throw std::length_error("list<T> too long");
    }
    m_size += count;
}
