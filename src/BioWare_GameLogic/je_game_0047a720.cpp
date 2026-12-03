// Function: je_game_0047a720
// Address:  0x0047a720 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:20:48.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a720
/*
 * Notes:
 * Purpose: sub_0047a720 (BioWare_GameLogic.cpp, 132 bytes) is a 4-argument __stdcall serialization/resource dispatch callback. It initializes a local 32-bit field identifier/sentinel (nFieldValue) to -1 (0xFFFFFFFF), invokes CResStream::ProcessField (je_res_00652490) with (&nFieldValue, pContext, g_szFieldTag, nMode) to read or write the tagged field, and then dispatches to one of three CGameSerializer __thiscall member functions based on nMode.
 * 
 * ABI & Stack Layout: Uses __stdcall callee-cleanup (ret 0x10) with arguments at entry [esp+0x4]=nMode, [esp+0x8]=pSerializer, [esp+0xC]=pStream, and [esp+0x10]=pContext. MSVC .NET 2003 allocates the 4-byte local nFieldValue via a 1-byte push ecx instruction before saving esi (nMode) and edi (pStream), placing nFieldValue at [esp+0x8] in the active frame. The store mov dword ptr [esp+0x18], 0xFFFFFFFF is scheduled immediately before calling je_res_00652490 after pushing its 4 stack arguments. All four callees use implicit C++ __thiscall (this in ecx, callee cleans stack): je_res_00652490 takes 4 stack arguments on pStream, while je_game_005104d0, je_crt_00478610, and je_crt_00478ac0 each take (pStream, &nFieldValue) on pSerializer.
 * 
 * Codegen Rationale & Edge Cases: The original source explicitly tests nMode == 0, then nMode == 2, then nMode == 1 using if/else-if branches rather than a switch statement (MSVC 2003 compiles switch(nMode) over {0,1,2} into a mov eax, esi / sub / dec chain instead of test esi, esi / cmp esi, 2 / cmp esi, 1). For nMode == 0, je_game_005104d0 is invoked and sub_0047a720 unconditionally returns 1. For nMode == 2 and nMode == 1, the integer return value from je_crt_00478610 or je_crt_00478ac0 is propagated directly in eax. Any other nMode value falls through and returns 0 without invoking a serializer handler, though ProcessField is always called first. Modders hooking this routine should preserve the -1 sentinel initialization and __stdcall stack cleanup (16 bytes).
 */

#include "je_common.h"

class CResStream {
public:
    // je_res_00652490: reads or writes a 32-bit field according to nMode.
    void ProcessField(int32_t* pValue, void* pContext, const char* szFieldName, int32_t nMode);
};

class CGameSerializer {
public:
    // je_game_005104d0: mode 0 handler (return value ignored by caller).
    void HandleModeZero(CResStream* pStream, int32_t* pValue);
    // je_crt_00478610: mode 2 handler returning status code.
    int32_t HandleModeTwo(CResStream* pStream, int32_t* pValue);
    // je_crt_00478ac0: mode 1 handler returning status code.
    int32_t HandleModeOne(CResStream* pStream, int32_t* pValue);
};

extern const char g_szFieldTag[];

int32_t __stdcall sub_0047a720(int32_t nMode, CGameSerializer* pSerializer, CResStream* pStream, void* pContext) {
    int32_t nFieldValue = -1;
    pStream->ProcessField(&nFieldValue, pContext, g_szFieldTag, nMode);
    if (nMode == 0) {
        pSerializer->HandleModeZero(pStream, &nFieldValue);
        return 1;
    }
    if (nMode == 2) {
        return pSerializer->HandleModeTwo(pStream, &nFieldValue);
    }
    if (nMode == 1) {
        return pSerializer->HandleModeOne(pStream, &nFieldValue);
    }
    return 0;
}
