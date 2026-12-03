// Function: je_crt_006dfc40
// Address:  0x006dfc40 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:07:04.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfc40
/*
 * Notes:
 * Verified reconstruction (pattern lane, static-this forwarder). Target is exactly two instructions: materialize a fixed global address into ecx, then jump to a relative target with no return. That pair is the signature of a thiscall member invocation on a statically stored object where the compiler performs a tail call: the class member function is declared but defined elsewhere, the object lives at a fixed image address, and C2 loads the address of that object into ecx as the this pointer and replaces the call with a direct jump because nothing follows it. Modeling the wrapper as a plain extern C free function that references the global leaves the mov ecx,global line unemitted and caps similarity at 50 percent, because only the member-call expression drives ecx assignment; declaring the global as an instance of a plain class and invoking a non-virtual member reproduces both instructions byte-for-byte. The global address and jump displacement are masked by the verification packet so only operand forms constrain the spelling. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local pattern-lane ledger maintained for the Jade Empire special-edition decomp project.
 */

struct Obj { void m(void); };
extern Obj g_obj;
void sub_006dfc40(void)
{
    g_obj.m();
}
