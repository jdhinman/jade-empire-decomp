// Function: je_anim_00453720
// Address:  0x00453720 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:58.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00453720
/*
 * Notes:
 * Skeleton/creature animator dispatch guard (Animation_Skeleton.cpp, VA 0x00453720).
 * 
 * Purpose: this is the small entry point that gates every queued animation request. It reads the global manager object, follows the +0xA0 pointer to its inner scheduler, and bails out immediately when the scheduler's unsigned request counter at +0x1EC is zero. Only then does it resolve the caller-supplied handle through Find(id) and forward the second argument to the resolved node's interface object at offset +0x04. Returning 1 means "request accepted", returning 0 means "no scheduler / unknown handle".
 * 
 * Inputs: a0 is the animation handle/id passed to Find(); a1 is an opaque payload forwarded verbatim to IFace::Apply. The function is __thiscall-shaped (ret 0x8, two stack arguments) but the manager is reached through a global rather than through this, so the incoming ECX stays live only to serve the unqualified member call Find(a0).
 * 
 * Invariants and edge cases: the +0x1EC comparison is unsigned (ja, not jg), so a negative request count would be treated as huge and pass the guard; the counter is expected to be monotonic. If Find returns null nothing is forwarded and the result stays 0. The counter is read before the lookup, so a concurrent decrement can still let one stale request through.
 * 
 * Compiler notes (MSVC 7.1, cl 13.10.3077, /O2 /G7): the boolean result lives in ESI and the failure branch jumps straight into the shared tail (mov esi,1 / mov eax,esi) instead of duplicating an epilogue; the guard block before Find keeps its own xor eax,eax / pop esi / ret 0x8. The default /G2 pass renders the zero immediate differently and only reaches 95.45%, the /G7 tuning pass reproduces the target byte for byte. Twenty-two instructions, stack delta 0.
 */

struct GlobalInner { unsigned char pad[0x1ec]; unsigned field1EC; };
struct GlobalOuter { unsigned char pad[0xa0]; GlobalInner* inner; };
GlobalOuter* g_globalOuter = 0;

struct IFace {
    void Apply(int v);
};

struct Node { int f0; IFace* iface; };

struct Host {
    Node* Find(int id);
    int Run(int a0, int a1);
};

int Host::Run(int a0, int a1) {
    int result = 0;
    if (g_globalOuter->inner->field1EC <= 0)
        return 0;
    Node* n = Find(a0);
    if (n) {
        n->iface->Apply(a1);
        result = 1;
    }
    return result;
}
