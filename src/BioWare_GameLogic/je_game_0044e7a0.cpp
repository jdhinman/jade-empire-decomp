// Function: je_game_0044e7a0
// Address:  0x0044e7a0 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:20.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e7a0
/*
 * Notes:
 * Purpose: sub_0044e7a0 (BioWare_GameLogic.cpp, VA 0x0044e7a0, 133 B) is a game-logic helper called from multiple gameplay and AI routines (0x0044eba0, 0x0044f290, 0x0044fd70, 0x004d8e10, 0x004dec10) to enqueue/request a resource by name through the global resource manager when the provided string is non-empty.
 * 
 * Struct Offsets & Types:
 * - Global EngineContext* pointer: offset +0x9c holds ResourceManager* m_pResMan (cached into ESI before the string check).
 * - Argument 1 (const ResourceDesc& desc, [esp+0x4] at entry): 32-bit resource type/handle field at offset +0x8 (m_nResType).
 * - Argument 2 (const BioString& name, [esp+0x8] at entry): string object checked via je_crt_006538e0 (Compare against constant string) and passed to je_crt_00653540 to construct a 12-byte local ResourceKey (stack frame sub esp, 0xc at [ebp-0x18] / [esp+0x8] post-prologue).
 * - ResourceManager::RequestResource (je_res_00697840): __thiscall taking (const ResourceKey&, uint32_t nResType, bool bAsync=true); destructor je_render_005a1a50 tears down ResourceKey.
 * 
 * ABI & Codegen Rationale:
 * - Compiled as a non-static C++ member function (__thiscall, callee-clean ret 0x8 with unused ECX).
 * - Standard MSVC /EHsc SEH frame installs fs:0 with state -1, transitions state to 0 around RequestResource after ResourceKey construction, and resets to -1 before ~ResourceKey. Using uint32_t m_nData[3] avoids triggering /GS stack cookies.
 * - Caching g_pEngineContext->m_pResMan before name.Compare("") matches the early ds:<addr> / [eax+0x9c] load in ESI, while binding uint32_t nResType = desc.m_nResType after key construction reproduces the exact EAX/EDX register assignment.
 * 
 * Edge Cases:
 * - When name.Compare("") returns non-zero (empty/sentinel name), the function takes the early exit (jne to epilogue), skipping ResourceKey construction, the resource manager request, and destructor invocation while cleanly restoring the fs:0 SEH chain.
 */

#include "je_common.h"

struct BioString {
    char* m_sText;
    uint32_t m_nLength;
    int Compare(const char* sOther) const;
};

struct ResourceKey {
    uint32_t m_nData[3];
    ResourceKey(const BioString& name);
    ~ResourceKey();
};

struct ResourceDesc {
    uint32_t m_nField0;
    uint32_t m_nField4;
    uint32_t m_nResType;
};

struct ResourceManager {
    void RequestResource(const ResourceKey& key, uint32_t nResType, bool bAsync);
};

struct EngineContext {
    uint8_t m_pad[0x9c];
    ResourceManager* m_pResMan;
};

extern EngineContext* g_pEngineContext;

class GameLogic {
public:
    void sub_0044e7a0(const ResourceDesc& desc, const BioString& name);
};

void GameLogic::sub_0044e7a0(const ResourceDesc& desc, const BioString& name) {
    ResourceManager* pResMan = g_pEngineContext->m_pResMan;
    if (name.Compare("")) {
        return;
    }
    ResourceKey key(name);
    uint32_t nResType = desc.m_nResType;
    pResMan->RequestResource(key, nResType, true);
}
