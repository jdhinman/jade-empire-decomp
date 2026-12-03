// Function: je_game_00689400
// Address:  0x00689400 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:58:00.906Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00689400
/*
 * Notes:
 * Steps a cyclic BioWare game-logic selection cursor (+0xEC) backwards by stepDelta within a list of m_nItemCount (+0x288) entries, wrapping single-step boundary crossings (next == count -> 0, next == -1 -> count - 1) and ignoring updates when m_nItemCount <= 0. Note that wraparound checks exact equality against count and -1 (designed for unit steps +/-1); modders passing multi-item jumps larger than 1 should clamp modulo m_nItemCount externally.
 */

#include "je_common.h"

struct BioCyclicSelector {
    uint8_t pad00[0xEC];
    int currentIndex;
    uint8_t padF0[0x198];
    int itemCount;

    void sub_00689400(int stepDelta);
};

void BioCyclicSelector::sub_00689400(int stepDelta) {
    int count = itemCount;
    if (count > 0) {
        int next = currentIndex - stepDelta;
        if (next == count) {
            next = 0;
        } else if (next == -1) {
            next = count - 1;
        }
        currentIndex = next;
    }
}
