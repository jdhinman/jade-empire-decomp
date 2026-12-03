// Function: je_crt_004c5e20
// Address:  0x004c5e20 (1293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T18:46:59.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c5e20
/*
 * Notes:
 * Engine_Runtime_CRT.cpp C++ __thiscall constructor (VA 0x004C5E20, 1293 bytes, 257 instructions, local_frame=0x18, MSVC .NET 2003 /EHsc) for a 0x7D8-byte polymorphic game creature/actor class derived from a 0x40-byte virtual base class (constructed via je_game_004d8030). Constructor installs the derived vtable at +0x00 and initializes member subobjects across 15 MSVC EH unwind states (0x00..0x0E): non-destructible subobject at +0x40; destructible subobjects at +0x68 (state 1), +0x80 (state 2), +0x1A0 (state 3), +0x1E8 (state 4), +0x1F8 (state 5), BioWare CExoArrayList at +0x388 (state 6, zeroing num/cap/data), +0x39C (state 7), inline Vector3 at +0x3F0, +0x400 (state 8, owner bound at +0x448), array list at +0x464 (state 9), non-destructible +0x484/+0x4B8/+0x518/+0x528, invalid object handle at +0x554, destructible +0x564 (state 10), resource node +0x58C (rebound via je_game_0046f1a0), inline 0x4C-byte state block at +0x5C8, three destructible array lists at +0x678/+0x688/+0x698 (states 11..13), and a 1-element array of 0x5C-byte destructible objects at +0x6A4 constructed via __ehvec_ctor (je_crt_006b2876, state 14), followed by two zeroed Vector3s (+0x758/+0x764) and invalid handle at +0x77C. Key codegen details: (1) ObjectHandle copy-assignment performs a self-assignment guard (`if (this != &other)`), reproducing the branches at +0x498 (copying base +0x08 via GetObjectId()) and inside the 0x10-byte heap allocation at +0x550; (2) the 0x10-byte heap object at +0x550 embeds a BioWare CExoArrayList(int nSize=0) whose conditional Allocate(nSize) forces C1XX to emit the new-expression EH cleanup state (0xF->0xE) and reserve stack slot [esp+0x10] before C2 constant-folds nSize==0 and leaves only the join-block state 0xE restore; (3) invoking vtable slot +0x7C through an inline base helper prevents C1XX constructor devirtualization, preserving indirect virtual calls to set [result+0x04]=3 when non-null; (4) timer field +0x720 is seeded with `(rand() % 5) * 2 + 15` (range 15..23 in odd steps), +0x774=60.0f, +0x744=+0x790=1.0f, +0x4E8=0x7F, and direct uint32_t assignment to m_h77c.m_id matches the exact register/pop-edi scheduling before the +0x7B0..+0x7D0 zero block.
 */

#include "je_common.h"

extern "C" int32_t rand(void);

extern uint32_t g_nInvalidObjectId;

struct ObjectHandle {
    uint32_t m_id;
    ObjectHandle() : m_id(g_nInvalidObjectId) {}
    ObjectHandle(const ObjectHandle &other) {
        *this = other;
    }
    ObjectHandle &operator=(const ObjectHandle &other) {
        if (this != &other) {
            m_id = other.m_id;
        }
        return *this;
    }
};

struct Vfn7CResult {
    uint32_t m_00;
    uint32_t m_04;
};

struct BaseCreature {
    uint32_t m_pad04;
    ObjectHandle m_objId;
    uint8_t m_basePad[0x34];

    BaseCreature();
    virtual ~BaseCreature();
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
    virtual Vfn7CResult *vfn_7c();

    void BaseInit();
    ObjectHandle GetObjectId() const { return m_objId; }
    void InitVfn7C() {
        if (vfn_7c() != 0) {
            vfn_7c()->m_04 = 3;
        }
    }
};

struct Sub040 { uint8_t data[0x28]; Sub040(); };
struct Sub068 { uint8_t data[0x18]; Sub068(); ~Sub068(); };
struct Sub080 { uint8_t data[0x120]; Sub080(); ~Sub080(); };
struct Sub1a0 { uint8_t data[0x48]; Sub1a0(); ~Sub1a0(); };
struct Sub1e8 { uint8_t data[0x10]; Sub1e8(); ~Sub1e8(); };
struct Sub1f8 { uint8_t data[0x160]; Sub1f8(); ~Sub1f8(); };

struct ArrayListA {
    void *m_data;
    int32_t m_num;
    int32_t m_cap;
    ArrayListA() { m_num = 0; m_cap = 0; m_data = 0; }
    ~ArrayListA();
};

struct ArrayListB {
    void *m_data;
    int32_t m_num;
    int32_t m_cap;
    ArrayListB() { m_data = 0; m_num = 0; m_cap = 0; }
    ~ArrayListB();
};

