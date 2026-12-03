// Function: je_render_005d6bf0
// Address:  0x005d6bf0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:41.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6bf0
/*
 * Notes:
 * Purpose: Releases and destroys a tagged D3D9 renderer resource embedded inside a packed binary/stream buffer in Aurora_Renderer_D3D9.cpp. Calling convention & parameters: __cdecl free function taking (uint8_t* base [esp+4], uint32_t offset1 [esp+8], uint32_t offset2 [esp+0xc], bool isTypeA [esp+0x10]). Layout & offsets: Each record begins 4 bytes past the computed buffer offset (base + offset1 + offset2 + 4 when isTypeA is true, or base + offset1 + 4 when false), containing an unaligned 2-byte type tag (uint16_t at +0x4, expected 0xbc9 = 3017 for type A or 0x3 for type B) immediately followed at +0x6 (entry + 2) by a 4-byte polymorphic object pointer. The global engine context pointer (g_pEngineContext) stores an ErrorLogger* at offset +0x8 whose __thiscall reporting method takes (line, file, message) with line numbers 0x116 (278) and 0x15f (351). Behavior & ABI/codegen rationale: When the tag matches, the function invokes the type-specific __thiscall cleanup routine (je_crt_00641430 for type A, je_crt_00640e70 for type B) and then executes `delete res`, which checks for null (`test esi, esi`) and calls vtable slot 0 with flag 1 (MSVC scalar deleting destructor). Writing separate derived-type locals and `delete res` in each branch causes MSVC .NET 2003 (/O2) to tail-merge the two delete sequences into the shared epilogue while hoisting the `base` and `offset1` stack loads into the prologue before the branch, matching all 44 instructions identically. Edge cases: Tag mismatches log an error and return early without calling cleanup or deleting; a null resource pointer after cleanup safely skips the virtual destructor call, though CleanupA/CleanupB itself receives `this = res` without a prior null check.
 */

#include "je_common.h"

struct ErrorLogger {
    void ReportError(int line, const char* file, const char* msg);
};

struct EngineContext {
    uint32_t m_unk0;
    uint32_t m_unk4;
    ErrorLogger* m_pLogger;
};

extern EngineContext* g_pEngineContext;

struct RenderResource {
    virtual ~RenderResource();
};

struct RenderResourceA : public RenderResource {
    void CleanupA();
};

struct RenderResourceB : public RenderResource {
    void CleanupB();
};

void sub_005d6bf0(uint8_t* base, uint32_t offset1, uint32_t offset2, bool isTypeA) {
    if (isTypeA) {
        uint8_t* entry = base + offset1 + offset2 + 4;
        if (*(uint16_t*)entry != 0xbc9) {
            g_pEngineContext->m_pLogger->ReportError(0x116, "Aurora_Renderer_D3D9.cpp", "Invalid tag A");
            return;
        }
        RenderResourceA* res = *(RenderResourceA**)(entry + 2);
        res->CleanupA();
        delete res;
    } else {
        uint8_t* entry = base + offset1 + 4;
        if (*(uint16_t*)entry != 0x3) {
            g_pEngineContext->m_pLogger->ReportError(0x15f, "Aurora_Renderer_D3D9.cpp", "Invalid tag B");
            return;
        }
        RenderResourceB* res = *(RenderResourceB**)(entry + 2);
        res->CleanupB();
        delete res;
    }
}
