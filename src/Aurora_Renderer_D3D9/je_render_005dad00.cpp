// Function: je_render_005dad00
// Address:  0x005dad00 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:18:43.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dad00
/*
 * Notes:
 * Role & Subsystem:
 * CRenderViewport::GetNormalizedSize(float* pfWidth, float* pfHeight) const (Aurora_Renderer_D3D9.cpp) computes the normalized screen-space width and height (in [0, 1] relative to the active display resolution) of a viewport or render-target region from its integer pixel dimensions.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, two output float pointers pfWidth at [ESP+0x04] and pfHeight at [ESP+0x08] on entry, callee cleans 8 bytes via ret 0x8).
 * - CRenderViewport: integer pixel dimensions int m_nWidth at offset +0x0C and int m_nHeight at offset +0x10.
 * - Global display-mode state: signed 16-bit index short g_nCurrentDisplayMode indexing into global array SDisplayMode g_aDisplayModes[] of 10-byte entries (stride 5 * 2 bytes), where short m_nWidth and short m_nHeight are consecutive 16-bit signed fields separated by 2 bytes.
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Converts m_nWidth to floating point and divides by the active display mode's m_nWidth, storing the quotient into *pfWidth; then converts m_nHeight to floating point and divides by the active display mode's m_nHeight, storing the quotient into *pfHeight. Neither output pointer is null-checked, and no divide-by-zero check is performed on the display-mode dimensions.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) allocates a single 4-byte stack temporary via push ecx so it can widen each 16-bit short display dimension via movsx into a 32-bit stack slot and execute x87 fidiv DWORD PTR [esp] (reusing the dead first argument slot [esp+0x8] for the second fidiv). Because writing through *pfWidth may conservatively alias global memory, g_nCurrentDisplayMode is reloaded and multiplied by 10 (lea reg, [eax+eax*4]; [reg*2+addr]) independently for both axes.
 */

struct SDisplayMode {
    short m_nWidth;
    short m_nHeight;
    short m_nBitDepth;
    short m_nRefreshRate;
    short m_nFlags;
};

extern short g_nCurrentDisplayMode;
extern SDisplayMode g_aDisplayModes[64];

struct CRenderViewport {
    int m_nLeft;
    int m_nTop;
    int m_nReserved;
    int m_nWidth;
    int m_nHeight;

    void GetNormalizedSize(float* pfWidth, float* pfHeight) const;
};

void CRenderViewport::GetNormalizedSize(float* pfWidth, float* pfHeight) const {
    *pfWidth = (float)m_nWidth / (float)g_aDisplayModes[g_nCurrentDisplayMode].m_nWidth;
    *pfHeight = (float)m_nHeight / (float)g_aDisplayModes[g_nCurrentDisplayMode].m_nHeight;
}
