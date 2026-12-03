// Function: je_game_004228a0
// Address:  0x004228a0 (557 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:28.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004228a0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall constructor (VA 0x004228A0, 557 bytes, 4 stack args / ret 0x10) for a 0x10C-byte game entity/controller class derived from a 0x38-byte virtual base class (constructed via je_game_00412450 with nArg0 and returning `this` in EAX). Sets up standard MSVC 2003 /EHsc SEH frame (16-byte local frame: saved `this` at [esp+0x10] and 12-byte temporary Vec3 at [esp+0x14..0x1c]; EH state 0 after base ctor, state 1 after ChildLink at +0x38). Default-initializes ChildLink (+0x38) and seven Vec3 members (+0x48, +0x54, +0x60, +0x6c, +0x78, +0xd0, +0x100) to zero, assigns the 4-byte handle field at +0x3c via an inline operator=, then detaches ChildLink from any previous OwnerObj CExoArrayList (+0x04..+0x0c) using an unguarded linear search + shift-left removal (notably setting idx=-1 if absent and decrementing num unconditionally) before binding pOwner (+0x38) and appending to pOwner->m_children (growing via je_game_0041fe86 with capacity doubling from initial 8). Invokes je_render_005ddf20(pOwner), stores nArg0 at +0x10 and nArg2 at +0x94, stores and upper-clamps fArg3 to 2.0f at +0x8c using x87 fcomp/fnstsw/test ah,0x5, zeroes Vec3 fields +0x60 and +0x100 via stack temporaries, initializes scalar tuning defaults (+0xbc=1.0f, +0xc0=0, +0xcc=3.0f, +0xdc=0.1f, +0xe0/+0xe4/+0xe8/+0xf0/+0xf8/+0xfc=0), and finishes with je_game_0041ff70().
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Field3CHolder {
    uint32_t val;
    Field3CHolder &operator=(uint32_t v) { val = v; return *this; }
};

struct ChildLink;

struct ChildLinkArray {
    ChildLink **element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t newSize);
    void Add(ChildLink *item) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = item;
    }
};

struct OwnerObj {
    uint32_t m_pad00;
    ChildLinkArray m_children;
};

struct ChildLink {
    OwnerObj *m_pOwner;

    ChildLink() : m_pOwner(0) {}
    ~ChildLink();
    OwnerObj *GetOwner() const { return m_pOwner; }
    void SetOwnerPtr(OwnerObj *p) { m_pOwner = p; }
};

struct BaseObj {
    uint32_t m_pad04[3];
    uint32_t m_nField10;
    uint32_t m_pad14[9];

    BaseObj(uint32_t nArg0);
    virtual ~BaseObj();
};

struct sub_004228a0 : public BaseObj {
    ChildLink m_link;
    Field3CHolder m_nField3C;
    uint32_t m_pad40[2];
    Vec3 m_v48;
    Vec3 m_v54;
    Vec3 m_v60;
    Vec3 m_v6C;
    Vec3 m_v78;
    uint32_t m_pad84[2];
    float m_f8C;
    uint32_t m_pad90;
    uint32_t m_n94;
    uint32_t m_pad98[9];
    float m_fBC;
    uint32_t m_nC0;
    uint32_t m_padC4[2];
    float m_fCC;
    Vec3 m_vD0;
    float m_fDC;
    uint32_t m_nE0;
    uint32_t m_nE4;
    uint32_t m_nE8;
    uint32_t m_padEC;
    uint32_t m_nF0;
    uint32_t m_padF4;
    uint32_t m_nF8;
    uint32_t m_nFC;
    Vec3 m_v100;

    sub_004228a0(uint32_t nArg0, OwnerObj *pOwner, uint32_t nArg2, float fArg3);
    virtual ~sub_004228a0();

    void BindOwnerRender(OwnerObj *pOwner);
    void FinalizeInit();
};

sub_004228a0::sub_004228a0(uint32_t nArg0, OwnerObj *pOwner, uint32_t nArg2, float fArg3)
    : BaseObj(nArg0)
{
    m_nField3C = nArg0;
    if (m_link.m_pOwner != 0) {
        ChildLinkArray &arr = m_link.m_pOwner->m_children;
        int idx;
        for (idx = 0; idx < arr.num; ++idx) {
            if (arr.element[idx] == &m_link) goto found;
        }
        idx = -1;
    found:
        arr.num--;
        for (int i = idx; i < arr.num; ++i) {
            arr.element[i] = arr.element[i + 1];
        }
    }
    m_link.m_pOwner = pOwner;
    if (m_link.m_pOwner != 0) {
        m_link.m_pOwner->m_children.Add(&m_link);
    }
    BindOwnerRender(pOwner);
    m_nField10 = nArg0;
    m_n94 = nArg2;
    m_f8C = fArg3;
    m_f8C = (m_f8C < 2.0f) ? m_f8C : 2.0f;
    m_v60 = Vec3(0.0f, 0.0f, 0.0f);
    m_fCC = 3.0f;
    m_nE0 = 0;
    m_nE4 = 0;
    m_fDC = 0.1f;
    m_nE8 = 0;
    m_nF0 = 0;
    m_fBC = 1.0f;
    m_nC0 = 0;
    m_nF8 = 0;
    m_v100 = Vec3(0.0f, 0.0f, 0.0f);
    m_nFC = 0;
    FinalizeInit();
}
