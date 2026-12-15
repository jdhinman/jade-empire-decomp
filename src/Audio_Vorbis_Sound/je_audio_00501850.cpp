// Function: je_audio_00501850
// Address:  0x00501850 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:20:45.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00501850
/*
 * Notes:
 * RemoveMusicTrack removes the first matching CResRef entry from the global stacked background music list, shifts subsequent entries down, and either stops stacked music (if empty) or starts the new top track (if the previously active top entry was removed).
 * 
 * Parameters & Global State:
 * - `CResRef* pResRef` (`[esp+0x18]`, `__cdecl`): pointer to the 16-byte BioWare resource reference identifying the music track to remove.
 * - `g_nMusicStackCount`: active number of entries in the music stack.
 * - `g_aMusicStackResRefs[]`: parallel array of 16-byte `CResRef` track identifiers.
 * - `g_aMusicStackFlags[]`: parallel array of 32-bit playback flags/parameters corresponding to each stacked track.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `pResRef->IsValid()`; returns immediately if invalid.
 * 2. Scans `i = 0 .. g_nMusicStackCount - 1` comparing `g_aMusicStackResRefs[i] == *pResRef`.
 * 3. On the first match, records `bRemovedTop = 1` if `i == g_nMusicStackCount - 1`, shifts `g_aMusicStackResRefs[j] = g_aMusicStackResRefs[j + 1]` and `g_aMusicStackFlags[j] = g_aMusicStackFlags[j + 1]` for `j = i .. g_nMusicStackCount - 2`, decrements `g_nMusicStackCount`, and breaks out of the search loop.
 * 4. After the loop, if `g_nMusicStackCount == 0`, calls `StopStackedMusic()`. Otherwise, if `bRemovedTop != 0`, calls `PlayStackedMusic(&g_aMusicStackResRefs[g_nMusicStackCount - 1], g_aMusicStackFlags[g_nMusicStackCount - 1])`.
 * 
 * Compiler Codegen Notes:
 * `CResRef::operator=(const CResRef&)` returns a 16-byte `CResRef` by value, causing MSVC 7.1 `/O2 /G7` to allocate a 16-byte stack temporary (`sub esp, 0x10`) for the hidden `sret` pointer, shrink-wrap `esi` inside the `g_nMusicStackCount > 0` branch, and emit `add reg, 1` loop increments.
 */

class CResRef {
public:
    char m_resRef[16];

    int IsValid() const;
    int operator==(const CResRef& rOther) const;
    CResRef operator=(const CResRef& rOther);
};

extern int g_nMusicStackCount;
extern CResRef g_aMusicStackResRefs[16];
extern int g_aMusicStackFlags[16];

extern void __cdecl StopStackedMusic();
extern void __cdecl PlayStackedMusic(CResRef* pResRef, int nFlag);

void __cdecl RemoveMusicTrack(CResRef* pResRef) {
    if (!pResRef->IsValid()) {
        return;
    }

    int bRemovedTop = 0;
    for (int i = 0; i < g_nMusicStackCount; ++i) {
        if (g_aMusicStackResRefs[i] == *pResRef) {
            if (i == g_nMusicStackCount - 1) {
                bRemovedTop = 1;
            }
            for (int j = i; j < g_nMusicStackCount - 1; ++j) {
                g_aMusicStackResRefs[j] = g_aMusicStackResRefs[j + 1];
                g_aMusicStackFlags[j] = g_aMusicStackFlags[j + 1];
            }
            --g_nMusicStackCount;
            break;
        }
    }

    if (g_nMusicStackCount == 0) {
        StopStackedMusic();
    } else if (bRemovedTop) {
        PlayStackedMusic(&g_aMusicStackResRefs[g_nMusicStackCount - 1], g_aMusicStackFlags[g_nMusicStackCount - 1]);
    }
}
