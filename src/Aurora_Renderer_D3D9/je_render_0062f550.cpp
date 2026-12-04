// Function: je_render_0062f550
// Address:  0x0062f550 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:18:17.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f550
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp list-adjacency helper: given two linked-list nodes a and b, walk the chain starting at a->next and, for every node p, scan the chain starting at b->next; return 1 in AL on the first node that appears in both chains, 0 when a's chain ends. Both head nodes themselves are excluded (the walk starts at ->next on both sides). Struct: a small object whose next pointer sits at +0x64 (char pad[0x64] then RenderNode* next). ABI: two pointer args on the stack, __stdcall-style callee cleanup (ret 0x8); returns a byte flag in AL. Register map: arg0 enters ecx only as a transient immediately consumed by mov edx,[ecx+0x64] (edx = outer walker), b is loaded into esi after push esi because it is re-read every outer iteration (q = b->next reload in the body), ecx is then reused as the inner walker over b's chain, and al carries the found flag (xor al,al, mov al,1, test al,al). The caller je_render_0062f950 pushes the +0x44 fields of two renderer objects, calls this helper with this in edi, and tests the returned byte: when the chains intersect it returns null without taking a reference, otherwise it bumps the object's +0x10 refcount - i.e. this helper guards against linking / referencing an object that is already reachable through the same chain.
 */

#include "je_common.h"

struct RenderNode {
    char _pad[0x64];
    RenderNode* next;
};

uint8_t __stdcall je_render_0062f550(RenderNode* a, RenderNode* b) {
    unsigned char found = 0;
    RenderNode* p = a->next;
    do {
        if (p == 0) break;
        RenderNode* q = b->next;
        while (found == 0 && q != 0) {
            if (q == p) {
                found = 1;
                break;
            }
            q = q->next;
        }
        p = p->next;
    } while (!found);
    return found;
}
