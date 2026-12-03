// Function: je_render_005dd770
// Address:  0x005dd770 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:22:48.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd770
/*
 * Notes:
 * Purpose: allocates a 0x78-byte render node, either blank or initialised from an existing source object. Callers are runtime and UI code (je_crt_00526a30, je_crt_00526ad0, je_crt_00526b70, je_ui_005271c0), which suggests a clone-or-create helper for UI render elements. Inputs: source pointer on the stack (cdecl, caller pops). Output: the new node in EAX, or 0 if allocation failed; no exception escapes with a leaked block, because the EH frame deletes the memory if either constructor throws. Invariants: sizeof(RenderNode) is 0x78; null source means default construction, not a copy of null. Compiler note: MSVC .NET 2003 merges the two identical new-expressions into one allocation before the branch, so the source code has two `new` expressions but the binary has one call to operator new; writing a single allocation with placement construction would not produce this shape as cleanly.
 */

#include "je_common.h"

struct RenderNode {
    uint32_t m_words[0x1e];
    RenderNode();
    RenderNode(void* source);
};

RenderNode* __cdecl sub_005dd770(void* source)
{
    if (source == 0) {
        return new RenderNode();
    }
    return new RenderNode(source);
}
