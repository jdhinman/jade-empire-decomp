// Function: je_crt_00533610
// Address:  0x00533610 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:08.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533610
/*
 * Notes:
 * Ensure at 0x00533610 lazily creates a 4-byte helper object stored at owner+0x84C. If the slot is already non-null the function returns immediately. On a null slot it calls operator new(4), constructs the helper, and writes the pointer back. Callers in CRT and minigame setup rely on this singleton-per-owner helper. Modders replacing the helper must keep the 4-byte allocation and the +0x84C slot. The method is thiscall with no stack arguments. A throwing constructor unwinds by freeing the new block through the SEH frame.
 */

#include "je_common.h"

class TinyObj {
public:
    TinyObj();
    int m_n;
};

class Owner33610 {
public:
    char pad[0x84c];
    TinyObj* m_pObj;
    void Ensure();
};

void Owner33610::Ensure() {
    if (m_pObj == 0) {
        m_pObj = new TinyObj;
    }
}
