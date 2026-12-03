// Function: je_crt_0051ea70
// Address:  0x0051ea70 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:14.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ea70
/*
 * Notes:
 * Purpose: Deserializes a game object from a BioWare GFF reader (CResGFF) and struct handle (CResStruct*). First delegates loading to an embedded subobject at offset +0x4, invokes the second virtual slot (vtable+0x4) on `this` passing `&m_sub`, and then reads two GFF fields: a signed 32-bit integer (default -1) stored at offset +0x44, and an unsigned byte/boolean (default 0) zero-extended via movzx into offset +0x50. Struct offsets: +0x00 vptr, +0x04 embedded subobject (0x40 bytes), +0x44 int32_t field, +0x50 int32_t field. ABI & codegen: __thiscall with 2 stack arguments (ret 0x8). Caching pStruct in ebx allows MSVC to reuse the dead stack argument slot [esp+0x1c] for the uninitialized local `bSuccess` out-reference, avoiding extra stack allocation. Edge cases: assumes valid non-null pGff and pStruct; falls back to defaults (-1 and 0) when GFF keys are missing, and ignores return values from m_sub.Load and VFunc1.
 */

#include "je_common.h"

struct CResStruct;

class CResGFF {
public:
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szName, int32_t& bSuccess, int32_t nDefault);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szName, int32_t& bSuccess, uint8_t nDefault);
};

class CSubObj {
public:
    uint8_t pad[0x40];
    void Load(CResGFF* pGff, CResStruct* pStruct);
};

class CTarget {
public:
    virtual void VFunc0();
    virtual void VFunc1(CSubObj* pSub);
    CSubObj m_sub;
    int32_t m_nField44;
    int32_t m_nField48;
    int32_t m_nField4c;
    int32_t m_nField50;

    void Load(CResGFF* pGff, CResStruct* pStruct);
};

void CTarget::Load(CResGFF* pGff, CResStruct* pStruct) {
    int32_t bSuccess;
    m_sub.Load(pGff, pStruct);
    VFunc1(&m_sub);
    m_nField44 = pGff->ReadFieldINT(pStruct, "Field1", bSuccess, -1);
    m_nField50 = pGff->ReadFieldBYTE(pStruct, "Field2", bSuccess, 0);
}
