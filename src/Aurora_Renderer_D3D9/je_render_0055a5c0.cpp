// Function: je_render_0055a5c0
// Address:  0x0055a5c0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:35:27.746Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a5c0
/*
 * Notes:
 * CGuiSubtitleOverlay::SetSubtitleText updates the subtitle text label used during Bink movie playback and toggles the subtitle visibility bitfield based on whether the string is non-empty and the client's subtitle display option permits rendering.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CGuiSubtitleOverlay*`, passed in `ECX`):
 *   - `+0xed8` (bitfield word):
 *     - Bit 0 (`m_bActive : 1`): Overlay active flag.
 *     - Bit 1 (`m_bShowSubtitles : 1`, mask `0x2`): Controls whether the subtitle text box is displayed.
 *   - `+0x1058` (`CGuiTextLabel m_TextLabel`): Embedded text control updated via tail-called `SetText(sText)`.
 * - `sText` (`const CExoString&`, `[esp+0x4]`): BioWare string wrapper whose `m_sString` buffer pointer is checked for null and empty string (`'\0'`).
 * - `g_pClientExoApp` (`CClientExoApp*`, global pointer):
 *   - `+0xb8` (`CClientOptions* m_pOptions`): Client options object whose `m_nSubtitleMode` (`+0xc4`) is compared against `1` (`< 1`).
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates `(sText.m_sString && sText.m_sString[0] != '\0' && g_pClientExoApp->m_pOptions->m_nSubtitleMode < 1)`.
 * 2. Writes the resulting boolean into bit 1 of the bitfield at `[this+0xed8]` using an XOR-mask-XOR update (`add eax, eax; xor eax, [ecx+0xed8]; and eax, 2; xor [ecx+0xed8], eax`).
 * 3. Adjusts `this` by `+0x1058` and tail-jumps (`jmp`) directly into `CGuiTextLabel::SetText(sText)` with the original stack parameter preserved.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), the 1-bit `unsigned int` bitfield at bit 1 generates the exact branchless shift-xor-and-xor sequence, and `m_TextLabel.SetText(sText)` is tail-call optimized (`add ecx, 0x1058; jmp <rel>`).
 */

#include "je_common.h"

class CClientOptions {
public:
    unsigned char m_pad00[0xc4];
    int m_nSubtitleMode;
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb8];
    CClientOptions* m_pOptions;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiTextLabel {
public:
    void SetText(const CExoString& sText);
};

class CGuiSubtitleOverlay {
public:
    unsigned char m_pad00[0xed8];
    unsigned int m_bActive : 1;
    unsigned int m_bShowSubtitles : 1;
    unsigned char m_padEDC[0x1058 - 0xedc];
    CGuiTextLabel m_TextLabel;

    void SetSubtitleText(const CExoString& sText);
};

void CGuiSubtitleOverlay::SetSubtitleText(const CExoString& sText) {
    m_bShowSubtitles = (sText.m_sString && sText.m_sString[0] != '\0' &&
                        g_pClientExoApp->m_pOptions->m_nSubtitleMode < 1);
    m_TextLabel.SetText(sText);
}
