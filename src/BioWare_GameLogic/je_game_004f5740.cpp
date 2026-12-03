// Function: je_game_004f5740
// Address:  0x004f5740 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:37:10.293Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5740
/*
 * Notes:
 * Purpose: Point-in-sphere containment test (sub_004f5740, BioWare_GameLogic.cpp). Computes the 3D displacement vector from the sphere center to the query point, invokes je_render_005c0960(const Vector3&) to evaluate Euclidean length on the x87 FPU stack, and returns 1 if the distance is less than or equal to the sphere radius, or 0 otherwise.
 * 
 * Struct offsets (ECX = this): m_vCenter (Vector3) at +0x08 (x at +0x08, y at +0x0C, z at +0x10), and m_fRadius (float) at +0x30. Padding/other fields at +0x00..+0x07 and +0x14..+0x2F are not accessed by this method.
 * 
 * ABI and codegen rationale: Non-static __thiscall member method taking const Vector3& pt (callee-cleanup ret 0x4) and returning int (BOOL: 1 or 0) in EAX. Declaring int res = 0 before the vector subtraction causes VC7.1 (/O2) to allocate EDI for the constant 0 (push edi; xor edi, edi) interleaved with the initial x87 fsub, store the 12-byte local diff on the stack frame (sub esp, 0xc), pass &diff to the __cdecl callee je_render_005c0960 (cleaned via add esp, 0x4), compare ST(0) against [esi+0x30] with fcomp/fnstsw ax/test ah, 0x41, set eax = 1, skip mov eax, edi with jnp when <=, and exit via the shared epilogue.
 * 
 * Edge cases: Exact surface hits (distance == m_fRadius) return 1 (inclusive <=). If either value is NaN, fcomp produces unordered condition flags (ah & 0x41 == 0x41, even parity), so jnp is not taken and the method safely returns 0.
 */

#include "je_common.h"

extern "C" float __cdecl je_render_005c0960(const Vector3& v);

struct CBioSphere {
    uint32_t m_pad0[2];
    Vector3 m_vCenter;
    uint32_t m_pad1[7];
    float m_fRadius;

    int sub_004f5740(const Vector3& pt);
};

int CBioSphere::sub_004f5740(const Vector3& pt) {
    int res = 0;
    Vector3 diff;
    diff.x = pt.x - m_vCenter.x;
    diff.y = pt.y - m_vCenter.y;
    diff.z = pt.z - m_vCenter.z;
    if (je_render_005c0960(diff) <= m_fRadius) {
        res = 1;
    }
    return res;
}
