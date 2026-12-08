// Function: je_ai_00476510
// Address:  0x00476510 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T23:14:18.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476510
/*
 * Notes:
 * CNodeRef is a compact intrusive bookkeeping record used by the AI pathing code: two 16-bit flag/state words at +0 and +2, a 32-bit index at +4, a 32-bit owner handle at +8, and a 32-bit next-link at +0xc initialised to -1 as an end-of-list sentinel (the struct is exactly 16 bytes, naturally aligned). The constructor is __thiscall with no stack arguments: ECX carries this on entry, and because a constructor must return the object pointer the compiler emits mov eax,ecx first, then reuses ECX itself as the zero constant (xor ecx,ecx). That is why every zero field is a register store (mov WORD/DWORD PTR [eax+off],cx/ecx) while the -1 field is a direct immediate store (mov DWORD PTR [eax+0xc],0xffffffff). The function is frameless: no prologue, no locals, plain ret. Anyone modding this struct must keep the two short fields short: widening them to int changes the whole store sequence and breaks the match.
 */

struct CNodeRef
{
    unsigned short m_nFlags;   // +0x0
    unsigned short m_nState;   // +0x2
    unsigned int   m_nIndex;   // +0x4
    unsigned int   m_nOwner;   // +0x8
    int            m_nNext;    // +0xc

    CNodeRef();
};

CNodeRef::CNodeRef()
{
    m_nFlags = 0;
    m_nState = 0;
    m_nIndex = 0;
    m_nOwner = 0;
    m_nNext = -1;
}
