// Function: je_anim_004ff3f0
// Address:  0x004ff3f0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:03:54.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff3f0
/*
 * Notes:
 * Subsystem & Purpose: CSkeletonController::PlayAnimIfDefaultSlot (VA 0x004ff3f0, 25 bytes, 7 instructions, Animation_Skeleton.cpp / character skeleton animation controller, immediately following PlayAnimById at 0x004ff370 and preceding PlayAnim at 0x004ff410) is a sentinel-guarded animation dispatch wrapper that forwards playback requests to vtable slot 12 (+0x30, PlayAnimById) with nFlags = 0 only when the 4th byte parameter equals 0xFF (default/unspecified slot sentinel), returning 0 for any other byte value.
 * 
 * Calling Convention & Registers: Frameless MSVC __thiscall member function taking implicit this (CSkeletonController*) in ECX and four 32-bit stack arguments (0x10 bytes, callee-cleaned via ret 0x10): nAnimId ([esp+0x4]), fSpeed ([esp+0x8]), nBlendParam ([esp+0xc]), and unsigned char nSlotFlag ([esp+0x10]). Returns int in EAX (0 on guard rejection, or the return value of PlayAnimById).
 * 
 * Struct Layout & Vtable Dispatch: Single-inheritance polymorphic class with vtable pointer at +0x00; slot 12 (+0x30) is virtual int PlayAnimById(int nAnimId, float fSpeed, int nBlendParam, int nFlags).
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: Only the low byte of the 4th stack slot ([esp+0x10]) is tested against 0xFF; upper 24 bits are ignored. Writing the early-out guard as if (nSlotFlag != 0xff) return 0; makes cl.exe 13.10 (/O2 /Oy) emit cmp BYTE PTR [esp+0x10], 0xff; je <tail_call> with xor eax, eax; ret 0x10 as the fallthrough, and optimize the matching-frame virtual dispatch into an in-place argument overwrite (mov DWORD PTR [esp+0x10], 0x0) + indirect tail jump (jmp DWORD PTR [eax+0x30]), matching all 7/7 instructions (25/25 bytes, stack_delta=0).
 */

#include "je_common.h"

class CSkeletonController {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual int PlayAnimById(int nAnimId, float fSpeed, int nBlendParam, int nFlags); // +0x30

    int PlayAnimIfDefaultSlot(int nAnimId, float fSpeed, int nBlendParam, unsigned char nSlotFlag);
};

int CSkeletonController::PlayAnimIfDefaultSlot(int nAnimId, float fSpeed, int nBlendParam, unsigned char nSlotFlag) {
    if (nSlotFlag != 0xff) {
        return 0;
    }
    return PlayAnimById(nAnimId, fSpeed, nBlendParam, 0);
}
