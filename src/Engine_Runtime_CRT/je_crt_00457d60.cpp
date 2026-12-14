// Function: je_crt_00457d60
// Address:  0x00457d60 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:43.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457d60
/*
 * Notes:
 * Function role and subsystem:
 * Virtual destructor `CGameOptionsDialog::~CGameOptionsDialog()` in the engine runtime/UI subsystem (located near options/settings strings `SoundFXVolume`, `MusicVolume`, `MovieVolume`, `VoiceVolume`, `Difficulty`, `Subtitles`, and `Minigame`). It restores the class vtable pointer and decrements a global active-instance reference count, notifying the global application manager when the last instance is destroyed.
 * 
 * Parameters and globals:
 * Uses `__thiscall` with `this` (`CGameOptionsDialog*`) passed in `ecx` and no stack parameters (`ret`).
 * - `this + 0x00`: vtable pointer reset to VA 0x006E7310.
 * - `g_nActiveOptionsDialogs` (VA 0x0076C61C): global 32-bit active dialog counter.
 * - `g_pGameApp` (VA 0x0076C924): global pointer to the game application singleton (`CGameApp*`).
 * 
 * Algorithm and side effects:
 * 1. Writes the `CGameOptionsDialog` vtable address (0x006E7310) into `[ecx]`.
 * 2. Decrements `g_nActiveOptionsDialogs` (`sub DWORD PTR ds:0x76C61C, 0x1`).
 * 3. If the decremented counter is non-zero (`jne`), returns immediately.
 * 4. When the counter reaches zero, loads `g_pGameApp` into `ecx`, pushes two zero arguments (`0, 0`), and invokes `CGameApp::NotifyDialogClosed(0, 0)` (at VA 0x0040BE70).
 * 
 * Edge cases and compiler codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the destructor is frameless and requires no callee-saved registers, using `sub [addr], 1; jne` directly on the global counter before calling the cleanup notification.
 */

class CGameApp {
public:
    void NotifyDialogClosed(int a, int b);
};

extern int g_nActiveOptionsDialogs;
extern CGameApp* g_pGameApp;

class CGameOptionsDialog {
public:
    virtual ~CGameOptionsDialog();
};

CGameOptionsDialog::~CGameOptionsDialog() {
    if (--g_nActiveOptionsDialogs == 0) {
        g_pGameApp->NotifyDialogClosed(0, 0);
    }
}
