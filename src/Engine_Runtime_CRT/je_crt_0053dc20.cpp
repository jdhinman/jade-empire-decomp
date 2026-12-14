// Function: je_crt_0053dc20
// Address:  0x0053dc20 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:32.983Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053dc20
/*
 * Notes:
 * CScreenDialog::HandleCancel (10 bytes) is a __thiscall UI event callback in the Jade Empire dialog/screen layer that forwards a fixed result code (`-5` / `0xfffffffb`) to `SetDialogResult`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenDialog*` in `ecx`): passed unchanged to `SetDialogResult`.
 * - `nParamA`, `nParamB` (`int`, 8 bytes on stack): unused UI event parameters cleaned up on return via `ret 0x8`.
 * 
 * Algorithm and side effects:
 * - Pushes the sign-extended 8-bit immediate `-5` (`push 0xfffffffb`), invokes `this->SetDialogResult(-5)` (`call`), and returns with `ret 0x8`.
 * 
 * Edge cases and codegen details:
 * - Because `HandleCancel` takes 2 stack parameters (8 bytes) while `SetDialogResult` takes 1 stack parameter (4 bytes), MSVC 7.1 `/O2` cannot tail-call and emits `push -5; call SetDialogResult; ret 0x8` in 10 bytes.
 */

struct CScreenDialog {
    void SetDialogResult(int nResult);
    void HandleCancel(int nParamA, int nParamB);
};

void CScreenDialog::HandleCancel(int nParamA, int nParamB) {
    (void)nParamA;
    (void)nParamB;
    SetDialogResult(-5);
}
