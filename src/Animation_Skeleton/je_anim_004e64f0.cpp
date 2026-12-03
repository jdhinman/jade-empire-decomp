// Function: je_anim_004e64f0
// Address:  0x004e64f0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:11:57.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e64f0
/*
 * Notes:
 * je_anim_004e64f0 is a frameless animation-skeleton command-flush helper in Animation_Skeleton.cpp. Entry: ECX = skeleton (this), EDX ignored, no stack frame, ESI/EDI pushed, zero CRT or C++ runtime calls - every call is an indirect virtual dispatch, so the vptr is reloaded per call. Flow: (1) virtual getter at vtable+0xcc (slot 51) is queried twice, once to test for a non-null animation target object and once to fetch the value; the target object's virtual at vtable+0xc (slot 3) is then invoked with command id 0xfe (254), and its result is parked in a callee-saved local (EDI). If the getter returns null, the local is zeroed instead. (2) The same getter is tested again; on a non-null target the slot-3 method is invoked with command id 0xff (255), and if that returns non-null, the object's virtual at vtable+0xb8 (slot 46) is called normally. (3) If the slot-0xfe result is non-null, the function tail-calls its slot-0xb8 method (pop EDI, pop ESI, jmp [vtable+0xb8]) so the last update runs with no return path, otherwise it returns via a plain ret. Calling convention: __fastcall-shaped this in ECX, 0 callee-popped args. Assumptions: both classes are single-inheritance with the vptr at offset 0; the skeleton needs 51 vtable slots before the getter, and the animation-target class needs slot 3 (int command) and slot 46 (no-arg update). Modding impact: the two command ids are a sequential flush/advance pair where the 0xfe result is always updated LAST via the tail call - patching vtable slot 0xb8 on the animation-target class (or on the object returned by slot 3) changes this function's observable behavior, and null-guarding means a missing animation object makes the whole body a no-op.
 */

// Function: je_anim_004e64f0
// Address:  0x004e64f0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e64f0

#include "je_common.h"

struct JA_AnimObj;

struct JA_Skeleton {
        virtual void slot00_reserved(); virtual void slot01_reserved(); virtual void slot02_reserved(); virtual void slot03_reserved();
    virtual void slot04_reserved(); virtual void slot05_reserved(); virtual void slot06_reserved(); virtual void slot07_reserved();
    virtual void slot08_reserved(); virtual void slot09_reserved(); virtual void slot10_reserved(); virtual void slot11_reserved();
    virtual void slot12_reserved(); virtual void slot13_reserved(); virtual void slot14_reserved(); virtual void slot15_reserved();
    virtual void slot16_reserved(); virtual void slot17_reserved(); virtual void slot18_reserved(); virtual void slot19_reserved();
    virtual void slot20_reserved(); virtual void slot21_reserved(); virtual void slot22_reserved(); virtual void slot23_reserved();
    virtual void slot24_reserved(); virtual void slot25_reserved(); virtual void slot26_reserved(); virtual void slot27_reserved();
    virtual void slot28_reserved(); virtual void slot29_reserved(); virtual void slot30_reserved(); virtual void slot31_reserved();
    virtual void slot32_reserved(); virtual void slot33_reserved(); virtual void slot34_reserved(); virtual void slot35_reserved();
    virtual void slot36_reserved(); virtual void slot37_reserved(); virtual void slot38_reserved(); virtual void slot39_reserved();
    virtual void slot40_reserved(); virtual void slot41_reserved(); virtual void slot42_reserved(); virtual void slot43_reserved();
    virtual void slot44_reserved(); virtual void slot45_reserved(); virtual void slot46_reserved(); virtual void slot47_reserved();
    virtual void slot48_reserved(); virtual void slot49_reserved(); virtual void slot50_reserved();
    virtual JA_AnimObj* GetAnimState();
};

struct JA_AnimObj {
        virtual void slot00_reserved(); virtual void slot01_reserved(); virtual void slot02_reserved();
    virtual JA_AnimObj* AnimCommand(int command);
        virtual void slot03_reserved(); virtual void slot04_reserved(); virtual void slot05_reserved(); virtual void slot06_reserved();
    virtual void slot07_reserved(); virtual void slot08_reserved(); virtual void slot09_reserved(); virtual void slot10_reserved();
    virtual void slot11_reserved(); virtual void slot12_reserved(); virtual void slot13_reserved(); virtual void slot14_reserved();
    virtual void slot15_reserved(); virtual void slot16_reserved(); virtual void slot17_reserved(); virtual void slot18_reserved();
    virtual void slot19_reserved(); virtual void slot20_reserved(); virtual void slot21_reserved(); virtual void slot22_reserved();
    virtual void slot23_reserved(); virtual void slot24_reserved(); virtual void slot25_reserved(); virtual void slot26_reserved();
    virtual void slot27_reserved(); virtual void slot28_reserved(); virtual void slot29_reserved(); virtual void slot30_reserved();
    virtual void slot31_reserved(); virtual void slot32_reserved(); virtual void slot33_reserved(); virtual void slot34_reserved();
    virtual void slot35_reserved(); virtual void slot36_reserved(); virtual void slot37_reserved(); virtual void slot38_reserved();
    virtual void slot39_reserved(); virtual void slot40_reserved(); virtual void slot41_reserved(); virtual void slot42_reserved();
    virtual void slot43_reserved(); virtual void slot44_reserved();
    virtual void AnimUpdate();
};

extern "C" void __fastcall je_anim_004e64f0(JA_Skeleton* self, void* edx_unused)
{
    JA_AnimObj* held = 0;

    if (self->GetAnimState() != 0) {
        held = self->GetAnimState()->AnimCommand(0xfe);
    } else {
        held = 0;
    }

    if (self->GetAnimState() != 0) {
        JA_AnimObj* cmd = self->GetAnimState()->AnimCommand(0xff);
        if (cmd != 0) {
            cmd->AnimUpdate();
        }
    }

    if (held != 0) {
        held->AnimUpdate();
    }
}
