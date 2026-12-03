// Function: je_render_005ba550
// Address:  0x005ba550 (1190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:28:08.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ba550
/*
 * Notes:
 * Purpose: sub_005ba550 in Aurora_Renderer_D3D9.cpp is a __cdecl material/shader parameter dispatcher taking (const char* line, void* materialData, void* paramContext, void* parseFlags). It evaluates seven sequential 3-way prefix groups via je_render_005b6600(line) and je_crt_006b56cc(tag, token), routing each matched directive to one of three 7-argument __cdecl parsers (base parser, je_render_005b97e0, je_render_005b9aa0) with value pointer line + offset, target material struct byte offset, and index -1, then unconditionally calls a trailing 4-argument finalization parser. Struct offsets and string prefix skip lengths follow a fixed (+0, +3, +9) cadence per group: offset 0x44 (+0x05/+0x08/+0x0e), 0x5c (+0x0b/+0x0e/+0x14), 0xa4 (+0x0d/+0x10/+0x16), 0x50 (+0x06/+0x09/+0x0f), 0x58 (+0x0c/+0x0f/+0x15), 0x6c (+0x14/+0x17/+0x1d), and 0x90 (+0x0a/+0x0d/+0x13). ABI/codegen rationale: under MSVC 2003 /O2 /Ob2 /Oy, callee-saved registers esi/ebp/ebx/edi hold the four arguments; je_render_005b6600(line) as the second argument to je_crt_006b56cc defers cleanup into add esp, 0xc, while its call as the first argument to the 7-arg parsers requires immediate add esp, 4 before pushing eax; groups 1-6 tail-merge add esp, 0x1c, and group 7 tail-duplicates the trailing 4-arg call and epilogue across all three branches. Edge cases: groups are evaluated sequentially rather than as a single mutually-exclusive chain, the trailing helper always runs even if no tag matches, and je_render_005b6600(line) is called twice on a match so it must remain idempotent.
 */

#include "je_common.h"

extern "C" {
const char* __cdecl je_render_005b6600(const char* line);
int __cdecl je_crt_006b56cc(const char* expectedTag, const char* token);
void __cdecl ParseMaterialParamBase(const char* token, const char* valueText, void* materialData, void* paramContext, void* parseFlags, int fieldOffset, int index);
void __cdecl je_render_005b97e0(const char* token, const char* valueText, void* materialData, void* paramContext, void* parseFlags, int fieldOffset, int index);
void __cdecl je_render_005b9aa0(const char* token, const char* valueText, void* materialData, void* paramContext, void* parseFlags, int fieldOffset, int index);
void __cdecl ParseMaterialParamFinal(const char* line, void* materialData, void* paramContext, void* parseFlags);
}

void __cdecl sub_005ba550(const char* line, void* materialData, void* paramContext, void* parseFlags)
{
    if (je_crt_006b56cc("param1_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x05, materialData, paramContext, parseFlags, 0x44, -1);
    } else if (je_crt_006b56cc("param1_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x08, materialData, paramContext, parseFlags, 0x44, -1);
    } else if (je_crt_006b56cc("param1_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x0e, materialData, paramContext, parseFlags, 0x44, -1);
    }

    if (je_crt_006b56cc("param2_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x0b, materialData, paramContext, parseFlags, 0x5c, -1);
    } else if (je_crt_006b56cc("param2_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x0e, materialData, paramContext, parseFlags, 0x5c, -1);
    } else if (je_crt_006b56cc("param2_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x14, materialData, paramContext, parseFlags, 0x5c, -1);
    }

    if (je_crt_006b56cc("param3_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x0d, materialData, paramContext, parseFlags, 0xa4, -1);
    } else if (je_crt_006b56cc("param3_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x10, materialData, paramContext, parseFlags, 0xa4, -1);
    } else if (je_crt_006b56cc("param3_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x16, materialData, paramContext, parseFlags, 0xa4, -1);
    }

    if (je_crt_006b56cc("param4_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x06, materialData, paramContext, parseFlags, 0x50, -1);
    } else if (je_crt_006b56cc("param4_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x09, materialData, paramContext, parseFlags, 0x50, -1);
    } else if (je_crt_006b56cc("param4_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x0f, materialData, paramContext, parseFlags, 0x50, -1);
    }

    if (je_crt_006b56cc("param5_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x0c, materialData, paramContext, parseFlags, 0x58, -1);
    } else if (je_crt_006b56cc("param5_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x0f, materialData, paramContext, parseFlags, 0x58, -1);
    } else if (je_crt_006b56cc("param5_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x15, materialData, paramContext, parseFlags, 0x58, -1);
    }

    if (je_crt_006b56cc("param6_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x14, materialData, paramContext, parseFlags, 0x6c, -1);
    } else if (je_crt_006b56cc("param6_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x17, materialData, paramContext, parseFlags, 0x6c, -1);
    } else if (je_crt_006b56cc("param6_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x1d, materialData, paramContext, parseFlags, 0x6c, -1);
    }

    if (je_crt_006b56cc("param7_base", je_render_005b6600(line)) == 0) {
        ParseMaterialParamBase(je_render_005b6600(line), line + 0x0a, materialData, paramContext, parseFlags, 0x90, -1);
    } else if (je_crt_006b56cc("param7_varA", je_render_005b6600(line)) == 0) {
        je_render_005b97e0(je_render_005b6600(line), line + 0x0d, materialData, paramContext, parseFlags, 0x90, -1);
    } else if (je_crt_006b56cc("param7_varB", je_render_005b6600(line)) == 0) {
        je_render_005b9aa0(je_render_005b6600(line), line + 0x13, materialData, paramContext, parseFlags, 0x90, -1);
    }

    ParseMaterialParamFinal(line, materialData, paramContext, parseFlags);
}
