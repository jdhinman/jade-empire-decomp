// Function: je_game_004692f0
// Address:  0x004692f0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:11.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004692f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall member function (VA 0x004692F0, 91 bytes, ret 0x4) that safely transforms a 3D vector from a nested sub-object or returns a zero vector. Struct offsets: this+0x4C holds OuterData* m_p4C; OuterData+0x48 holds InnerData* m_p48; InnerData+0x50 stores a 12-byte Vec3 passed by const reference to virtual method slot +0x7C (vtable index 31) on this. ABI/codegen rationale: returning a 12-byte non-POD Vec3 by value in __thiscall passes a hidden __$ReturnUdt pointer on the stack (ret 0x4). Using a ternary expression with Vec3(0.0f, 0.0f, 0.0f) causes MSVC 2003 /O2 to reserve a 12-byte stack temporary (sub esp, 0xC), either invoking vtable[0x7C] with &temp or writing three 0x0 dwords directly to temp, then copying the 12 bytes to __$ReturnUdt via esi/edx and returning __$ReturnUdt in eax. Edge cases: both this->m_p4C (+0x4C) and m_p4C->m_p48 (+0x48) are null-checked before dereferencing +0x50 or calling vtable+0x7C, returning (0, 0, 0) if either pointer is null.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct InnerData {
    uint32_t pad[20];
    Vec3 vec50;
};

struct OuterData {
    uint32_t pad[18];
    InnerData *m_p48;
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
    virtual Vec3 TransformPoint(const Vec3 &pt);

    uint32_t pad[18];
    OuterData *m_p4C;

    Vec3 sub_004692f0();
};

Vec3 GameEntity::sub_004692f0() {
    return (m_p4C != 0 && m_p4C->m_p48 != 0) ? TransformPoint(m_p4C->m_p48->vec50) : Vec3(0.0f, 0.0f, 0.0f);
}
