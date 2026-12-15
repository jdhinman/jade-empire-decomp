// Function: je_render_005ff490
// Address:  0x005ff490 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:50:50.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff490
/*
 * Notes:
 * Subsystem / Role:
 * Display mode activation method (`CAuroraDisplayDevice::ApplyDisplaySettings`) in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`). Updates window visibility via virtual dispatch and, when fullscreen mode is enabled, validates and applies the stored Win32 `DEVMODEA` through `USER32!ChangeDisplaySettingsA`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`, 0 stack args): pointer to `CAuroraDisplayDevice`:
 *   - `+0x00`: vtable pointer; slot `+0x24` (index 9) is `SetWindowVisibility(int nTarget, int bVisible)`.
 *   - `+0x04`: `DEVMODEA m_devMode` (148 bytes / `0x94` in MSVC 2003 Win32 headers) storing the target fullscreen display mode.
 *   - `+0xa8`: `int m_bFullScreen` — non-zero when fullscreen display switching is active.
 *   - `+0xb0`: `int m_nWindowHandleOrMode` — display target/window argument passed to vtable slot `+0x24`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual method `this->SetWindowVisibility(m_nWindowHandleOrMode, 1)` (vtable `+0x24`).
 * 2. Checks `m_bFullScreen != 0`. If windowed (`0`), returns immediately.
 * 3. Calls `ChangeDisplaySettingsA(&m_devMode, CDS_TEST)` (`0x2`) to verify hardware support for the requested mode.
 * 4. If the test returns `DISP_CHANGE_SUCCESSFUL` (`0`), calls `ChangeDisplaySettingsA(&m_devMode, CDS_FULLSCREEN)` (`0x4`) to switch the display mode.
 * 
 * Edge Cases & Codegen Notes:
 * - If `CDS_TEST` fails (non-zero return), the fullscreen mode switch is skipped without reporting an error.
 * - MSVC 7.1 `/O2` caches the `ChangeDisplaySettingsA` IAT pointer in `EDI`, advances `ESI` by `+0x4` to `&m_devMode` once, and reuses both `ESI` and `EDI` across both Win32 calls.
 */

#include <windows.h>

class CAuroraDisplayDevice {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void SetWindowVisibility(int nTarget, int bVisible);

    DEVMODEA m_devMode;
    unsigned char m_pad98[16];
    int m_bFullScreen;
    int m_nReservedAC;
    int m_nWindowHandleOrMode;

    void ApplyDisplaySettings();
};

void CAuroraDisplayDevice::ApplyDisplaySettings() {
    SetWindowVisibility(m_nWindowHandleOrMode, 1);
    if (m_bFullScreen != 0) {
        if (ChangeDisplaySettingsA(&m_devMode, CDS_TEST) == DISP_CHANGE_SUCCESSFUL) {
            ChangeDisplaySettingsA(&m_devMode, CDS_FULLSCREEN);
        }
    }
}
