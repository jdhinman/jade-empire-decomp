// Function: je_render_0064b180
// Address:  0x0064b180 (680 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:53:56.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b180
/*
 * Notes:
 * CWeightedEmitterBase::AttachBetweenParts() (Aurora_Renderer_D3D9.cpp, VA 0x0064b180, 680 bytes, 210 instructions) computes the local X/Y span between two model parts on a CAurObject, optionally rebuilds weighted emitter entries, and attaches the emitter to the anchor part. Calling convention: __thiscall with secondary-base CWeightedEmitterBase* this in ECX (saved to [esp+0x10]/ESI), three 32-bit stack arguments (CAurObject* pObj, int nPartA, int nPartB) cleaned via ret 0xc, returning a normalized boolean int (0 or 1 via neg/sbb/neg) in EAX, with a 0x5c-byte local stack frame. Struct layouts and callees: CAurObject uses vtable slot 98 (+0x188) GetPart(int) to resolve pPartA and pPartB, and vtable slot 44 (+0xb0) GetOrientation() returning a 16-byte CQuat (w, x, y, z) via hidden sret pointer. CAurPart holds local rotation m_qRot at +0x14 (after vptr +0x00, reserved +0x04, m_vPos +0x08) and exposes vtable slot 3 (+0x0c) GetWorldTransform(CVec3*, CQuat*). CWeightedEmitter inherits from CEmitterPrimaryBase (0x29c bytes) and CWeightedEmitterBase (at +0x29c), so downcasting *this adjusts ECX by -0x29c to invoke CWeightedEmitter::RebuildWeights() (0x0064a5f0) when m_pSystem (+0x08, full object +0x2a4) is non-null, followed by AttachToObject(pObj, nPartA, 0, 3) (0x005a0960). Algorithm: Computes qRel = pObj->GetOrientation() * QuatInverse(pPartA->m_qRot) using __cdecl sret helper je_render_005c1070, queries both parts' world positions, rotates (vPosB - vPosA) by qRel (with identity fast path q.w == +/-1.0f), and stores |vLocal.x| and |vLocal.y| into m_fSpanX (+0x50) and m_fSpanY (+0x54). Edge cases: assumes pObj, pPartA, and pPartB are non-null; skips RebuildWeights() when m_pSystem is null. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Writing qRel directly through a free __forceinline MultiplyQuat(const CQuat&, const CQuat&, CQuat&) helper (eliminating an intermediate CQuat return temporary) aligns MSVC 7.1's x87 SymCmp ordering across all 16 quaternion products (`fld [eax]; fmul [esi+0/4/8/c]` for all four a.w terms and `fld [esi+...]; fmul [eax+...]` for the remaining twelve) and schedules the three qDummy.z/y/x zero stores cleanly between fmul and faddp/fstp before pushing &qDummy.
 */

#include "je_common.h"

struct CVec3 {
    float x;
    float y;
    float z;

    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CQuat {
    float w;
    float x;
    float y;
    float z;

    CQuat() {}
    CQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

static __forceinline void MultiplyQuat(const CQuat& a, const CQuat& b, CQuat& out) {
    out.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    out.x = a.y * b.z + a.x * b.w + a.w * b.x - a.z * b.y;
    out.y = a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w;
    out.z = a.x * b.y + a.w * b.z - a.y * b.x + a.z * b.w;
}

extern CQuat __cdecl QuatInverse(const CQuat& q);

static __forceinline CVec3 RotateVectorByQuat(const CQuat& q, const CVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.x * q.w;
    float yz = q.z * q.y;
    float wy = q.y * q.w;
    float wz = q.z * q.w;
    float rx = ((xy - wz) * v.y - (zz + yy) * v.x + (xz + wy) * v.z) * 2.0f + v.x;
    float ry = ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f + v.y;
    float rz = ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) * 2.0f + v.z;
    return CVec3(rx, ry, rz);
}

static __forceinline float AbsFloat(float value) {
    return (value > 0.0f) ? value : -value;
}

struct CAurPart {
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void GetWorldTransform(CVec3* pOutPos, CQuat* pOutRot);

