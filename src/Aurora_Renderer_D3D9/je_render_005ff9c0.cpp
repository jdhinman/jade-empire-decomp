// Function: je_render_005ff9c0
// Address:  0x005ff9c0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:08:03.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff9c0
/*
 * Notes:
 * Forward is a cdecl adapter in the renderer. The object pointer is the first stack argument and is moved into ecx. The integer is the second stack argument and is pushed for the callee. The callee is thiscall and pops that one argument, so this function ends in a plain ret and does not add to esp. Hooking the cdecl symbol sees both values before the real method runs. Dropping the object pointer calls the method with a garbage this. Dropping the integer leaves the callee popping the return address. The same shape appears as several nearby 15-byte functions; each one forwards to a different method. The shim itself does not branch and does not touch the object.
 */

struct CTarget {
    void Method(int nArg);
};

void __cdecl Forward(CTarget* pObj, int nArg)
{
    pObj->Method(nArg);
}