struct Sub39c { uint8_t data[0x2c]; Sub39c(); ~Sub39c(); };

struct Vec3Zero {
    float x, y, z;
    Vec3Zero() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3Zero(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
};

struct Vec2Zero {
    uint32_t x, y;
    Vec2Zero() : x(0), y(0) {}
};

struct Sub400 {
    uint8_t data00[0x48];
    void *m_owner;
    uint8_t data4c[0x18];
    Sub400();
    ~Sub400();
};

struct Sub484 { uint8_t data[0x14]; Sub484(); };

struct Sub528 {
    uint8_t data[0x1c];
    Sub528();
    void SetOwner(void *owner);
};

struct Sub564 { uint8_t data[0x18]; Sub564(); ~Sub564(); };

struct Sub58c {
    uint8_t data[0x2c];
    Sub58c();
    void SetOwner(void *owner);
};

struct Sub5c8 {
    int32_t m_00;
    int32_t m_04;
    uint32_t m_08;
    uint8_t m_0c;
    uint8_t m_pad0d[3];
    float m_10;
    uint32_t m_14;
    uint32_t m_18;
    uint32_t m_1c;
    uint32_t m_20;
    uint32_t m_24;
    uint32_t m_28;
    uint32_t m_2c;
    uint32_t m_30;
    uint32_t m_34;
    uint32_t m_38;
    uint32_t m_3c;
    uint32_t m_40;
    uint32_t m_44;
    uint32_t m_48;
    Sub5c8() {
        m_00 = -1;
        m_04 = -1;
        m_08 = 0;
        m_0c = 0;
        m_10 = 1.0f;
        m_14 = 0;
        m_18 = 0;
        m_1c = 1;
        m_20 = 0;
        m_24 = 0;
        m_28 = 0;
        m_2c = 0;
        m_30 = 0;
        m_34 = 0;
        m_38 = 0;
        m_3c = 0;
        m_40 = 0;
        m_44 = 0;
        m_48 = 0;
    }
};

struct Elem5C {
    uint8_t data[0x5c];
    Elem5C();
    ~Elem5C();
};

static inline ObjectHandle MakeInvalidHandle() {
    ObjectHandle h;
    return h;
}

struct ExoArrayList {
    void *m_data;
    int32_t m_num;
    int32_t m_cap;
    void Allocate(int32_t nSize);
    ExoArrayList(int32_t nSize = 0) {
        m_data = 0;
        m_num = 0;
        m_cap = 0;
        if (nSize > 0) {
            Allocate(nSize);
        }
    }
    ~ExoArrayList();
};

struct Foo10 {
    ExoArrayList m_list;
    ObjectHandle m_0c;
    Foo10(ObjectHandle h) : m_0c(h) {}
};

struct sub_004c5e20 : public BaseCreature {

