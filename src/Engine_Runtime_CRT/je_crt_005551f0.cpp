// Function: je_crt_005551f0
// Address:  0x005551f0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:55.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005551f0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method sub_005551f0 (VA 0x005551f0, 91 bytes, ret 0x4) taking a 32-bit integer value by value. At object offset +0x1E88 sits a 12-byte CExoArrayList<int32_t> (num at +0x00, array_size at +0x04, element pointer at +0x08). The method performs an inlined IndexOf(val) linear scan and exits early if the returned index is >= 0 (hence the characteristic test eax, eax; jge guard after a match, whereas num <= 0 or loop fallthrough jumps directly to the add path). When absent, it passes &val ([esp+0x10]) to CExoArrayList::Add (je_crt_004064a0). If num becomes 1, it calls je_crt_005550e0(1) on this to handle the empty-to-non-empty transition, then unconditionally calls je_crt_00554b20() on this. Edge cases: duplicates are ignored, and negative/zero num skips the scan loop.
 */

#include "je_common.h"

template <typename T>
struct CExoArrayList {
    int32_t num;
    int32_t array_size;
    T* element;

    int32_t IndexOf(T val) const {
        for (int32_t i = 0; i < num; ++i) {
            if (element[i] == val) {
                return i;
            }
        }
        return -1;
    }

    void Add(const T& val);
};

struct CSomeSystem {
    uint8_t pad0[0x1e88];
    CExoArrayList<int32_t> m_list;

    void sub_005551f0(int32_t val);
    void fn_5550e0(int32_t flag);
    void fn_554b20();
};

void CSomeSystem::sub_005551f0(int32_t val) {
    if (m_list.IndexOf(val) < 0) {
        m_list.Add(val);
        if (m_list.num == 1) {
            fn_5550e0(1);
        }
        fn_554b20();
    }
}
