// Function: je_render_00599400
// Address:  0x00599400 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:10:50.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599400
/*
 * Notes:
 * CAurTextureAtlas::GetCurrentFrameIndex() const is a 50-byte __thiscall lookup method in Aurora_Renderer_D3D9.cpp that finds the zero-based index of the currently active frame inside a 2D texture-atlas / flipbook grid.
 * 
 * Object Layout (ECX = this):
 * - +0x34: m_ppFrames (pointer to array of CAurTextureFrame* pointers, stride 4 bytes).
 * - +0x4c: m_pCurrentFrame (pointer to the currently active CAurTextureFrame).
 * - +0x96: m_nGridWidth (signed 16-bit grid column count).
 * - +0x98: m_nGridHeight (signed 16-bit grid row count).
 * 
 * Algorithm & Edge Cases:
 * Computes the total number of grid cells as m_nGridHeight * m_nGridWidth (sign-extended to 32-bit int) and scans m_ppFrames[0 .. total-1] for a pointer match against m_pCurrentFrame. Returns the matching index i immediately on hit, or 0 if no frame matches or if the grid product is <= 0. Note that returning 0 on miss makes a missing frame indistinguishable from index 0.
 * 
 * Codegen Notes:
 * Writing the loop bound directly as i < m_nGridHeight * m_nGridWidth (rather than pre-storing in a separate local) causes MSVC 7.1 (/O2 /Oy /G7) to keep EAX reserved for i, allocate ESI for movsx esi, WORD PTR [ecx+0x96], align the loop with mov edi, edi, and emit add eax, 1, matching all 19 instructions with zero stack frame.
 */

#include "je_common.h"

class CAurTextureFrame;

class CAurTextureAtlas {
public:
    unsigned char m_pad00[0x34];
    CAurTextureFrame** m_ppFrames;
    unsigned char m_pad38[0x14];
    CAurTextureFrame* m_pCurrentFrame;
    unsigned char m_pad50[0x46];
    int16_t m_nGridWidth;
    int16_t m_nGridHeight;

    int GetCurrentFrameIndex() const;
};

int CAurTextureAtlas::GetCurrentFrameIndex() const {
    for (int i = 0; i < m_nGridHeight * m_nGridWidth; ++i) {
        if (m_ppFrames[i] == m_pCurrentFrame) {
            return i;
        }
    }
    return 0;
}
