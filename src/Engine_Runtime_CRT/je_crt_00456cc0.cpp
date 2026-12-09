// Function: je_crt_00456cc0
// Address:  0x00456cc0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:22:02.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456cc0
/*
 * Notes:
 * CActionNode::LoadFromGFF deserializes an action queue node's core fields (action ID, group ID, target area/object IDs, and 3D target coordinates) from a BioWare GFF structure.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`): `CActionNode*` with `unsigned int m_nActionId` (+0x0), `unsigned short m_nGroupId` (+0x4), `unsigned int m_oidTargetArea` (+0x8), `Vector3 m_vTargetLoc` (+0xC..+0x14), and `unsigned int m_oidTargetObject` (+0x18).
 * - `pGFF` (`[esp+0x4]`, saved in `ebx`): `CResGFF*` exposing `ReadFieldDWORD` (`0x651b70`), `ReadFieldWORD` (`0x651ae0`), and `ReadFieldFLOAT` (`0x651c70`).
 * - `pStruct` (`[esp+0x8]`, saved in `edi`): `CResStruct*` pointing to the serialized action struct.
 * 
 * Algorithm and Side Effects:
 * 1. Reads `ActionId` (DWORD), `GroupId` (WORD), `Target_Area` (DWORD), `Target_Object` (DWORD), and `Target_LocX`/`Target_LocY`/`Target_LocZ` (FLOAT) in order, passing default value `0` / `0.0f` and a local `&bSuccess` out-parameter.
 * 2. Stores each returned value into the corresponding `CActionNode` field (`fstp` for the three x87 float coordinates).
 * 3. Unconditionally returns `1`.
 * 
 * Edge Cases and Compiler Details:
 * - Zero-frame function with no conditional branches; MSVC 7.1 aliases the address-taken local `bSuccess` into the dead `pStruct` stack parameter slot (`[esp+0x18]` after `push 0x0`) while cycling `eax`/`ecx`/`edx` for the repeated `lea` argument pushes.
 */

#include "je_common.h"

struct CResStruct;

struct CResGFF {
    unsigned short ReadFieldWORD(CResStruct* pStruct, const char* szField, int* pSuccess, unsigned short nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStruct, const char* szField, int* pSuccess, unsigned int nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int* pSuccess, float fDefault);
};

class CActionNode {
public:
    unsigned int m_nActionId;
    unsigned short m_nGroupId;
    unsigned short m_pad06;
    unsigned int m_oidTargetArea;
    Vector3 m_vTargetLoc;
    unsigned int m_oidTargetObject;

    int LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
};

int CActionNode::LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct) {
    int bSuccess;
    m_nActionId = pGFF->ReadFieldDWORD(pStruct, "ActionId", &bSuccess, 0);
    m_nGroupId = pGFF->ReadFieldWORD(pStruct, "GroupId", &bSuccess, 0);
    m_oidTargetArea = pGFF->ReadFieldDWORD(pStruct, "Target_Area", &bSuccess, 0);
    m_oidTargetObject = pGFF->ReadFieldDWORD(pStruct, "Target_Object", &bSuccess, 0);
    m_vTargetLoc.x = pGFF->ReadFieldFLOAT(pStruct, "Target_LocX", &bSuccess, 0.0f);
    m_vTargetLoc.y = pGFF->ReadFieldFLOAT(pStruct, "Target_LocY", &bSuccess, 0.0f);
    m_vTargetLoc.z = pGFF->ReadFieldFLOAT(pStruct, "Target_LocZ", &bSuccess, 0.0f);
    return 1;
}
