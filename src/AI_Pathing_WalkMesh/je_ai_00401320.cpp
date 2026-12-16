// Function: je_ai_00401320
// Address:  0x00401320 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:03:03.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401320
/*
 * Notes:
 * CNode::CNode(int value) (AI_Pathing_WalkMesh.cpp, VA 0x00401320, 18 B): tiny __thiscall two-field constructor. this in ECX, one int stack arg (ret 0x4 cleans). Writes constant 4 into field +0x0 (kind/tag discriminator) and the argument into +0x4 (value/index). Decisive codegen detail: the constructor's implicit this-return forces 'mov eax,ecx' at entry, and ECX is then reused to stage the argument, so both stores address memory through EAX. A void setter with the same body lets the allocator pick a different scratch register, so the ctor shape is what makes the bytes match. No calls, no locals, no frame beyond the arg slot. Callers je_crt_0049d1c0/je_crt_004a0020. Register mapping: ecx = this; eax = this (saved); [esp+4] = value argument.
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
