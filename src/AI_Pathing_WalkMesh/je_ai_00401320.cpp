// Function: je_ai_00401320
// Address:  0x00401320 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:03:03.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401320
/*
 * Notes:
 * Tiny __thiscall two-field constructor from AI_Pathing_WalkMesh.cpp: this arrives in ECX, one int argument on the stack, and ret 0x4 cleans it. It writes the constant 4 into field +0x0 (a kind/tag discriminator) and the argument into +0x4 (value or index). The decisive codegen detail is the constructor's implicit this-return: it forces mov eax,ecx at entry, and since ECX is then reused to stage the argument, both stores address memory through EAX. Rewriting the same body as a void setter lets the allocator pick a different scratch register (argument in EAX, stores through ECX), so the constructor shape is what makes the bytes match. No calls, no locals, no stack frame beyond the argument slot.
 */

struct CNode
{
    int m_nKind;
    int m_nValue;

    CNode(int value);
};

CNode::CNode(int value)
{
    m_nKind = 4;
    m_nValue = value;
}
