// Function: je_anim_004ff5b0
// Address:  0x004ff5b0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:16:48.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff5b0
/*
 * Notes:
 * AnimHolder::SetOrientationFromQuat (0x004ff5b0, 81 B, __thiscall, ret 4) applies a caller-supplied orientation quaternion to the attached Aurora scene object. this+0x40 holds AnimObj*; if it is null the function returns 0 without touching the input. Otherwise it copies the 16-byte Quaternion through a by-value argument and invokes virtual SetOrientation at vtable +0xa0, discarding the returned previous orientation, then returns 1. Neighbor 0x004ff500 builds the same quaternion from a direction vector before calling this slot. Mods that swap orientations must pass a live 16-byte xyzw quaternion; a null +0x40 is a silent no-op.
 */

struct Quaternion {
    float x, y, z, w;
};

struct AnimObj {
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
    virtual Quaternion SetOrientation(Quaternion q);
};

struct AnimHolder {
    unsigned char m_pad00[0x40];
    AnimObj* m_pObj;

    int SetOrientationFromQuat(const Quaternion* pOri);
};

int AnimHolder::SetOrientationFromQuat(const Quaternion* pOri) {
    if (m_pObj == 0) {
        return 0;
    }
    m_pObj->SetOrientation(*pOri);
    return 1;
}
