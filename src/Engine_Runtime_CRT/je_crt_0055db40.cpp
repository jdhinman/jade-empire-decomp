// Function: je_crt_0055db40
// Address:  0x0055db40 (952 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:32:46.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055db40
/*
 * Notes:
 * CParticleEmitterDesc::operator= (0x0055db40, 952 bytes, __thiscall) is the copy-assignment operator for a 0x1B4-byte polymorphic particle/visual-effect emitter descriptor object in the Aurora engine.
 * 
 * Parameters and key layout:
 * - this (ecx -> esi): destination CParticleEmitterDesc instance (vtable pointer at +0x00 is preserved and not overwritten).
 * - rhs (esp+0x1c -> edi): const CParticleEmitterDesc& source instance.
 * - Returns *this (in eax).
 * - Embedded 12-byte Vector3 fields at +0x04, +0x48, +0x54, +0x68, +0x78, +0x88, +0xC4, +0xD0, +0x140, +0x14C (10 vectors total).
 * - Embedded 16-byte Quaternion field at +0x10.
 * - Embedded 16-byte CExoResRef fields at +0x20, +0xA4, +0xB4, +0x16C, +0x17C, +0x18C, +0x1A0 (7 resource references total, each copied via CExoResRef::operator= at 0x655020).
 * - Remaining 32-bit scalar fields spanning +0x30..+0x44, +0x60..+0x64, +0x74, +0x84, +0x94..+0xA0, +0xDC..+0x13C (25 contiguous dwords), +0x158..+0x168, +0x19C, and +0x1B0.
 * 
 * Algorithm and side effects:
 * Copies every data member sequentially from rhs to *this without self-assignment guarding, preserving the vtable pointer at +0x00 and invoking CExoResRef::operator= for all 7 resource references.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) allocates a 0x10-byte stack frame solely as the hidden sret buffer for CExoResRef::operator= (which returns CExoResRef by value), expands 12-byte Vector3 and 16-byte Quaternion copies into unrolled 3- and 4-dword mov sequences via lea base pointers, and rotates scratch registers eax/ecx/edx across the 25 contiguous scalar copies.
 */

#include "je_common.h"

struct CExoResRef {
    char m_resRef[16];
    CExoResRef operator=(const CExoResRef& other);
};

struct CParticleEmitterDesc {
    virtual void Reset();

    Vector3 m_vPosition;              // +0x04
    Quaternion m_qOrientation;        // +0x10
    CExoResRef m_resTexture;          // +0x20
    uint32_t m_nField30;              // +0x30
    uint32_t m_nField34;              // +0x34
    uint32_t m_nField38;              // +0x38
    uint32_t m_nField3C;              // +0x3C
    uint32_t m_nField40;              // +0x40
    uint32_t m_nField44;              // +0x44
    Vector3 m_vColorStart;            // +0x48
    Vector3 m_vColorEnd;              // +0x54
    uint32_t m_nField60;              // +0x60
    uint32_t m_nField64;              // +0x64
    Vector3 m_vColorMid;              // +0x68
    uint32_t m_nField74;              // +0x74
    Vector3 m_vVelocity;              // +0x78
    uint32_t m_nField84;              // +0x84
    Vector3 m_vAcceleration;          // +0x88
    uint32_t m_nField94;              // +0x94
    uint32_t m_nField98;              // +0x98
    uint32_t m_nField9C;              // +0x9C
    uint32_t m_nFieldA0;              // +0xA0
    CExoResRef m_resSecondaryTex;     // +0xA4
    CExoResRef m_resTertiaryTex;      // +0xB4
    Vector3 m_vScaleStart;            // +0xC4
    Vector3 m_vScaleEnd;              // +0xD0
    uint32_t m_nFieldDC;              // +0xDC
    uint32_t m_nFieldE0;              // +0xE0
    uint32_t m_nFieldE4;              // +0xE4
    uint32_t m_nFieldE8;              // +0xE8
    uint32_t m_nFieldEC;              // +0xEC
    uint32_t m_nFieldF0;              // +0xF0
    uint32_t m_nFieldF4;              // +0xF4
    uint32_t m_nFieldF8;              // +0xF8
    uint32_t m_nFieldFC;              // +0xFC
    uint32_t m_nField100;             // +0x100
    uint32_t m_nField104;             // +0x104
    uint32_t m_nField108;             // +0x108
    uint32_t m_nField10C;             // +0x10C
    uint32_t m_nField110;             // +0x110
    uint32_t m_nField114;             // +0x114
    uint32_t m_nField118;             // +0x118
    uint32_t m_nField11C;             // +0x11C
    uint32_t m_nField120;             // +0x120
    uint32_t m_nField124;             // +0x124
    uint32_t m_nField128;             // +0x128
    uint32_t m_nField12C;             // +0x12C
    uint32_t m_nField130;             // +0x130
    uint32_t m_nField134;             // +0x134
    uint32_t m_nField138;             // +0x138
    uint32_t m_nField13C;             // +0x13C
    Vector3 m_vEmitMin;               // +0x140
    Vector3 m_vEmitMax;               // +0x14C
    uint32_t m_nField158;             // +0x158
    uint32_t m_nField15C;             // +0x15C
    uint32_t m_nField160;             // +0x160
    uint32_t m_nField164;             // +0x164
    uint32_t m_nField168;             // +0x168
    CExoResRef m_resSound;            // +0x16C
    CExoResRef m_resImpact;           // +0x17C
    CExoResRef m_resSpawn;            // +0x18C
    uint32_t m_nField19C;             // +0x19C
    CExoResRef m_resTrail;            // +0x1A0
    uint32_t m_nField1B0;             // +0x1B0

