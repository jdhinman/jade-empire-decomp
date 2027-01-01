// Function: je_crt_00653e60
// Address:  0x00653e60 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:34:04.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653e60
/*
 * Notes:
 * Thiscall CExoString method with one stack argument and ret 4. It builds a temporary string by calling MakeTemp with a hidden return buffer, assigns that temporary into this through operator=, destroys the temporary by freeing its heap buffer when non-null, and returns this. The destructor is inlined as a null check plus operator delete rather than an out-of-line call. SEH state 0 covers the assignment so a throw still frees the temporary. Modders replacing string assignment must keep the 12-byte CExoString layout: pointer at +0, length at +4, tag at +8. Returning this lets callers chain further string operations. A null temporary buffer skips the free.
 */

#include "je_common.h"
class C53e60 {
public:
    char* m_s;
    unsigned int m_n;
    int m_t;
    C53e60 MakeTemp(void* pArg);
    C53e60& operator=(const C53e60& rhs);
    C53e60* AssignFrom(void* pArg);
    ~C53e60() {
        if (m_s != 0) {
            operator delete(m_s);
        }
    }
};
C53e60* C53e60::AssignFrom(void* pArg) {
    *this = MakeTemp(pArg);
    return this;
}
