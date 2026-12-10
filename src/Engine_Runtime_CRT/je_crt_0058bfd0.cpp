// Function: je_crt_0058bfd0
// Address:  0x0058bfd0 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:15:46.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058bfd0
/*
 * Notes:
 * CGuiMouseManager::SetPointerPosition (VA 0x0058bfd0, 273 bytes) updates the GUI mouse pointer coordinates in virtual 640x480 GUI space (__thiscall, `ret 0xc`), optionally synchronizes the OS hardware pointer position scaled to the active display resolution, and updates the pointer overlay control's bounding rectangle.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CGuiMouseManager*`:
 *   - `+0xab8`: embedded `CGuiPointerControl m_PointerControl` (vtable at `+0xab8` with `SetRect` at `+0x04`; 16-byte `CGuiRect m_Rect` at `+0xabc`)
 *   - `+0x16e4`: `uint8_t m_bSyncHardwarePointer` (one-shot flag enabling Win32 hardware pointer sync; cleared to `0` at the end of the call)
 *   - `+0x2498`: `int32_t m_nPointerX` (virtual 640-wide X coordinate)
 *   - `+0x249c`: `int32_t m_nPointerY` (virtual 480-tall Y coordinate)
 *   - `+0x24a0`: `int32_t m_bPointerVisible` (always set to `1`)
 * - `nX`, `nY` (`[esp+0x4]`, `[esp+0x8]`): new coordinates (absolute) or delta offsets (relative).
 * - `bAbsolute` (`[esp+0x0c]`): when `0`, adds `(nX, nY)` to `(m_nPointerX, m_nPointerY)`; when non-zero, replaces them directly.
 * - Globals: `g_nScreenWidth` (0x0075b3b0, default 640), `g_nScreenHeight` (0x0075b3b4, default 480).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nRelative = (bAbsolute == 0)`, sets `m_bPointerVisible = 1`, and updates `m_nPointerX = m_nPointerX * nRelative + nX` and `m_nPointerY = m_nPointerY * nRelative + nY` branchlessly.
 * 2. If `m_bSyncHardwarePointer != 0`, scales `(m_nPointerX, m_nPointerY)` from 640x480 to `(g_nScreenWidth, g_nScreenHeight)` using `1.0f / 640.0f` (`0.0015625f`) and `1.0f / 480.0f` (`0.002083333f`) and invokes the imported USER32.dll pointer-position API (VA 0x006e125c).
 * 3. Copies `m_PointerControl.m_Rect` into a 16-byte stack temporary `rcPointer`, updates `m_nLeft = m_nPointerX` and `m_nTop = m_nPointerY`, clears `m_bSyncHardwarePointer = 0`, and invokes `(&m_PointerControl)->SetRect(&rcPointer)`.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 `/O2 /G7`, the `(int32_t)` casts from `float` emit inline x87 rounding-control-word sequences (`fnstcw`, `or ah, 0xc`, `fldcw`, `fistp`, `fldcw`) instead of `__ftol2`, matching all 68 instructions verbatim.
 */

#include "je_common.h"
#include <windows.h>

extern int32_t g_nScreenWidth;
extern int32_t g_nScreenHeight;

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

struct CGuiPointerControl {
    virtual void VFunc00();
    virtual void SetRect(const CGuiRect* pRect);

    CGuiRect m_Rect;
};

struct CGuiMouseManager {
    uint8_t m_pad00[0xab8];
    CGuiPointerControl m_PointerControl;
    uint8_t m_padACC[0xc18];
    uint8_t m_bSyncHardwarePointer;
    uint8_t m_pad16E5[0xdb3];
    int32_t m_nPointerX;
    int32_t m_nPointerY;
    int32_t m_bPointerVisible;

    void SetPointerPosition(int32_t nX, int32_t nY, int32_t bAbsolute);
};

void CGuiMouseManager::SetPointerPosition(int32_t nX, int32_t nY, int32_t bAbsolute) {
    int32_t nRelative = (bAbsolute == 0);
    m_bPointerVisible = 1;
    m_nPointerX = m_nPointerX * nRelative + nX;
    m_nPointerY = m_nPointerY * nRelative + nY;

    if (m_bSyncHardwarePointer) {
        SetCursorPos(
            (int32_t)((float)(m_nPointerX * g_nScreenWidth) * (1.0f / 640.0f)),
            (int32_t)((float)(m_nPointerY * g_nScreenHeight) * (1.0f / 480.0f)));
    }

    CGuiRect rcPointer = m_PointerControl.m_Rect;
    rcPointer.m_nLeft = m_nPointerX;
    rcPointer.m_nTop = m_nPointerY;
    m_bSyncHardwarePointer = 0;
    (&m_PointerControl)->SetRect(&rcPointer);
}
