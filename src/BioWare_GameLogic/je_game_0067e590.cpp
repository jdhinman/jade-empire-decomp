// Function: je_game_0067e590
// Address:  0x0067e590 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:55:10.233Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0067e590
/*
 * Notes:
 * Evaluates whether a sorted BioWare combat/cutscene timeline track is active at currentTimeMs: inspects the 20-byte span at m_pSpans[m_nActiveIndex], returning 1 if startTimeMs <= currentTimeMs <= startTimeMs + durationMs. When currentTimeMs exceeds startTimeMs + durationMs, m_nActiveIndex (+0x10) advances by one slot and returns 0, so callers with back-to-back zero-gap spans should be aware that advancement occurs one span per tick.
 */

#include "je_common.h"

struct BioTimelineSpan {
    uint32_t eventType;
    uint32_t targetId;
    uint32_t payload;
    int startTimeMs;
    int durationMs;
};

struct BioTimelineTrack {
    uint32_t vtablePlaceholder;
    uint32_t flags;
    BioTimelineSpan* spans;
    int spanCount;
    int activeIndex;

    int sub_0067e590(int currentTimeMs);
};

int BioTimelineTrack::sub_0067e590(int currentTimeMs) {
    if (activeIndex < spanCount) {
        int start = spans[activeIndex].startTimeMs;
        int end = start + spans[activeIndex].durationMs;
        if (currentTimeMs > end) {
            ++activeIndex;
            return 0;
        }
        if (currentTimeMs >= start) {
            return 1;
        }
    }
    return 0;
}
