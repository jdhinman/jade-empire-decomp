// Function: je_game_004562d0
// Address:  0x004562d0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:32:11.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004562d0
/*
 * Notes:
 * Purpose: Deserializes three floating-point fields from a BioWare GFF struct (CResGFF::ReadFieldFLOAT at je_res_00651c70, called three times with default 0.0f) and derives a fourth cached quotient field, always returning 1 (TRUE). Called from je_crt_004564a0.
 * 
 * Struct Layout (CGameParam, size >= 0x14 bytes):
 * - +0x00 (uint32_t m_nReserved): Untouched by this loader (typically vtable pointer or object header).
 * - +0x04 (float m_fField4): First GFF float field; used as the numerator when computing +0x10.
 * - +0x08 (float m_fField8): Second GFF float field.
 * - +0x0C (float m_fFieldC): Third GFF float field; used as the divisor when computing +0x10.
 * - +0x10 (float m_fField10): Derived value set to m_fField4 / m_fFieldC when m_fFieldC != 0.0f, or 0.0f otherwise.
 * 
 * ABI & Codegen Rationale:
 * - Compiled as a non-static __thiscall member function (this in ECX, saved to ESI; 2 stack arguments pGFF and pStruct cleaned via ret 0x8; int return value 1 in EAX).
 * - After pStruct is enregistered into EDI, MSVC .NET 2003 (/O2 /Oy) reuses the dead incoming stack slot of pStruct ([esp+0x18] after push 0x0) for the address-taken local int bSuccess passed to ReadFieldFLOAT, avoiding any stack-frame allocation.
 * - The third ReadFieldFLOAT return value is stored with non-popping fst [esi+0xC], compared against 0.0f via fld/fld st(1)/fucompp/fnstsw ax/test ah,0x44/jnp while remaining on the x87 stack, and consumed directly by fdiv st, st(1) on the non-zero path before fstp st(0) clears ST(0) on both exits. Setting EAX=1 is hoisted above jnp because both paths return 1.
 * 
 * Edge Cases & Modding Notes:
 * - If the third GFF field is 0.0f, -0.0f, or omitted (defaulting to 0.0f), division is skipped and +0x10 is explicitly zeroed via immediate store (0x00000000), preventing Inf/NaN.
 * - The bSuccess output from ReadFieldFLOAT is discarded on all three reads; missing fields silently fall back to 0.0f.
 */

#include "je_common.h"

struct CResStruct;

class CResGFF {
public:
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szLabel, int& bSuccess, float fDefault);
};

class CGameParam {
public:
    uint32_t m_nReserved;
    float m_fField4;
    float m_fField8;
    float m_fFieldC;
    float m_fField10;

    int sub_004562d0(CResGFF* pGFF, CResStruct* pStruct);
};

int CGameParam::sub_004562d0(CResGFF* pGFF, CResStruct* pStruct) {
    int bSuccess;
    m_fField4 = pGFF->ReadFieldFLOAT(pStruct, "Field4", bSuccess, 0.0f);
    m_fField8 = pGFF->ReadFieldFLOAT(pStruct, "Field8", bSuccess, 0.0f);
    m_fFieldC = pGFF->ReadFieldFLOAT(pStruct, "FieldC", bSuccess, 0.0f);
    if (m_fFieldC != 0.0f) {
        m_fField10 = m_fField4 / m_fFieldC;
    } else {
        m_fField10 = 0.0f;
    }
    return 1;
}
