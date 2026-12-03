// Function: je_game_0067e5d0
// Address:  0x0067e5d0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:11.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0067e5d0
/*
 * Notes:
 * BioWare_GameLogic.cpp __cdecl helper (VA 0x0067E5D0, 146 bytes, called by je_render_0067f320) that classifies the last Bink video playback error reported by binkw32.dll!_BinkGetError@0 into an engine-level error or string-reference code. It queries BinkGetError() via an IAT dllimport call and wraps the returned C-string in a 12-byte local string object (m_sString pointer at offset +0x00, plus 8 bytes of length/capacity metadata at +0x04..+0x08, accounting for the 0x0C-byte local stack frame and MSVC /EHsc fs:0x0 unwind frame). After construction (je_crt_006534b0), it performs an inline null/empty check on offset +0x00 (m_sString == NULL || *m_sString == '\0') and initializes the result to -1 if empty (otherwise 0). Regardless of emptiness, it checks the error text against two substring patterns via the __thiscall member helper je_crt_006538e0 (returning a 32-bit int tested with test eax, eax): the first match maps to 1, and the second match maps to 0x11A44 (72260). Finally, it tears down the SEH state, destroys the local string via je_render_005a1a50, and returns the integer status code in EAX.
 */

#include "je_common.h"

extern "C" __declspec(dllimport) const char* __stdcall BinkGetError();

struct BinkErrorString {
    char* m_sString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BinkErrorString(const char* text);
    ~BinkErrorString();
    int32_t Contains(const char* pattern);
    bool IsEmpty() const { return m_sString == 0 || m_sString[0] == '\0'; }
};

int32_t sub_0067e5d0() {
    int32_t errorCode = 0;
    BinkErrorString errorText(BinkGetError());
    if (errorText.IsEmpty()) {
        errorCode = -1;
    }
    if (errorText.Contains("Error opening")) {
        errorCode = 1;
    } else if (errorText.Contains("Error reading")) {
        errorCode = 0x11a44;
    }
    return errorCode;
}
