// Function: je_game_00479d80
// Address:  0x00479d80 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:59.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479d80
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x00479D80, 78 bytes, 30 instructions, ret 0x4) that retrieves a 16-byte ResRef (CResRef-layout) from a subobject returned by vtable slot 31 (+0x7C). Because the 16-byte ResRef has a user-defined constructor ResRef(const char*), MSVC x86 passes a hidden return-buffer pointer on the stack ([esp+0x8] after push esi), returns that pointer in EAX, and cleans 4 bytes with ret 0x4. In the source code, GetTargetData() (vtable +0x7C) is invoked in the if-condition and invoked a second time in the return expression because the compiler does not cache virtual calls across branches. When non-null, the compiler performs a trivial 4-DWORD copy from [eax+0x60..+0x6C] into the hidden return slot. When null, it skips dereferencing +0x60 and constructs ResRef("") directly in-place inside the hidden return buffer via je_res_00656c00. Edge case: overriding vtable +0x7C in mods must remain consistent across the two consecutive calls.
 */

#include "je_common.h"

struct ResRef {
    char m_resRef[16];
    ResRef(const char *s);
};

struct TargetData {
    uint8_t pad00[0x60];
    ResRef m_resRef;
};

struct GameEntity {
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
    virtual TargetData *GetTargetData();

    ResRef sub_00479d80();
};

ResRef GameEntity::sub_00479d80() {
    if (GetTargetData() != 0) {
        return GetTargetData()->m_resRef;
    }
    return ResRef("");
}
