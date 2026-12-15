// Function: je_game_00667020
// Address:  0x00667020 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:51:21.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667020
/*
 * Notes:
 * Constructor for an ExoInput device/control-mapping object (`CExoInputDevice::CExoInputDevice`, `__thiscall`, 0 stack parameters, returns `this` in `eax`). Initializes the 44 (`0x2c`) logical input control slots: for each index `i` in `0..43`, it clears `m_anControlBindings[i]` (at `+0x330..+0x3df`) to `-1` (`0xffffffff`, unbound) and populates `m_anControlTypes[i]` (at `+0x3e0..+0x48f`) by calling `GetControlType(i)` (`__thiscall`, which maps control IDs `0..0x2b` to type codes `0`, `1`, `3`, or `4` via a byte-indexed jump table and asserts `"Unrecognized control_id"` on out-of-range indices). After the loop, it zeroes the leading `0x32c` bytes (`812` bytes, `0xcb` dwords) of `m_aDeviceState` starting at `+0x0` via `memset`, and clears `m_nActiveFlags` at `+0x32c` to `0`. Called during input subsystem initialization as part of the `CExoInput` container construction. Compiler codegen: MSVC 7.1 `/O2 /Oi` strength-reduces the parallel array indexing into a single walking pointer `edi` starting at `ebx+0x3e0` (writing `[edi-0xb0]` and `[edi]` with `add edi, 4`), aligns the loop header with `lea ecx, [ecx+0]`, lowers `memset(..., 0, 0x32c)` into `xor eax, eax; mov edi, ebx; mov ecx, 0xcb; rep stosd`, and reuses the zeroed `eax` to clear `[ebx+0x32c]` before returning `this` in `eax`.
 */

#include "je_common.h"
#include <string.h>

class CExoInputDevice {
public:
    unsigned char m_aDeviceState[0x32C];
    int m_nActiveFlags;
    int m_anControlBindings[44];
    int m_anControlTypes[44];

    int GetControlType(int nControlId);
    CExoInputDevice();
};

CExoInputDevice::CExoInputDevice() {
    for (int i = 0; i < 44; ++i) {
        m_anControlBindings[i] = -1;
        m_anControlTypes[i] = GetControlType(i);
    }
    memset(m_aDeviceState, 0, sizeof(m_aDeviceState));
    m_nActiveFlags = 0;
}
