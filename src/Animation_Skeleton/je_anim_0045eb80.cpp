// Function: je_anim_0045eb80
// Address:  0x0045eb80 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:51:20.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045eb80
/*
 * Notes:
 * Queries a skeletal rig's embedded animation sub-controller at offset +0x234 using full channel mask 0xFF (vtable +0x0C) to obtain the active track target, then samples its 3D Vector3 translation/root-motion vector via vtable +0xB0 into outVec. Note that ResolveTrackTarget(0xFF) is assumed non-null here; custom rig or creature animation controllers must always return a valid fallback track object for mask 0xFF.
 */

#include "je_common.h"

struct OdysseyAnimTrackTarget {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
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
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void SampleDefaultPose(Vector3* outVec);
};

struct OdysseyAnimSubController {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual OdysseyAnimTrackTarget* ResolveTrackTarget(int mask);
};

struct OdysseySkeletonRig {
    uint8_t pad00[0x234];
    OdysseyAnimSubController subController;

    Vector3* sub_0045eb80(Vector3* outVec);
};

Vector3* OdysseySkeletonRig::sub_0045eb80(Vector3* outVec) {
    OdysseyAnimTrackTarget* target = subController.ResolveTrackTarget(0xFF);
    target->SampleDefaultPose(outVec);
    return outVec;
}