    uint32_t m_nReserved04;
    CVec3 m_vPos;
    CQuat m_qRot;
};

struct CAurObject {
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03();
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36(); virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39();
    virtual void VirtualSlot40(); virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43();
    virtual CQuat GetOrientation();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual void VirtualSlot49(); virtual void VirtualSlot50(); virtual void VirtualSlot51(); virtual void VirtualSlot52();
    virtual void VirtualSlot53(); virtual void VirtualSlot54(); virtual void VirtualSlot55(); virtual void VirtualSlot56();
    virtual void VirtualSlot57(); virtual void VirtualSlot58(); virtual void VirtualSlot59(); virtual void VirtualSlot60();
    virtual void VirtualSlot61(); virtual void VirtualSlot62(); virtual void VirtualSlot63(); virtual void VirtualSlot64();
    virtual void VirtualSlot65(); virtual void VirtualSlot66(); virtual void VirtualSlot67(); virtual void VirtualSlot68();
    virtual void VirtualSlot69(); virtual void VirtualSlot70(); virtual void VirtualSlot71(); virtual void VirtualSlot72();
    virtual void VirtualSlot73(); virtual void VirtualSlot74(); virtual void VirtualSlot75(); virtual void VirtualSlot76();
    virtual void VirtualSlot77(); virtual void VirtualSlot78(); virtual void VirtualSlot79(); virtual void VirtualSlot80();
    virtual void VirtualSlot81(); virtual void VirtualSlot82(); virtual void VirtualSlot83(); virtual void VirtualSlot84();
    virtual void VirtualSlot85(); virtual void VirtualSlot86(); virtual void VirtualSlot87(); virtual void VirtualSlot88();
    virtual void VirtualSlot89(); virtual void VirtualSlot90(); virtual void VirtualSlot91(); virtual void VirtualSlot92();
    virtual void VirtualSlot93(); virtual void VirtualSlot94(); virtual void VirtualSlot95(); virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual CAurPart* GetPart(int nPartId);
};

struct CEmitterPrimaryBase {
    uint8_t m_pad00[0x29C];
};

struct CWeightedEmitterBase {
    uint8_t m_pad00[0x08];
    void* m_pSystem;
    uint8_t m_pad0C[0x44];
    float m_fSpanX;
    float m_fSpanY;

    int AttachBetweenParts(CAurObject* pObj, int nPartA, int nPartB);
};

struct CWeightedEmitter : CEmitterPrimaryBase, CWeightedEmitterBase {
    void RebuildWeights();
    int AttachToObject(CAurObject* pObj, int nPartA, int nParam, int nMode);
};

int CWeightedEmitterBase::AttachBetweenParts(CAurObject* pObj, int nPartA, int nPartB) {
    CAurPart* pPartA = pObj->GetPart(nPartA);
    CAurPart* pPartB = pObj->GetPart(nPartB);

    CQuat qRel;
    MultiplyQuat(pObj->GetOrientation(), QuatInverse(pPartA->m_qRot), qRel);

    CQuat qDummy;
    qDummy.z = 0.0f;
    qDummy.y = 0.0f;
    qDummy.x = 0.0f;
    qDummy.w = 1.0f;
    CVec3 vPosA;
    CVec3 vPosB;
    pPartA->GetWorldTransform(&vPosA, &qDummy);
    pPartB->GetWorldTransform(&vPosB, &qDummy);

    CVec3 vLocal = RotateVectorByQuat(qRel, vPosB - vPosA);
    m_fSpanX = AbsFloat(vLocal.x);
    m_fSpanY = AbsFloat(vLocal.y);

    if (m_pSystem) {
        static_cast<CWeightedEmitter&>(*this).RebuildWeights();
    }
    return static_cast<CWeightedEmitter&>(*this).AttachToObject(pObj, nPartA, 0, 3) != 0;
}
