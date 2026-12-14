// Function: je_render_005f9d10
// Address:  0x005f9d10 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:59:57.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f9d10
/*
 * Notes:
 * ApplyEmitterOffsets applies optional local and world-space translation offsets plus a scale multiplier from a CAurEmitterModifier descriptor to caller-supplied position and scale outputs. Using the __cdecl calling convention with three pointer arguments—pMod (CAurEmitterModifier* at [esp+0x4]), pPos (Vector* at [esp+0x8]), and pScale (float* at [esp+0xC])—it returns immediately if pMod is null.
 * 
 * If the 16-bit flag m_bApplyLocalOffset at offset +0x12E is non-zero, it adds m_vLocalOffset (+0x14C..+0x154) to *pPos via inline Vector operator+. Next, if the 16-bit flag m_bApplyWorldOffset at offset +0x12C is non-zero, it adds m_vWorldOffset (+0x130..+0x138) to *pPos and multiplies *pScale in place by m_fScaleMultiplier at offset +0x13C.
 * 
 * Under MSVC 7.1 /O2, writing *pPos = pMod->m_vLocalOffset + *pPos for the first branch and *pPos = *pPos + pMod->m_vWorldOffset for the second branch reproduces the exact x87 fld/fadd operand ordering, temporary 12-byte stack slot reuse ([esp..esp+0x8]), and register allocation across all 48 instructions.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct CAurEmitterModifier {
    unsigned char m_pad000[0x12c];
    short m_bApplyWorldOffset;
    short m_bApplyLocalOffset;
    Vector m_vWorldOffset;
    float m_fScaleMultiplier;
    unsigned char m_pad140[0xc];
    Vector m_vLocalOffset;
};

void __cdecl ApplyEmitterOffsets(CAurEmitterModifier* pMod, Vector* pPos, float* pScale) {
    if (!pMod) {
        return;
    }

    if (pMod->m_bApplyLocalOffset) {
        *pPos = pMod->m_vLocalOffset + *pPos;
    }

    if (pMod->m_bApplyWorldOffset) {
        *pPos = *pPos + pMod->m_vWorldOffset;
        *pScale = pMod->m_fScaleMultiplier * (*pScale);
    }
}
