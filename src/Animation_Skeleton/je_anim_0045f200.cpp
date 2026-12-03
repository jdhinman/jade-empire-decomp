// Function: je_anim_0045f200
// Address:  0x0045f200 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:18:37.678Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045f200
/*
 * Notes:
 * Iterates the skeleton node pointer array and refreshes transforms of nodes flagged dirty by their NeedsTransformUpdate predicate. Bounds = primaryCount + secondaryCount, re-read from the batch object every iteration, so a virtual call MAY legally grow/shrink the counts mid-loop (mods can exploit this; do not cache). Vtable contract: NeedsTransformUpdate at +0x90 (slot 36), UpdateNodeTransform at +0x0C (slot 3); both __thiscall. Return: void; nodes array must stay non-NULL when counts > 0; no NULL check on nodes[i] itself — every entry in [0,total) must be a live node pointer.
 */

#include "je_common.h"

struct OdysseySkeletonNode {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void UpdateNodeTransform();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual int NeedsTransformUpdate();
};

struct OdysseySkeletonBatch {
    OdysseySkeletonNode** nodes;
    uint32_t primaryCount;
    uint32_t secondaryCount;

    void sub_0045f200();
};

void OdysseySkeletonBatch::sub_0045f200() {
    for (uint32_t i = 0; i < primaryCount + secondaryCount; ++i) {
        if (nodes[i]->NeedsTransformUpdate()) {
            nodes[i]->UpdateNodeTransform();
        }
    }
}
