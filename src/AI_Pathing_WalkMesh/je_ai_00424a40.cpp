// Function: je_ai_00424a40
// Address:  0x00424a40 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T03:14:34.884Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424a40
/*
 * Notes:
 * Thin forwarding wrapper in the AI pathing code (AI_Pathing_WalkMesh.cpp). The callee is invoked on the sub-object stored as a pointer at this+0x310 (ecx is reloaded from memory right before the call), and the integer at this+0x1E4 is passed as the middle argument. The seven incoming arguments are forwarded by value in order with the config value spliced in fourth; each argument is reloaded from its stack slot after every push, which is why the source is a single return expression with no locals. The callee's eax is returned unchanged, so the function ends with ret 0x1c right after the call.
 */

#include "je_common.h"

struct Child {
    int Call(int a, int b, int c, int d, int e, int f, int g, int h);
};

struct Base {
    char m_pad0[0x1E4];
    int m_f1E4;              // +0x1E4
    char m_pad1[0x310 - 0x1E8];
    Child *m_pChild;         // +0x310

    int Method(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};

int Base::Method(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return m_pChild->Call(a1, a2, a3, m_f1E4, a4, a5, a6, a7);
}
