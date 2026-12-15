// Function: je_game_005140c0
// Address:  0x005140c0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:25:08.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005140c0
/*
 * Notes:
 * Converts a 3D virtual GUI coordinate into viewport-relative screen space on the BioWare Aurora GUI viewport manager (CGuiViewport::ConvertVirtualToScreenPosition, __thiscall, 2 stack arguments, ret 0x8).
 * 
 * Parameters and key fields:
 * - pInPos (const CVector*): input virtual-space position (x, y, z).
 * - pOutPos (CVector*): output screen-space position written in place.
 * - this+0xD8 (SViewportRect m_ViewportRect): 16-byte integer rectangle {nLeft, nTop, nRight, nBottom} defining the active screen viewport origin and bounds.
 * - this+0x1288 (float m_fScale): uniform scale factor mapping virtual GUI units to screen pixels.
 * - this+0x1294 / this+0x1298 (int m_nVirtualWidth / m_nVirtualHeight): virtual coordinate bounds used by the callee ClampVirtualPosition.
 * 
 * Algorithm and side effects:
 * 1. Copies m_ViewportRect (16 bytes) by value onto the stack before invoking ClampVirtualPosition(pInPos, pOutPos), which copies *pInPos into *pOutPos and clamps x to [0, m_nVirtualWidth] and y to [0, m_nVirtualHeight].
 * 2. Scales all three components of *pOutPos by m_fScale via an inline CVector::operator*(float) returning a temporary CVector by value and assigning it back to *pOutPos.
 * 3. Adds (float)viewport.nLeft to pOutPos->x and (float)viewport.nTop to pOutPos->y; pOutPos->z is scaled by m_fScale without an offset.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2):
 * Because ClampVirtualPosition is defined in the same translation unit immediately above this method and does not modify ECX, the compiler tracks ECX preservation across the call and reads m_fScale directly via [ecx+0x1288] without spilling `this` to a callee-saved register. The 0x1c-byte frame holds the 12-byte CVector temporary at [esp+0x00] and the 16-byte SViewportRect copy at [esp+0x0c].
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator*(float fScale) const {
        return CVector(x * fScale, y * fScale, z * fScale);
    }
};

struct SViewportRect {
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
};

class CGuiViewport {
public:
    unsigned char m_pad00[0xD8];
    SViewportRect m_ViewportRect;
    unsigned char m_padE8[0x1288 - 0xE8];
    float m_fScale;
    unsigned char m_pad128C[0x1294 - 0x128C];
    int m_nVirtualWidth;
    int m_nVirtualHeight;

    __declspec(noinline) void ClampVirtualPosition(const CVector* pInPos, CVector* pOutPos);
    void ConvertVirtualToScreenPosition(const CVector* pInPos, CVector* pOutPos);
};

__declspec(noinline) void CGuiViewport::ClampVirtualPosition(const CVector* pInPos, CVector* pOutPos) {
    CVector vPos = *pInPos;
    *pOutPos = vPos;
    if (pOutPos->x > (float)m_nVirtualWidth) {
        pOutPos->x = (float)m_nVirtualWidth;
    }
    if (pOutPos->y > (float)m_nVirtualHeight) {
        pOutPos->y = (float)m_nVirtualHeight;
    }
    if (pOutPos->y < 0.0f) {
        pOutPos->y = 0.0f;
    }
    if (pOutPos->x < 0.0f) {
        pOutPos->x = 0.0f;
    }
}

void CGuiViewport::ConvertVirtualToScreenPosition(const CVector* pInPos, CVector* pOutPos) {
    SViewportRect viewport = m_ViewportRect;
    ClampVirtualPosition(pInPos, pOutPos);
    *pOutPos = (*pOutPos) * m_fScale;
    pOutPos->x += (float)viewport.nLeft;
    pOutPos->y += (float)viewport.nTop;
}
