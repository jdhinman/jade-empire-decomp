// Function: je_render_00611150
// Address:  0x00611150 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:09:13.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611150
/*
 * Notes:
 * Purpose: constructor of a small plain-old-data render-parameter structure inside Aurora_Renderer_D3D9.cpp, called from the game-side renderer setup (je_game_004ad960) when a render context is created. ABI: implicit __thiscall — this pointer arrives in ECX, no stack arguments, no frame, no local buffer, and EAX still holds the object pointer when ret fires (return-this behaviour of the ctor). There are no branches, no calls and no floating-point instructions, so replicating it in any language is trivial. Field layout by offset in bytes: +0x00 a clear/dirty-state flag forced to zero; +0x20 through +0x3c eight dwords zeroed (instance counters or state bitfields); +0x40..+0x4c a quarter-scale factor of 0.25f (identity defaults of a 4-lane factor, e.g. RGBA dims); +0x50 and +0x54 are seeded from two engine-level global floats, so they follow global engine settings rather than fixed constants; +0x58 and +0x5c are blend weights 0.2f and 0.5f; +0x60 is an integer selector value of 4 (a level-of-detail or pass index); +0+0x64 is 1.0f full strength; +0x68 a final off flag. Modding invariants: keep the struct layout and these default values intact, otherwise renderer tuning silently drifts; the two globals are the only inputs, so patches to them propagate automatically. The bytes at +0x04..+0x1f are intentionally untouched by this constructor — those fields belong to other members of the same object and are set by a different initialiser.
 */

extern float g_render_GlobalA;
extern float g_render_GlobalB;

struct CAurInitVars {
    char  m_b0000;
    int   m_n04, m_n08, m_n0c, m_n10, m_n14, m_n18, m_n1c;
    int   m_n20, m_n24, m_n28, m_n2c, m_n30, m_n34, m_n38, m_n3c;
    float m_f40, m_f44, m_f48, m_f4c;
    float m_f50, m_f54, m_f58, m_f5c;
    int   m_i60;
    float m_f64;
    char  m_b68;
    CAurInitVars();
};

CAurInitVars::CAurInitVars()
{
    m_n28 = 0;
    m_n2c = 0;
    m_n30 = 0;
    m_n34 = 0;
    m_n38 = 0;
    m_n3c = 0;
    m_b0000 = 0;
    m_n20 = 0;
    m_n24 = 0;
    m_f50 = g_render_GlobalA;
    m_f54 = g_render_GlobalB;
    m_b68 = 0;
    m_f58 = 0.2f;
    m_f40 = 0.25f;
    m_f44 = 0.25f;
    m_f48 = 0.25f;
    m_f4c = 0.25f;
    m_f5c = 0.5f;
    m_i60 = 4;
    m_f64 = 1.0f;
}
