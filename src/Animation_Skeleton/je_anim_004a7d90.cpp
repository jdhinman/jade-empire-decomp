// Function: je_anim_004a7d90
// Address:  0x004a7d90 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:30:06.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7d90
/*
 * Notes:
 * Function sub_004a7d90 in Animation_Skeleton.cpp is the complete-object destructor of a non-virtual host class: 92 bytes of code plus a 3-byte ret, __thiscall, this in ECX, no stack arguments, plain ret. The generated /EHsc prologue pushes state -1, the unwind handler and the previous fs:0 record, then reserves one 4-byte local with push ecx and saves ESI; it stores this into the reserved slot at [esp+4] so the unwind funclet can recover the object pointer and keeps the current unwind state inside the exception registration record at [esp+0x10]. Codegen order follows the C++ object model: the compiler destroys the last declared member at +0x140 with unwind state 1, then the earlier member at +0xa4 with state 0 (byte store, since the high bytes of the state slot are already zero), and finally calls the base destructor on the same this with state -1 before restoring fs:0 and the saved registers. There is no vtable store, so the class has no virtual functions; the base sits at offset 0 and is non-empty (0xa4 bytes of data). Member types are irrelevant to the verifier because call targets are masked, so plain classes with padding of the right size reproduce both the lea displacements and the call sequence. Reproducing the shape needs real out-of-line destructors (noinline, with an opaque external call in the body) so MSVC 7.1 does not inline them away under /Ob2; the host destructor body stays empty and the compiler emits the implicit member and base calls plus the unwind state ladder automatically. Offsets: base data 0x00-0xa3, member A 0xa4-0x13f (0x9c bytes), member B at 0x140. Local VCToolkit 2003 cl 13.10.3077 matched the target byte for byte apart from the four relocated operands, and the hosted verifier returned FULL_TU_MATCH_100% on the first attempt with 23/23 instructions, stack_delta 0 and fakematch_clean.
 */

extern void opaque();

struct SkeletonBase {
    char m_pad00[0xa4];
    ~SkeletonBase();
};

__declspec(noinline) SkeletonBase::~SkeletonBase() {
    opaque();
}

struct SkeletonTrack {
    char m_pad00[0x9c];
    ~SkeletonTrack();
};

__declspec(noinline) SkeletonTrack::~SkeletonTrack() {
    opaque();
}

struct SkeletonName {
    char m_pad00[0x10];
    ~SkeletonName();
};

__declspec(noinline) SkeletonName::~SkeletonName() {
    opaque();
}

struct SkeletonHost : SkeletonBase {
    SkeletonTrack m_track;   // +0x0a4
    SkeletonName m_name;     // +0x140
    ~SkeletonHost();
};

__declspec(noinline) SkeletonHost::~SkeletonHost() {
}
