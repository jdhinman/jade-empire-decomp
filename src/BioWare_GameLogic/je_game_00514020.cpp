// Function: je_game_00514020
// Address:  0x00514020 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:22:09.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00514020
/*
 * Notes:
 * CAreaMap::ClampPosition (0x00514020, 148 B) copies an input 3D position vector into an output vector and clamps its X and Y coordinates to the rectangular bounds `[0, m_nWidth]` and `[0, m_nHeight]` while preserving the Z coordinate unchanged.
 * 
 * Parameters & struct offsets:
 * - `__thiscall` taking `(const CVector& vIn, CVector& vOut)` (`ret 0x8`, `this` in `ecx`).
 * - `CAreaMap`: `m_nWidth` (`int`) at `+0x1294` and `m_nHeight` (`int`) at `+0x1298`.
 * - `CVector`: 12-byte `(float x, float y, float z)` with explicit copy constructor `CVector(const CVector&)`.
 * 
 * Algorithm & edge cases:
 * 1. Constructs a temporary copy `CVector(vIn)` on the stack (`sub esp, 0xc`) and assigns all three floats into `vOut`.
 * 2. Converts `m_nWidth` via `fild` and compares against `vOut.x`; if `vOut.x > (float)m_nWidth`, stores `(float)m_nWidth` into `vOut.x`, otherwise pops the x87 stack (`fstp st(0)`).
 * 3. Converts `m_nHeight` via `fild` and clamps `vOut.y` to `(float)m_nHeight` if `vOut.y > (float)m_nHeight`.
 * 4. Clamps `vOut.y` to `0.0f` if `vOut.y < 0.0f`, then clamps `vOut.x` to `0.0f` if `vOut.x < 0.0f`. Because lower-bound clamping runs after upper-bound clamping, negative `m_nWidth`/`m_nHeight` values safely clamp to `0.0f`.
 * 
 * Codegen notes:
 * Constructing a temporary `CVector(vIn)` via a user-defined copy constructor before assigning to `vOut` reproduces the 12-byte stack copy (`sub esp, 0xc`) and shrink-wrapped `push esi`/`pop esi` around the copy, while `(float)m_nWidth` triggers `fild`/`fcom`/`fstp` reuse without reloading `m_nWidth`.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(const CVector& o) : x(o.x), y(o.y), z(o.z) {}
};

struct CAreaMap {
    unsigned char m_pad00[0x1294];
    int m_nWidth;   // +0x1294
    int m_nHeight;  // +0x1298

    void ClampPosition(const CVector& vIn, CVector& vOut);
};

void CAreaMap::ClampPosition(const CVector& vIn, CVector& vOut) {
    vOut = CVector(vIn);

    if (vOut.x > (float)m_nWidth) {
        vOut.x = (float)m_nWidth;
    }
    if (vOut.y > (float)m_nHeight) {
        vOut.y = (float)m_nHeight;
    }
    if (vOut.y < 0.0f) {
        vOut.y = 0.0f;
    }
    if (vOut.x < 0.0f) {
        vOut.x = 0.0f;
    }
}
