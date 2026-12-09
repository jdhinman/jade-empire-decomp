// Function: je_render_0061d190
// Address:  0x0061d190 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:41:47.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d190
/*
 * Notes:
 * Aurora renderer parameter parser for a sprite/panel-style object. It first forwards the raw parameter line to the base class parser (the one that owns channelscale, distort, speed and friends), then handles only the two arturo geometry keys of this class: arturowidth and arturoheight. Parsing is forward-only - a key never stops the chain, so a line carrying both keys sets both fields, and unknown keys fall through silently. The interesting detail is that the two value strings are not separate members of a clean struct: the packed parameter record keeps each key at a fixed offset measured from the start of the line, so the width value lives at +0xb and the height value at +0xc, one byte apart, and the code simply adds those constants to the incoming pointer. Values are parsed with the shared int tokenizer, which sscanf's a decimal number and otherwise falls back to TRUE/FALSE words, so a text value here writes 1 or 0 into what is later consumed as a float. Both comparisons use _stricmp, making the key names case-insensitive, and the stripped-token helper returns a shared static buffer, so the two calls must stay in order - the pointer handed to _stricmp is only valid until the next call. For modding, this is the hook to add new arturo keys: append another if-block before the final store and keep the same value-offset convention.
 */

#include "je_common.h"

extern "C" {
int _stricmp(const char* a, const char* b);
}

// Parameter-token helpers shared by the whole param parser family.
char* ReadParamToken(char* text);                // sub_5B6600
void  ParseIntToken(const char* text, int* out); // sub_5B66B0

struct CParamBase {
    void ParseParams(char* param);
};

struct CRenderParam : CParamBase {
    char m_pad00[0x38];
    int  m_nWidth;   // +0x38
    int  m_nHeight;  // +0x3c
    void ParseParams(char* param);
};

void CRenderParam::ParseParams(char* param)
{
    CParamBase::ParseParams(param);
    if (_stricmp("arturowidth", ReadParamToken(param)) == 0)
        ParseIntToken(param + 11, &m_nWidth);
    if (_stricmp("arturoheight", ReadParamToken(param)) == 0)
        ParseIntToken(param + 12, &m_nHeight);
}
