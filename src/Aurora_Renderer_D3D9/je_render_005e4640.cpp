// Function: je_render_005e4640
// Address:  0x005e4640 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:45:57.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4640
/*
 * Notes:
 * SubmitRenderText (Aurora_Renderer_D3D9.cpp, VA 0x005E4640) is a free `__cdecl` helper that forwards a non-empty C-string along with its computed length to the currently active renderer text/logging stream object.
 * 
 * Parameters:
 * - `sText` (const char*, `[esp+4]`): null-terminated ASCII string to submit.
 * - `nFlags` (int, `[esp+8]`): formatting/attribute flags forwarded to `WriteText`.
 * - `nChannel` (int, `[esp+12]`): target channel/mode selector forwarded to `WriteText`.
 * 
 * Algorithm and side effects: returns immediately without side effects if `sText` is null or empty (`sText[0] == '\0'`). Otherwise computes the string length via `strlen(sText)`, indexes the global stream pointer array `g_pRenderStreams` (VA 0x0079BE50) using the active stream index `g_nActiveRenderStream` (VA 0x0075ED0C), and invokes `CRenderTextStream::WriteText(sText, nLength, nFlags, nChannel)` (VA 0x005D9AF0) via `__thiscall`.
 * 
 * Edge cases and invariants: safely ignores null and zero-length strings; assumes `g_pRenderStreams` and `g_pRenderStreams[g_nActiveRenderStream]` are initialized whenever non-empty text is submitted.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /Oi /G7): `strlen` is inlined into the pointer-difference loop (`lea esi, [eax+1]; mov cl, [eax]; add eax, 1; test cl, cl; jne; sub eax, esi`) using `add eax, 1` under Pentium 4 tuning (`/G7`). Only `esi` is preserved on the taken branch.
 */

#include "je_common.h"
#include <string.h>

class CRenderTextStream {
public:
    void WriteText(const char* sText, int nLength, int nFlags, int nChannel);
};

extern int g_nActiveRenderStream;
extern CRenderTextStream** g_pRenderStreams;

void SubmitRenderText(const char* sText, int nFlags, int nChannel) {
    if (sText != 0 && sText[0] != '\0') {
        g_pRenderStreams[g_nActiveRenderStream]->WriteText(sText, (int)strlen(sText), nFlags, nChannel);
    }
}
