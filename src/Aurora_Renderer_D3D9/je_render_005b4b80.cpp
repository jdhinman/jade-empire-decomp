// Function: je_render_005b4b80
// Address:  0x005b4b80 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:19:43.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4b80
/*
 * Notes:
 * Semantic role: this tiny Aurora renderer method clears a 16-bit flags/state word located at object offset +0x12a. The object pointer arrives in ECX per the MSVC __thiscall convention for non-static member functions, there are no stack arguments, and the plain ret matches a zero-argument callee-cleaned member. Neighboring state is laid out immediately after this word (a 32-bit flags field sits at +0x12c in sibling accessors), so this clear targets only the low half-word and intentionally leaves adjacent fields untouched. Typing the member as unsigned short is load-bearing: an int or unsigned int member would widen the store to a DWORD and diverge from the target bytes, while a byte member would narrow it. The padding array before the field pins the offset at 0x12a without depending on any base-class layout. The function is a leaf with no calls, no frame, and no side effects beyond the single store, which makes it a safe reset primitive for renderer object state.
 */

struct CAuroraRenderObject
{
    unsigned char m_pad[0x12a];
    unsigned short m_flagsWord;

    void ClearFlagsWord();
};

void CAuroraRenderObject::ClearFlagsWord()
{
    m_flagsWord = 0;
}
