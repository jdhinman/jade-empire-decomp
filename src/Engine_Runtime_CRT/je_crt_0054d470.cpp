// Function: je_crt_0054d470
// Address:  0x0054d470 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:48.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d470
/*
 * Notes:
 * Toggles a one-byte enable flag and, when a parent object pointer is supplied in EDX, notifies an embedded subobject at offset +0x28c. The flag is inverted in place: zero becomes one and any non-zero becomes zero. The notify path converts the new flag into command 0x93 when the flag is now set and 0x94 when it is now clear, then calls the subobject method at 0x005292f0. A null parent skips the notify and only flips the byte, so callers that only want the toggle can pass EDX=0. The parent pointer is not null-checked beyond that test, and the +0x28c subobject is assumed constructed. Mods that hook the 0x93/0x94 commands can intercept the enable/disable side effect without changing the flag byte itself. Because the invert happens before the notify, the command always reflects the post-toggle state rather than the previous one.
 */

#include "je_common.h"

struct ToggleTarget {
    void Apply(int nCode);
};
void __fastcall sub_0054d470(char* pFlag, char* pObj) {
    char bNew = (*pFlag == 0);
    *pFlag = bNew;
    if (pObj)
        ((ToggleTarget*)(pObj + 0x28c))->Apply(bNew ? 0x93 : 0x94);
}
