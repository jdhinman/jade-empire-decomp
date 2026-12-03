// Function: je_game_004b2ac0
// Address:  0x004b2ac0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:36.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2ac0
/*
 * Notes:
 * Implements CExoArrayList<int32_t>::AddUnique(const int32_t& elem) in BioWare_GameLogic.cpp (called by je_game_004b4e90 and je_game_004b4fa0). Struct layout: offset +0x00 holds int32_t* element (4-byte array buffer), and offset +0x04 holds signed int32_t num (element count). ABI and codegen: __thiscall passes this in ECX and const int32_t& elem as a 4-byte stack pointer at [esp+0xc] with ret 0x4 callee cleanup. Rather than breaking on the first match, the loop scans all num entries and increments a match counter (ebx), causing MSVC 2003 /O2 to emit a counted pointer-walking loop aligned with lea ebx, [ebx+0x0]. If count == 0 (or num <= 0, skipping the loop), it calls je_render_005a1c70 (SetSize) with num + 1, then reloads num, element, and *elem—since the non-const call may reallocate element, update num, or alias *elem—and stores *elem at element[num - 1]. Edge cases: empty/non-positive num bypasses the scan and allocates index 0; duplicate values leave the list unmodified; assumes SetSize updates both element and num before returning.
 */

#include "je_common.h"

class CExoArrayList {
public:
    int32_t* element;
    int32_t num;

    void SetSize(int32_t nSize);
    void sub_004b2ac0(const int32_t& elem);
};

void CExoArrayList::sub_004b2ac0(const int32_t& elem) {
    int32_t count = 0;
    for (int32_t i = 0; i < num; i++) {
        if (element[i] == elem) {
            count++;
        }
    }
    if (count == 0) {
        SetSize(num + 1);
        element[num - 1] = elem;
    }
}
