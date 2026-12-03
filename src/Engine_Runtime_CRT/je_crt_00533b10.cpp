// Function: je_crt_00533b10
// Address:  0x00533b10 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:22:28.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533b10
/*
 * Notes:
 * Purpose: retargets a runtime controller. It hands the new target id to the controller's embedded container at +0x28c, refreshes the controller's own state, then builds a temporary 16-byte resource on the stack and dispatches it to the global manager's sub-manager with both flags set to 1, after clearing the sub-manager's active byte at +0xC. Callers include AI (je_ai_00428350), game logic (je_game_0049c020) and several runtime functions, so this is a common "switch target and notify" path. Invariants: targetId is passed unchanged to both SetTarget and DispatchResource; the sub-manager flag is cleared before dispatch, not after, so DispatchResource sees it as 0; the temporary resource is destroyed on both normal exit and exception unwind (EH state -1 before the destructor call). Layout facts a modder must keep: controller container at +0x28c, global manager sub-manager pointer at +0x10, sub-manager flag byte at +0xC, ScopedResource is 16 bytes. Compiler lesson for this project: the sandbox builds with /GS, so any local struct that is a char array of 5+ bytes gets a cookie; if the target frame has no cookie, type the storage as dwords (or the real field types).
 */

#include "je_common.h"

struct ScopedResource {
    uint32_t m_words[4];
    ScopedResource();
    ~ScopedResource();
};

struct MemberContainer {
    void SetTarget(uint32_t targetId);
};

struct GlobalSubManager {
    uint8_t pad00[0x0c];
    uint8_t m_activeFlag;
    void DispatchResource(uint32_t targetId, ScopedResource* res, int32_t flagA, int32_t flagB);
};

struct GlobalManager {
    uint8_t pad00[0x10];
    GlobalSubManager* m_subManager;
};

extern GlobalManager* g_globalManager;

struct RuntimeController {
    uint8_t pad00[0x28c];
    MemberContainer m_container;

    void RefreshState();
    void sub_00533b10(uint32_t targetId);
};

void RuntimeController::sub_00533b10(uint32_t targetId) {
    m_container.SetTarget(targetId);
    RefreshState();
    ScopedResource resource;
    GlobalSubManager* subMgr = g_globalManager->m_subManager;
    subMgr->m_activeFlag = 0;
    subMgr->DispatchResource(targetId, &resource, 1, 1);
}
