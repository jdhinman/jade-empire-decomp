// Function: je_anim_004ff6c0
// Address:  0x004ff6c0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:21:43.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff6c0
/*
 * Notes:
 * Purpose: an animation/skeleton node gets a direction vector, validates it, normalizes it in place (the copy is passed by value, so the callee mutates the caller's stack slot through its address), converts the normalized direction into a quaternion and forwards that quaternion to the node's virtual interface. ABI: __thiscall, this in ECX, one 12-byte Vector3 by value on the stack, ret 0xc; the frame is 0x24 because two 16-byte Quat locals plus one 4-byte slot that doubles as the outgoing argument area. Offsets: the node pointer sits at this+0x40 and its vtable slot 0xa8 takes (Quat* out, Quat by value), so the by-value quaternion is copied onto the stack as four dwords while the out pointer is the pushed first argument. Callees: vector length returns a float in ST0 (cdecl, one pointer argument, caller cleans 4); the normalizer is a __thiscall taking the scale on the stack, so c2 pushes the float bits and puts the vector address in ECX; the angle helpers are cdecl pointer callers whose right-to-left evaluation order shows the azimuth call emitted after the polar one. Edge cases: a null node pointer and a length at or below the threshold both return 0 without touching the node; the <= float compare also treats unordered (NaN) input as 'take the body', which is exactly the parity branch c2 emits. Compiler quirk: the default pass folds 0.0f into a data address while /G7 keeps push 0x0, which is the encoding the shipped binary uses, so a /G7-only match is the honest one here.
 */

struct Vector3 {
    float x, y, z;

    Vector3* Normalize(float fScale);
};

struct Quat {
    float w, x, y, z;
};

extern float g_fltZero;

float VecLength(Vector3* pV);
float AngleA(Vector3* pV);
float AngleB(Vector3* pV);
Quat*  BuildQuat(Quat* pOut, float fA, float fB, float fC);

struct CNode {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8(Quat* pOut, Quat q);
};

struct CAnim {
    char   pad0[0x40];
    CNode* m_pNode;

    int Update(Vector3 v);
};

int CAnim::Update(Vector3 v)
{
    if (m_pNode == 0)
        return 0;

    float fLen = VecLength(&v);
    if (fLen <= g_fltZero)
        return 0;

    v.Normalize(fLen);

    Quat q;
    Quat out;
    m_pNode->vA8(&out, *BuildQuat(&q, AngleB(&v), AngleA(&v), 0.0f));
    return 1;
}
