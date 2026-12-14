// Function: je_render_0059cff0
// Address:  0x0059cff0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:06:32.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cff0
/*
 * Notes:
 * Forward is a cdecl adapter in front of a thiscall method. The first stack argument is the object and is moved into ecx. The second stack argument is pushed and the callee pops it, which is why this function itself ends in a plain ret. The two arguments are not inspected. Any mod that hooks the cdecl entry point sees the object pointer and the integer argument in that order, then the real work happens in the thiscall target. Both je_render_0059cfb0 and je_render_0059cff0 are this same shape pointing at different callees. Replacing the shim without forwarding both arguments will drop the this pointer or the parameter.
 */

struct CTarget {
    void Method(int nArg);
};

void __cdecl Forward(CTarget* pObj, int nArg)
{
    pObj->Method(nArg);
}
