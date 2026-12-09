// Function: je_crt_004744f0
// Address:  0x004744f0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:35:36.562Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004744f0
/*
 * Notes:
 * SetScreenFadeAlpha updates the global client application's screen tint alpha, resetting the tint color to full white (1, 1, 1) when `fAlpha == 1.0f`, or preserving the current tint RGB color and applying `fAlpha` otherwise.
 * 
 * Parameters and Data Structures:
 * - `fAlpha` (cdecl stack arg 1, `[esp+0x14]` after `sub esp, 0x10`): single-precision floating-point alpha/intensity value.
 * - `g_pClientApp`: global `CClientApp*` singleton exposing `GetScreenTint(Vector3&, float&)` and `SetScreenTint(const Vector3&, float)`.
 * - Local 16-byte stack frame (`sub esp, 0x10`): `float fPrevAlpha` at `[esp+0x0]` and a shared 12-byte `Vector3` (`vWhite` / `vColor`) at `[esp+0x4..0xF]`.
 * 
 * Algorithm and Side Effects:
 * 1. Compares `fAlpha == 1.0f` on the x87 FPU (`fld 1.0f; fld fAlpha; fucompp; fnstsw ax; test ah, 0x44; jp`).
 * 2. If equal to `1.0f`, constructs `vWhite = (1.0f, 1.0f, 1.0f)` (`0x3F800000`) and calls `g_pClientApp->SetScreenTint(vWhite, 1.0f)`.
 * 3. Otherwise, zero-initializes `vColor = (0.0f, 0.0f, 0.0f)`, queries `g_pClientApp->GetScreenTint(vColor, fPrevAlpha)` to preserve the active RGB color, and invokes `g_pClientApp->SetScreenTint(vColor, fAlpha)`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` overlays the mutually exclusive `Vector3` locals from both branches into the same `[esp+0x4..0xF]` stack region and emits direct `mov DWORD PTR` immediate stores (`0x3F800000` / `0x0`) after pushing the call arguments.
 */

#include "je_common.h"

struct CClientApp {
    void SetScreenTint(const Vector3& vColor, float fAlpha);
    void GetScreenTint(Vector3& vColor, float& fAlpha);
};

extern CClientApp* g_pClientApp;

void SetScreenFadeAlpha(float fAlpha) {
    if (fAlpha == 1.0f) {
        Vector3 vWhite;
        vWhite.x = 1.0f;
        vWhite.y = 1.0f;
        vWhite.z = 1.0f;
        g_pClientApp->SetScreenTint(vWhite, 1.0f);
    } else {
        Vector3 vColor;
        vColor.x = 0.0f;
        vColor.y = 0.0f;
        vColor.z = 0.0f;
        float fPrevAlpha;
        g_pClientApp->GetScreenTint(vColor, fPrevAlpha);
        g_pClientApp->SetScreenTint(vColor, fAlpha);
    }
}
