// Function: je_game_006671b0
// Address:  0x006671b0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:52:56.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006671b0
/*
 * Notes:
 * Constructor for a companion ExoInput device/control-mapping object (`CExoInputMouseDevice::CExoInputMouseDevice`, `__thiscall`, 0 stack parameters, returns `this` in `eax`), sibling to the larger keyboard/controller state constructor in the same `CExoInput` container. Initializes all 44 (`0x2c`) logical input control slots: for each index `i` in `0..43`, sets `m_anControlBindings[i]` (at `+0xac..+0x15b`) to `-1` (`0xffffffff`, unbound) and fills `m_anControlTypes[i]` (at `+0x15c..+0x20b`) by calling `GetControlType(i)` (`__thiscall`, which classifies control IDs `0..0x2b` into type codes `0`, `1`, `3`, or `4` via a byte-indexed jump table and asserts `"Unrecognized control_id"` if out of range). Following the loop, it zeroes the leading `0xa8`-byte (`168` bytes, `0x2a` dwords) device state buffer `m_aDeviceState` at `+0x0` via `memset`, and initializes `m_nActiveFlags` at `+0xa8` to `0`. Invoked during `CExoInput` construction alongside the keyboard/gamepad device state objects. Compiler codegen: MSVC 7.1 `/O2 /Oi` uses a single walking pointer `edi` initialized to `ebx+0x15c` (indexing `[edi-0xb0]` and `[edi]` with stride 4), aligns the loop header with `lea ecx, [ecx+0]`, lowers `memset(..., 0, 0xa8)` to `xor eax, eax; mov edi, ebx; mov ecx, 0x2a; rep stosd`, and reuses `eax` to zero `[ebx+0xa8]` before returning `this` in `eax`.
 */

#include "je_common.h"
#include <string.h>

class CExoInputMouseDevice {
public:
    unsigned char m_aDeviceState[0xA8];
    int m_nActiveFlags;
    int m_anControlBindings[44];
    int m_anControlTypes[44];

    int GetControlType(int nControlId);
    CExoInputMouseDevice();
};

CExoInputMouseDevice::CExoInputMouseDevice() {
    for (int i = 0; i < 44; ++i) {
        m_anControlBindings[i] = -1;
        m_anControlTypes[i] = GetControlType(i);
    }
    memset(m_aDeviceState, 0, sizeof(m_aDeviceState));
    m_nActiveFlags = 0;
}