    Sub040 m_sub040;
    Sub068 m_sub068;
    Sub080 m_sub080;
    Sub1a0 m_sub1a0;
    Sub1e8 m_sub1e8;
    Sub1f8 m_sub1f8;
    uint32_t m_358;
    uint32_t m_35c;
    uint32_t m_360;
    uint32_t m_364;
    uint32_t m_368;
    uint8_t m_pad36c[0x08];
    uint32_t m_374;
    uint32_t m_pad378;
    uint32_t m_37c;
    uint8_t m_pad380[0x08];
    ArrayListA m_list388;
    uint8_t m_pad394[0x08];
    Sub39c m_sub39c;
    uint32_t m_3c8;
    uint8_t m_pad3cc[0x10];
    uint32_t m_3dc;
    uint32_t m_pad3e0;
    uint32_t m_3e4;
    uint32_t m_3e8;
    uint32_t m_3ec;
    Vec3Zero m_vec3f0;
    uint32_t m_pad3fc;
    Sub400 m_sub400;
    ArrayListB m_list464;
    uint8_t m_pad470[0x14];
    Sub484 m_sub484;
    uint32_t m_498;
    uint8_t m_pad49c[0x1c];
    Vec3Zero m_vec4b8;
    uint8_t m_pad4c4[0x14];
    uint32_t m_4d8;
    uint32_t m_4dc;
    uint32_t m_4e0;
    uint32_t m_4e4;
    uint32_t m_4e8;
    uint8_t m_pad4ec[0x0c];
    uint16_t m_4f8;
    uint8_t m_pad4fa[0x1e];
    Vec2Zero m_vec518;
    uint32_t m_520;
    uint32_t m_pad524;
    Sub528 m_sub528;
    uint32_t m_544;
    uint32_t m_548;
    uint32_t m_54c;
    Foo10 *m_p550;
    ObjectHandle m_h554;
    uint8_t m_pad558[0x0c];
    Sub564 m_sub564;
    uint32_t m_57c;
    uint8_t m_pad580[0x0c];
    Sub58c m_sub58c;
    uint8_t m_pad5b8[0x10];
    Sub5c8 m_sub5c8;
    uint8_t m_pad614[0x1c];
    uint32_t m_630;
    uint8_t m_pad634[0x24];
    uint32_t m_658;
    uint32_t m_65c;
    uint32_t m_660;
    int32_t m_664;
    uint32_t m_668;
    int32_t m_66c;
    int32_t m_670;
    uint32_t m_674;
    ArrayListB m_list678;
    uint32_t m_pad684;
    ArrayListB m_list688;
    uint32_t m_pad694;
    ArrayListB m_list698;
    Elem5C m_arr6a4[1];
    uint32_t m_700;
    uint8_t m_pad704[0x10];
    int32_t m_714;
    int32_t m_718;
    uint32_t m_71c;
    int32_t m_720;
    uint32_t m_724;
    uint8_t m_pad728[0x08];
    uint32_t m_730;
    uint32_t m_734;
    uint16_t m_738;
    uint16_t m_73a;
    uint32_t m_73c;
    uint32_t m_740;
    float m_744;
    uint32_t m_748;
    uint32_t m_74c;
    uint32_t m_750;
    uint32_t m_754;
    Vec3Zero m_vec758;
    Vec3Zero m_vec764;
    uint16_t m_770;
    uint16_t m_pad772;
    float m_774;
    int32_t m_778;
    ObjectHandle m_h77c;
    uint32_t m_780;
    uint32_t m_pad784;
    uint32_t m_788;
    uint32_t m_78c;
    float m_790;
    uint32_t m_794;
    uint32_t m_798;
    uint32_t m_79c;
    uint32_t m_7a0;
    uint32_t m_7a4;
    uint32_t m_7a8;
    uint32_t m_7ac;
    uint32_t m_7b0;
    uint32_t m_7b4;
    uint32_t m_7b8;
    uint32_t m_7bc;
    uint32_t m_7c0;
    uint32_t m_7c4;
    uint32_t m_7c8;
    uint32_t m_7cc;
    uint32_t m_7d0;
    uint32_t m_7d4;

    sub_004c5e20();
};

sub_004c5e20::sub_004c5e20() {

    m_54c = 0;
    m_498 = GetObjectId().m_id;
    m_vec3f0 = Vec3Zero(0.0f, 0.0f, 0.0f);
    m_3e8 = 0;
    m_3e4 = 0;
    m_3ec = 0;
    BaseInit();
    m_37c = 0;
    m_520 = 0;
    m_35c = 0;
    m_360 = 0;
    m_364 = 0;
    m_368 = 0;
    m_374 = 0;
    m_658 = 1;
    m_sub528.SetOwner(this);
    m_sub58c.SetOwner(this);
    m_sub400.m_owner = this;
    m_714 = -1;
    m_718 = -1;
    m_71c = 0;
    m_65c = 0;
    m_660 = 0;
    m_p550 = new Foo10(ObjectHandle());
    m_724 = 0;
    m_720 = (rand() % 5) * 2 + 15;
    m_730 = 0;
    m_734 = 0;
    m_738 = 0xffff;
    m_73a = 0xffff;
    m_358 = 0;
    m_73c = 0;
    m_740 = 0;
    m_74c = 0;
    m_748 = 0;
    m_750 = 0;
    m_754 = 0;
    m_744 = 1.0f;
    InitVfn7C();
    m_4e0 = 0;
    m_4e4 = 0;
    m_778 = -1;
    m_780 = 0;
    m_770 = 0xffff;
    m_4f8 = 0;
    m_664 = -1;
    m_630 = 0;
    m_788 = 0;
    m_78c = 0;
    m_794 = 1;
    m_4d8 = 0;
    m_4dc = 0;
    m_57c = 1;
    m_544 = 0;
    m_548 = 0;
    m_668 = 0;
    m_3dc = 0;
    m_3c8 = 1;
    m_798 = 0;
    m_79c = 0;
    m_7a0 = 0;
    m_7a4 = 0;
    m_7a8 = 0;
    m_7ac = 1;
    m_774 = 60.0f;
    m_4e8 = 0x7f;
    m_h77c.m_id = g_nInvalidObjectId;
    m_66c = -1;
    m_670 = -1;
    m_7d4 = 1;
    m_7b0 = 0;
    m_7b4 = 0;
    m_7b8 = 0;
    m_7bc = 0;
    m_7c0 = 0;
    m_7c4 = 0;
    m_7c8 = 0;
    m_7cc = 0;
    m_7d0 = 0;
    m_700 = 0;
    m_674 = 0;
    m_790 = 1.0f;
}
