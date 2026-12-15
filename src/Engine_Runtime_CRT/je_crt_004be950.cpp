// Function: je_crt_004be950
// Address:  0x004be950 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:14:55.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004be950
/*
 * Notes:
 * CNWSCreature::GetScaledResourceValue computes a scaled floating-point resource value for a creature object in Engine_Runtime_CRT.cpp. It is invoked from an NWScript VM command handler (at 0x00484CE0) after downcasting a game object via its virtual AsCreature() accessor, and the returned float is pushed directly onto the script virtual machine stack.
 * 
 * Calling convention and layout: __thiscall const member function taking `this` (const CNWSCreature*) in ECX with no stack parameters and returning a 32-bit float on the x87 FPU stack (ST(0)). The function accesses three consecutive float fields on CNWSCreature: m_fMaxResource at +0x488, m_fCurrentResource at +0x48C, and m_fRankScale at +0x490.
 * 
 * Algorithm and invariants: Computes `(m_fCurrentResource / m_fMaxResource) * (float)(int)m_fRankScale * 5.0f`. The rank scale at +0x490 is truncated toward zero to a signed 32-bit integer before being converted back to float and multiplied by the normalized resource ratio and the constant factor 5.0f. Callers must ensure m_fMaxResource (+0x488) is non-zero to avoid IEEE-754 division by zero. The method is pure with no side effects.
 * 
 * Codegen details: Compiled under MSVC 7.1 /O2 /G7 (Pentium 4 tuning). Because of /G7, the `(int)` cast on m_fRankScale is inlined into an 8-byte stack frame using `fnstcw`, `or ah, 0x0C` (round-toward-zero control word), `fldcw`, `fistp`, and `fldcw` restore instead of calling `__ftol2`. Assigning `(float)(int)m_fRankScale` to a local float variable prevents MSVC from folding the subsequent multiplication into `fimul [esp+4]`, reproducing the exact `fild [esp+4]; fmulp st(1), st; fmul 5.0f` sequence.
 */

class CNWSCreature {
public:
    unsigned char m_pad000[0x488];
    float m_fMaxResource;
    float m_fCurrentResource;
    float m_fRankScale;

    float GetScaledResourceValue() const;
};

float CNWSCreature::GetScaledResourceValue() const {
    float fRatio = m_fCurrentResource / m_fMaxResource;
    float fScale = (float)(int)m_fRankScale;
    return fRatio * fScale * 5.0f;
}
