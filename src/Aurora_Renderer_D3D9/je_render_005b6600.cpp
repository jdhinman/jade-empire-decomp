// Function: je_render_005b6600
// Address:  0x005b6600 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:59:30.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6600
/*
 * Notes:
 * Role & Subsystem:
 * AuroraParserExtractToken is an ASCII token-extraction helper in the Aurora D3D9 renderer text parser (Aurora_Renderer_D3D9.cpp, adjacent to sscanf-based float, vector, and string parsers). Shader, material, and ASCII model parsing routines call it to isolate the leading whitespace-delimited token from a text line.
 * 
 * Parameters & Data Structures:
 * - pInput (const char*, [esp+0x4]): Pointer into a null-terminated ASCII string; may be NULL.
 * - g_szTokenBuffer (static char[], VA 0x0076eed8): Module-global static scratch buffer receiving the null-terminated token.
 * - Return value (char*, EAX): Base address of g_szTokenBuffer.
 * 
 * Algorithm & Side Effects:
 * Initializes nLength to 0 and loops while pInput is non-null. Each byte is tested against NUL (0x00), space (0x20), tab (0x09), LF (0x0A), and CR (0x0D); any delimiter exits the loop. Non-delimiter bytes are copied into g_szTokenBuffer[nLength] while incrementing nLength and pInput. On exit, g_szTokenBuffer[nLength] is set to '\0' and g_szTokenBuffer is returned.
 * 
 * Edge Cases & Codegen:
 * NULL input safely yields an empty string at index 0. No bounds check guards nLength, and the shared static buffer makes the helper non-reentrant. Compiled under MSVC 2003 (/O2 /G7) as a leaf __cdecl routine with 16-byte loop alignment, add reg, 1 increments, and a post-increment jne back-edge testing pInput != NULL.
 */

static char g_szTokenBuffer[256];

char* AuroraParserExtractToken(const char* pInput) {
    int nLength = 0;
    while (pInput != 0) {
        char c = *pInput;
        if (c == '\0' || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            break;
        }
        g_szTokenBuffer[nLength] = c;
        nLength++;
        pInput++;
    }
    g_szTokenBuffer[nLength] = '\0';
    return g_szTokenBuffer;
}
