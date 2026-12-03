// Function: je_anim_004a7440
// Address:  0x004a7440 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:53.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7440
/*
 * Notes:
 * Function je_anim_004a7440 (sub_004a7440, 133 bytes, Animation_Skeleton.cpp) is the virtual destructor of an animation skeleton resource class in Jade Empire: Special Edition (invoked by je_anim_004a7980). Struct layout: offset +0x00..+0xc7 (0xC8 bytes) is a polymorphic resource base class (vtable pointer at +0x00, destroyed last via je_res_00651550); offsets +0xc8, +0xd4, and +0xe0 hold three contiguous 12-byte render/array container sub-objects (each destroyed via je_render_005a1a50); offset +0xec holds 8 bytes of non-trivial-destructor-free POD fields; and offset +0xf4 holds an animation skeleton sub-object destroyed first via je_anim_004a7290. ABI and codegen: compiled as an implicit __thiscall member destructor (this in ECX, 0 stack args) under MSVC .NET 2003 /O2 /EHsc. Because the destructor body is empty, MSVC installs the standard fs:0x0 SEH unwind frame, saves this to [esp+0x4] for EH unwind funclets, writes the class vtable pointer to [esi], and immediately enters EH state 3 before tearing down +0xf4, stepping down via byte stores (2, 1, 0) through the three render containers and resetting state to -1 before invoking the base destructor. Edge cases: resetting [this] to this class vtable ensures any virtual dispatch triggered during member teardown binds to this class rather than any derived type; modders modifying skeleton resources in memory must preserve the 0xC8-byte base header and the 12-byte container stride at +0xc8/+0xd4/+0xe0.
 */

#include "je_common.h"

class CResBase {
public:
    virtual ~CResBase();
    uint8_t m_resData[0xc4];
};

struct CRenderContainer {
    uint32_t m_data[3];
    ~CRenderContainer();
};

struct CSkeletonSubObject {
    uint32_t m_data;
    ~CSkeletonSubObject();
};

class sub_004a7440 : public CResBase {
public:
    CRenderContainer m_renderList0;
    CRenderContainer m_renderList1;
    CRenderContainer m_renderList2;
    uint32_t m_extraFields[2];
    CSkeletonSubObject m_skeletonSubObject;

    virtual ~sub_004a7440();
};

sub_004a7440::~sub_004a7440() {
}
