// Function: je_ai_00401000
// Address:  0x00401000 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T15:43:36.416Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401000
/*
 * Notes:
 * GFF field-lookup trampoline in AI_Pathing_WalkMesh. sub_00401000 is a __thiscall member (ret 0x10, four stack args) reached from je_crt_004cb340. Semantics: when the second and fourth stack arguments compare equal it short-circuits with TRUE (the record is considered already present); otherwise it tail-forwards to CResGFF::WriteFieldDWORD (je_res_00652600) passing the first three arguments through as (pStruct, nValue, szFieldID), reinterpreting this as the CResGFF* — the ecx register is carried untouched into the callee, which is why the compiled tail is a bare push/push/load/push/call with no ecx setup. The short-circuit-returning-1 shape plus the WriteFieldDWORD tail matches the gold-repo CResGFF serializer family documented in je_ai_004013a0.cpp, where je_res_00652600 is modeled with the same (CResStruct*, uint32_t, const char*) signature. A free-function __stdcall spelling reproduces the guard block but MSVC schedules the tail pushes with different register roles (66.67%); only the member-function thiscall spelling keeps eax live across the jne and reloads the third argument through the shifted esp addressing, byte-matching all 12 instructions. Free-standing __thiscall on extern C is rejected by MSVC .NET 2003 as C4234 reserved, so the class-member form is the canonical reproduction vehicle for this ABI.
 */

struct CResStruct;
struct CResGFF
{
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldID);
};
struct CWalkMesh
{
    int32_t sub_00401000(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
};
int32_t CWalkMesh::sub_00401000(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == a3)
        return 1;
    CResGFF* gff = (CResGFF*)this;
    return gff->WriteFieldDWORD((CResStruct*)a0, a1, (const char*)a2);
}
