// Function: je_render_004a3660
// Address:  0x004a3660 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:14:53.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a3660
/*
 * Notes:
 * Enables or disables Windows accessibility shortcut hotkeys (StickyKeys, ToggleKeys, FilterKeys) during full-screen gameplay (Aurora_Renderer_D3D9.cpp), matching the standard DirectX SDK AllowAccessibilityShortcutKeys helper.
 * 
 * Parameters and Globals:
 * - bAllowKeys (bool, [esp+0x4] / [esp+0x2c] after sub esp, 0x28): true restores the saved startup accessibility settings; false disables shortcut activation hotkeys while preserving any accessibility feature that was already enabled at startup.
 * - g_StartupStickyKeys (STICKYKEYS, 8 bytes at 0x0075b3fc), g_StartupToggleKeys (TOGGLEKEYS, 8 bytes at 0x0075b404), and g_StartupFilterKeys (FILTERKEYS, 24 bytes at 0x0075b40c).
 * - Calls USER32.dll!SystemParametersInfoA (IAT slot 0x006e1260, cached in ESI).
 * 
 * Algorithm and Side Effects:
 * - If bAllowKeys is true, invokes SystemParametersInfoA for SPI_SETSTICKYKEYS (0x3b, size 8), SPI_SETTOGGLEKEYS (0x35, size 8), and SPI_SETFILTERKEYS (0x33, size 0x18) with the saved startup structs.
 * - If bAllowKeys is false, copies each startup struct onto the 0x28-byte stack frame (skOff, tkOff, fkOff). For each feature whose ON flag (bit 0: SKF_STICKYKEYSON / TKF_TOGGLEKEYSON / FKF_FILTERKEYSON) is clear, clears the hotkey and confirmation bits (0x04 | 0x08 -> and al, 0xf3) and applies the modified struct via SystemParametersInfoA.
 * 
 * Compiler Codegen Notes:
 * - Declaring the three Win32 structs via <windows.h> produces the exact 0x28-byte stack layout (skOff at +0x04, tkOff at +0x0c, fkOff at +0x14), dword-by-dword struct copies, ESI-cached IAT pointer, and byte-level test al, 0x1 / and al, 0xf3 bitmasking under MSVC 7.1 (/O2).
 */

#include <windows.h>

extern STICKYKEYS g_StartupStickyKeys;
extern TOGGLEKEYS g_StartupToggleKeys;
extern FILTERKEYS g_StartupFilterKeys;

void AllowAccessibilityShortcutKeys(bool bAllowKeys)
{
    if (bAllowKeys) {
        SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &g_StartupStickyKeys, 0);
        SystemParametersInfoA(SPI_SETTOGGLEKEYS, sizeof(TOGGLEKEYS), &g_StartupToggleKeys, 0);
        SystemParametersInfoA(SPI_SETFILTERKEYS, sizeof(FILTERKEYS), &g_StartupFilterKeys, 0);
    } else {
        STICKYKEYS skOff = g_StartupStickyKeys;
        if ((skOff.dwFlags & SKF_STICKYKEYSON) == 0) {
            skOff.dwFlags &= ~SKF_HOTKEYACTIVE;
            skOff.dwFlags &= ~SKF_CONFIRMHOTKEY;
            SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &skOff, 0);
        }

        TOGGLEKEYS tkOff = g_StartupToggleKeys;
        if ((tkOff.dwFlags & TKF_TOGGLEKEYSON) == 0) {
            tkOff.dwFlags &= ~TKF_HOTKEYACTIVE;
            tkOff.dwFlags &= ~TKF_CONFIRMHOTKEY;
            SystemParametersInfoA(SPI_SETTOGGLEKEYS, sizeof(TOGGLEKEYS), &tkOff, 0);
        }

        FILTERKEYS fkOff = g_StartupFilterKeys;
        if ((fkOff.dwFlags & FKF_FILTERKEYSON) == 0) {
            fkOff.dwFlags &= ~FKF_HOTKEYACTIVE;
            fkOff.dwFlags &= ~FKF_CONFIRMHOTKEY;
            SystemParametersInfoA(SPI_SETFILTERKEYS, sizeof(FILTERKEYS), &fkOff, 0);
        }
    }
}
