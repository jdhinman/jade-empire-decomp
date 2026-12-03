// Function: je_anim_004a7cd0
// Address:  0x004a7cd0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:26.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7cd0
/*
 * Notes:
 * Purpose: Default __thiscall constructor for the animation skeleton resource class in Animation_Skeleton.cpp (je_anim_004a7cd0 / sub_004a7cd0). It constructs a 0xa0-byte polymorphic resource base class via je_res_00650120, installs the derived class vftable pointer at +0x00, constructs four embedded member subobjects, initializes four 32-bit scalar fields, and returns `this` in EAX.
 * 
 * Struct Layout & Offsets (total initialized span >= 0x154 bytes):
 * - +0x00..+0x9f (0xa0 bytes): Polymorphic base class (vftable ptr at +0x00; base constructor je_res_00650120, non-trivial virtual destructor).
 * - +0xa0 (int32_t): Set to -1 (0xffffffff) in the constructor body (uninitialized handle/index sentinel).
 * - +0xa4..+0x11b (0x78 bytes): Embedded skeleton subobject constructed by je_anim_004a7230; has a non-trivial destructor, advancing the EH unwind state from 0 to 1.
 * - +0x11c..+0x12b (0x10 bytes) and +0x12c..+0x13b (0x10 bytes): Pair of 16-byte resource subobjects constructed by je_res_00654d20; both have trivial destructors, so EH state stays at 1.
 * - +0x13c (int32_t): Set to 1 in the constructor body (default flag/state value).
 * - +0x140..+0x14b (0x0c bytes): 12-byte CRT/container subobject constructed by je_crt_00653480.
 * - +0x14c (int32_t) and +0x150 (int32_t): Zero-initialized (0) in the constructor body.
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /EHsc): Declaring a polymorphic base class with a non-trivial destructor and a derived class with an out-of-line virtual destructor reproduces the exact fs:0x0 SEH frame, `push ecx` + `[esp+0x4]` spill of `this` (`esi`) for unwind funclets, the `mov dword ptr [esp+0x10], 0` state transition followed by the vftable write at `[esi]`, and the optimized `mov byte ptr [esp+0x10], 1` transition after constructing +0xa4. Placing the four scalar assignments in the constructor body (in order +0x13c, +0x14c, +0xa0, +0x150) rather than the member initializer list guarantees they execute after all five constructor calls in the exact target order.
 * 
 * Edge Cases: If je_anim_004a7230 throws, SEH unwinds only the base class (state 0); if je_res_00654d20 or je_crt_00653480 throws, SEH destroys the +0xa4 subobject and then the base class (state 1). No further throws can occur after je_crt_00653480, so fs:0x0 is unlinked directly without resetting the EH state.
 */

#include "je_common.h"

class CResBase {
public:
    CResBase();
    virtual ~CResBase();
    uint8_t m_baseData[0x9c];
};

struct SkeletonPartA {
    SkeletonPartA();
    ~SkeletonPartA();
    uint8_t m_data[0x78];
};

struct SkeletonPartB {
    SkeletonPartB();
    uint8_t m_data[0x10];
};

struct SkeletonPartC {
    SkeletonPartC();
    uint8_t m_data[0x0c];
};

class sub_004a7cd0 : public CResBase {
public:
    sub_004a7cd0();
    virtual ~sub_004a7cd0();

    int32_t m_fieldA0;
    SkeletonPartA m_partA;
    SkeletonPartB m_partB1;
    SkeletonPartB m_partB2;
    int32_t m_field13C;
    SkeletonPartC m_partC;
    int32_t m_field14C;
    int32_t m_field150;
};

sub_004a7cd0::sub_004a7cd0() {
    m_field13C = 1;
    m_field14C = 0;
    m_fieldA0 = -1;
    m_field150 = 0;
}