    CParticleEmitterDesc& operator=(const CParticleEmitterDesc& rhs);
};

CParticleEmitterDesc& CParticleEmitterDesc::operator=(const CParticleEmitterDesc& rhs) {
    m_vPosition = rhs.m_vPosition;
    m_qOrientation = rhs.m_qOrientation;
    m_resTexture = rhs.m_resTexture;
    m_nField30 = rhs.m_nField30;
    m_nField34 = rhs.m_nField34;
    m_nField38 = rhs.m_nField38;
    m_nField3C = rhs.m_nField3C;
    m_nField40 = rhs.m_nField40;
    m_nField44 = rhs.m_nField44;
    m_vColorStart = rhs.m_vColorStart;
    m_vColorEnd = rhs.m_vColorEnd;
    m_nField60 = rhs.m_nField60;
    m_nField64 = rhs.m_nField64;
    m_vColorMid = rhs.m_vColorMid;
    m_nField74 = rhs.m_nField74;
    m_vVelocity = rhs.m_vVelocity;
    m_nField84 = rhs.m_nField84;
    m_vAcceleration = rhs.m_vAcceleration;
    m_nField94 = rhs.m_nField94;
    m_nField98 = rhs.m_nField98;
    m_nField9C = rhs.m_nField9C;
    m_nFieldA0 = rhs.m_nFieldA0;
    m_resSecondaryTex = rhs.m_resSecondaryTex;
    m_resTertiaryTex = rhs.m_resTertiaryTex;
    m_vScaleStart = rhs.m_vScaleStart;
    m_vScaleEnd = rhs.m_vScaleEnd;
    m_nFieldDC = rhs.m_nFieldDC;
    m_nFieldE0 = rhs.m_nFieldE0;
    m_nFieldE4 = rhs.m_nFieldE4;
    m_nFieldE8 = rhs.m_nFieldE8;
    m_nFieldEC = rhs.m_nFieldEC;
    m_nFieldF0 = rhs.m_nFieldF0;
    m_nFieldF4 = rhs.m_nFieldF4;
    m_nFieldF8 = rhs.m_nFieldF8;
    m_nFieldFC = rhs.m_nFieldFC;
    m_nField100 = rhs.m_nField100;
    m_nField104 = rhs.m_nField104;
    m_nField108 = rhs.m_nField108;
    m_nField10C = rhs.m_nField10C;
    m_nField110 = rhs.m_nField110;
    m_nField114 = rhs.m_nField114;
    m_nField118 = rhs.m_nField118;
    m_nField11C = rhs.m_nField11C;
    m_nField120 = rhs.m_nField120;
    m_nField124 = rhs.m_nField124;
    m_nField128 = rhs.m_nField128;
    m_nField12C = rhs.m_nField12C;
    m_nField130 = rhs.m_nField130;
    m_nField134 = rhs.m_nField134;
    m_nField138 = rhs.m_nField138;
    m_nField13C = rhs.m_nField13C;
    m_vEmitMin = rhs.m_vEmitMin;
    m_vEmitMax = rhs.m_vEmitMax;
    m_nField158 = rhs.m_nField158;
    m_nField15C = rhs.m_nField15C;
    m_nField160 = rhs.m_nField160;
    m_nField164 = rhs.m_nField164;
    m_nField168 = rhs.m_nField168;
    m_resSound = rhs.m_resSound;
    m_resImpact = rhs.m_resImpact;
    m_resSpawn = rhs.m_resSpawn;
    m_nField19C = rhs.m_nField19C;
    m_resTrail = rhs.m_resTrail;
    m_nField1B0 = rhs.m_nField1B0;
    return *this;
}
