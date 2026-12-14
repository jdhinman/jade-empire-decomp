// Function: je_crt_0053e470
// Address:  0x0053e470 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:39:40.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e470
/*
 * Notes:
 * GUI input callback (`CGuiSelectionPanel::OnNavigateNext`, `__thiscall` with 2 stack arguments) that handles forward/next selection navigation on a carousel-style selection panel. It pairs directly with the adjacent backward navigation callback at `0x0053E440`, which checks `nDirection == -1` and steps by `-1`.
 * 
 * Parameters and globals:
 * - `this` (`ecx`): `CGuiSelectionPanel*` owning the current index (`+0xD8`), total item count (`+0x40E4`), and child GUI root (`+0x28`).
 * - `int nControlId` (`[esp+0x4]`): unused control or event identifier from the GUI dispatcher signature.
 * - `int nDirection` (`[esp+0x8]`): input direction/state value; only `1` triggers navigation.
 * - `g_pAppManager` (`0x0076C924`): global application manager whose GUI audio subsystem pointer lives at `+0xB4`.
 * 
 * Algorithm and side effects:
 * 1. Compares `nDirection` against `1` before saving `this` in `esi` across calls.
 * 2. When `nDirection == 1`, invokes `g_pAppManager->m_pGuiAudio->PlayGuiSound(4)` (`0x0051BF00`) to play the standard UI navigation click sound.
 * 3. Calls `StepSelection(1)` (`0x0053E3C0`), which wraps the selection index modulo `m_nItemCount`, updates control `0x5F` visibility/state when needed, and commits the new selection via `0x0053E030`.
 * 
 * Edge cases and codegen notes:
 * - Any `nDirection` other than `1` is a no-op and returns cleanly (`ret 0x8`).
 * - MSVC .NET 2003 (`/O2`) schedules `cmp DWORD PTR [esp+0x8], 1` before `push esi; mov esi, ecx; jne` to overlap the argument check with callee-saved register setup.
 */

#include "je_common.h"

class CGuiAudioManager {
public:
    void PlayGuiSound(int nSoundId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb4];
    CGuiAudioManager* m_pGuiAudio;
};

extern CClientExoApp* g_pAppManager;

class CGuiSelectionPanel {
public:
    void StepSelection(int nDelta);
    void OnNavigateNext(int nControlId, int nDirection);
};

void CGuiSelectionPanel::OnNavigateNext(int nControlId, int nDirection) {
    (void)nControlId;
    if (nDirection == 1) {
        g_pAppManager->m_pGuiAudio->PlayGuiSound(4);
        StepSelection(1);
    }
}
