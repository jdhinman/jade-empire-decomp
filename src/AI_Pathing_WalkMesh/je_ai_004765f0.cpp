// Function: je_ai_004765f0
// Address:  0x004765f0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:39:01.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004765f0
/*
 * Notes:
 * Classic intrusive singly-linked list lookup used by the AI code to resolve an entity or behaviour record by 32-bit id. The id is hoisted into ECX before the loop so the comparison is a single memory operand, which is why the listing never reloads the argument inside the body. The guard is a do/while wrapped in a null check rather than a plain while, and that shape is what produces the separate front-guard exit; a plain while loop compiles to a different, shorter branch layout, so the source form must be kept if this function is ever re-derived. Semantically the walk is linear and unsorted, so cost grows with the list; a mod that appends many nodes to one of these lists should expect lookup time to degrade. Because the node's id is at +0xc and next at +0x8, the first eight bytes are an untouched header, most likely a vtable or an embedded key structure; retargeting the compare to those bytes changes what the list is keyed on, and patching the +0x8 stride walks a different chain. Returning the node pointer rather than a payload means callers can mutate the node in place, so this is the natural hook for intercepting per-entity AI state by id.
 */

struct Node {
    unsigned char hdr[0x8];
    Node* next;
    unsigned int id;
};

struct ListX {
    Node* head;
    Node* findById(unsigned int id);
};

Node* ListX::findById(unsigned int id) {
    Node* n = head;
    if (n != 0) {
        do {
            if (n->id == id) {
                return n;
            }
            n = n->next;
        } while (n != 0);
    }
    return 0;
}
