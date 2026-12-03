// Function: je_anim_004fae20
// Address:  0x004fae20 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:14.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fae20
/*
 * Notes:
 * Animation_Skeleton.cpp __thiscall method (VA 0x004FAE20, 158 bytes, 42 instructions, ret 0x4 with one unused 4-byte stack parameter) on an AnimationSkeleton instance (this in esi, vtable pointer at +0x00). Constructs a 12-byte RAII local ResourceHandle at [esp+0x4] (local_frame=0xc, guarded by standard MSVC /EHsc fs:0x0 unwinding state 0, invoking constructor je_crt_00653480 on entry and destructor je_render_005a1a50 on exit). Loads the subsystem pointer at [g_pEngineSystem+0xa0] and invokes je_game_00461950 with &this->m_nSkeletonTag ([this+0x188]). Dispatches virtual slot +0xc0 (vtable index 48) on this with constant argument 8 to obtain a ResourceEntry pointer. When non-null, populates the local handle via je_res_00654e20(&handle), reads the 32-bit owner identifier at [this+0x8], fetches the subsystem pointer at [g_pEngineSystem+0x9c], and registers the handle via je_res_00697840(&handle, id, 1). When virtual slot +0xc0 returns null, population and registration are skipped while the RAII handle is still destroyed and the SEH frame restored cleanly. Holding the subsystem pointers and [this+0x8] in local variables matches VC7.1 /O2 register allocation across all 42 instructions.
 */

#include "je_common.h"

struct ResourceHandle {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;

    ResourceHandle();
    ~ResourceHandle();
};

struct ResourceEntry {
    void Populate(ResourceHandle *outHandle);
};

struct SubSystemA0 {
    void ProcessTag(void *tagPtr);
};

struct SubSystem9C {
    void RegisterResource(ResourceHandle *handle, uint32_t ownerId, uint32_t flag);
};

struct EngineSystem {
    uint8_t m_pad00[0x9c];
    SubSystem9C *m_pSub9C;
    SubSystemA0 *m_pSubA0;
};

extern EngineSystem *g_pEngineSystem;

struct AnimationSkeleton {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual ResourceEntry *GetResourceEntry(uint32_t slot);

    uint32_t m_nField04;
    uint32_t m_nOwnerId;
    uint8_t m_pad0C[0x17c];
    uint32_t m_nSkeletonTag;

    void sub_004fae20(uint32_t unusedParam);
};

void AnimationSkeleton::sub_004fae20(uint32_t unusedParam) {
    ResourceHandle handle;
    SubSystemA0 *subA0 = g_pEngineSystem->m_pSubA0;
    subA0->ProcessTag(&m_nSkeletonTag);
    ResourceEntry *entry = GetResourceEntry(8);
    if (entry != 0) {
        entry->Populate(&handle);
        uint32_t id = m_nOwnerId;
        SubSystem9C *sub9C = g_pEngineSystem->m_pSub9C;
        sub9C->RegisterResource(&handle, id, 1);
    }
}
