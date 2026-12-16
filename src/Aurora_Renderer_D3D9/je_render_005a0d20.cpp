// Function: je_render_005a0d20
// Address:  0x005a0d20 (828 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:31.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0d20
/*
 * Notes:
 * Gob::SetPartPosition (VA 0x005a0d20, 828 bytes, 235 instructions, Aurora_Renderer_D3D9 / scene-graph Gob part transform) sets a named skeletal/model Part's world-space position and orientation by converting them into the part's parent-relative local transform and marking the part dirty. ABI: C++ __thiscall member function on Gob (`this` in ECX, 8 stack DWORDs = 0x20 bytes, `ret 0x20`: `char* szPartName` at [esp+0x4], by-value `Vector vWorldPos` at [esp+0x8..0x10], by-value `AurQuaternion qWorldRot` in w/x/y/z layout at [esp+0x14..0x20]; returns int in EAX: 1 on success, 0 if `GetPart` returns NULL; local frame `sub esp, 0x54`). Key struct layouts & vtable slots: `Gob::GetPart(char*)` is at vtable slot 98 (+0x188); `Part` has `GetWorld(Vector*, AurQuaternion*)` at vtable slot 3 (+0x0c), local `Vector m_vPosition` at +0x08 (12B), local `AurQuaternion m_qOrient` at +0x14 (16B), and 32-bit `int m_bDirty` flag at +0x3c. Algorithm: resolves `pPart = GetPart(szPartName)` (returning 0 on NULL), resets `m_vPosition = (0,0,0)` and `m_qOrient = (1,0,0,0)` so `pPart->GetWorld(&vBasePos, &qBaseRot)` yields the parent's accumulated world transform without the part's previous local offset, computes local position `RotateVectorByQuat(QuatConjugate(qBaseRot), vWorldPos - vBasePos)` (calling `je_render_005c1070` with identity fast-path `q.w == +/-1.0f` compiled to integer `0x3f800000`/`0xbf800000` compares), computes local orientation `QuatNormalize(QuatConjugate(qBaseRot) * qWorldRot)` (true left-multiplied Hamilton product calling `je_render_005c1070` and `je_render_005c10d0`), sets `m_bDirty = 1`, and returns 1. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: using the true Hamilton operand order `QuatConjugate(qBaseRot) * qWorldRot` into a sequential `AurQuaternion res` with `const volatile float` anchors on leading `b` operands preserves exact x87 product evaluation order across all 4 quaternion components without extra reassociation temps, causing c2's list scheduler to emit the exact tail sequence `add esp, 0x14; mov eax, 1; mov [esi+0xc], edx; mov [ebx+0x3c], eax` for a 100.00% byte-identical match.
 */

#include "je_common.h"

struct Vector {
    float x, y, z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline Vector operator-(const Vector& rhs) const {
        return Vector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct AurQuaternion {
    float w, x, y, z;

    AurQuaternion() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
    AurQuaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

extern AurQuaternion __cdecl QuatConjugate(const AurQuaternion& q);
extern AurQuaternion __cdecl QuatNormalize(AurQuaternion q);

static __forceinline Vector RotateVectorByQuat(const AurQuaternion& q, const Vector& v) {
    if (q.w == 1.0f || q.w == -1.0f) return v;
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.x * q.w;
    float yz = q.z * q.y;
    float wy = q.y * q.w;
    float wz = q.z * q.w;

    float rx = ((xy - wz) * v.y - (zz + yy) * v.x + (wy + xz) * v.z) * 2.0f + v.x;
    float ry = ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f + v.y;
    float rz = ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) * 2.0f + v.z;
    return Vector(rx, ry, rz);
}

static __forceinline AurQuaternion operator*(const AurQuaternion& a, const AurQuaternion& b) {
    AurQuaternion res;
    res.w = (*(const volatile float*)&b.w) * a.w - a.x * b.x - a.y * b.y - a.z * b.z;
    res.x = (*(const volatile float*)&b.z) * a.y + (*(const volatile float*)&b.w) * a.x + a.w * b.x - a.z * b.y;
    res.y = (*(const volatile float*)&b.y) * a.w - a.x * b.z + (*(const volatile float*)&b.w) * a.y + a.z * b.x;
    res.z = (*(const volatile float*)&b.y) * a.x + a.w * b.z - a.y * b.x + a.z * b.w;
    return res;
}

struct Part {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetWorld(Vector* pOutPos, AurQuaternion* pOutRot);

    uint32_t m_nFlags;
    Vector m_vPosition;       // +0x08
    AurQuaternion m_qOrient;  // +0x14
    uint8_t m_pad24[0x18];
    int m_bDirty;             // +0x3c
};

struct Gob {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97();
    virtual Part* GetPart(char* szPartName);

    int SetPartPosition(char* szPartName, Vector vWorldPos, AurQuaternion qWorldRot);
};

int Gob::SetPartPosition(char* szPartName, Vector vWorldPos, AurQuaternion qWorldRot) {
    Part* pPart = GetPart(szPartName);
    if (!pPart) {
        return 0;
    }

    pPart->m_vPosition = Vector(0.0f, 0.0f, 0.0f);
    pPart->m_qOrient = AurQuaternion(1.0f, 0.0f, 0.0f, 0.0f);

    Vector vBasePos;
    AurQuaternion qBaseRot;
    pPart->GetWorld(&vBasePos, &qBaseRot);

    pPart->m_vPosition = RotateVectorByQuat(QuatConjugate(qBaseRot), vWorldPos - vBasePos);
    pPart->m_qOrient = QuatNormalize(QuatConjugate(qBaseRot) * qWorldRot);
    pPart->m_bDirty = 1;
    return 1;
}
