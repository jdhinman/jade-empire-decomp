// Function: je_render_006801b0
// Address:  0x006801b0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:42:57.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006801b0
/*
 * Notes:
 * Role & Subsystem:
 * CMoviePlayer::PlayMovie is the public entry point for starting cutscene/Bink movie playback in the Aurora renderer subsystem. Before opening and decoding the requested movie file, it consults the engine INI configuration to honor the [Render] NoMovies=1 user/debug override.
 * 
 * Parameters & Types:
 * - this (ECX): CMoviePlayer* instance managing movie playback state.
 * - szMovieName (const char*, stack arg 1 at [esp+0x8] after push esi): movie resource name or path forwarded to PlayMovieInternal.
 * - Returns int: -1 when movie playback is disabled via configuration, or the status code returned by PlayMovieInternal.
 * 
 * Algorithm & Side Effects:
 * 1. Calls the __cdecl INI configuration helper GetConfigInt("Render", "NoMovies", 0, 0, 1) (default 0, clamped to [0, 1]).
 * 2. If the returned value is non-zero, skips movie playback entirely and immediately returns -1 without touching any movie player state or file handles.
 * 3. Otherwise, forwards szMovieName to this->PlayMovieInternal(szMovieName) and returns its result directly.
 * 
 * Edge Cases & Invariants:
 * Setting NoMovies=1 under the [Render] section of the engine INI file causes every call to PlayMovie (including intro logos and scripted cutscenes from callers such as 0x40a160, 0x54fed0, 0x55b460, and 0x682de0) to short-circuit cleanly with -1.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall saves this in ESI before pushing the five right-to-left __cdecl arguments (1, 0, 0, "NoMovies", "Render") and cleaning 0x14 bytes via add esp, 0x14. The early-out path encodes -1 using the compact 3-byte or eax, 0xffffffff before pop esi; ret 0x4.
 */

#include "je_common.h"

extern "C" int GetConfigInt(const char* szSection, const char* szKey, int nDefault, int nMin, int nMax);

class CMoviePlayer {
public:
    int PlayMovieInternal(const char* szMovieName);
    int PlayMovie(const char* szMovieName);
};

int CMoviePlayer::PlayMovie(const char* szMovieName) {
    if (GetConfigInt("Render", "NoMovies", 0, 0, 1)) {
        return -1;
    }
    return PlayMovieInternal(szMovieName);
}
