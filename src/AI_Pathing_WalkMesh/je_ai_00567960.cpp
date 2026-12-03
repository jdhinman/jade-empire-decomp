// Function: je_ai_00567960
// Address:  0x00567960 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:31.625Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00567960
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp __thiscall member function (VA 0x00567960, 152 bytes, 40 instructions, callee-cleanup ret 0xc) on a walkmesh pathing agent object receiving a 12-byte (0xc) non-trivial by-value parameter (WalkMeshPathParam) with an out-of-line copy constructor (je_crt_00653540) and destructor (je_render_005a1a50). On entry, MSVC /EHsc installs an SEH frame (fs:0x0) with unwind state 0 covering the caller-constructed by-value parameter so any exception thrown during the body properly destroys it. The method first queries a global game-state manager (g_pGameStateManager->IsBlocked(), je_game_004092a0); if it returns non-zero, execution branches straight to parameter destruction (unwind state -1) and SEH teardown. When unblocked (eax == 0), it calls this->NotifyState(0x2c, 0) (je_crt_005653b0, letting the optimizer encode the zero argument via push eax), dereferences this+0x8c (WalkMeshContext*), and tests its sub-controller pointer at +0xb0 (PathController*). If non-null, it invokes SetActionCode(0x31) (je_ui_0052ca70), allocates 0xc bytes on the stack to copy-construct param (recording esp in the 4-byte stack temp slot), reloads [this+0x8c]->+0xb0 because the intervening calls may mutate state, and passes the copy by value to ApplyPathParam (je_crt_0055bc20). Edge cases: a null controller at [this+0x8c]+0xb0 safely skips both controller dispatches and still destroys param, whereas [this+0x8c] is assumed non-null whenever the global guard returns zero.
 */

#include "je_common.h"

struct WalkMeshPathParam {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;

    WalkMeshPathParam(const WalkMeshPathParam &other);
    ~WalkMeshPathParam();
};

struct GameStateManager {
    int32_t IsBlocked();
};

struct PathController {
    void SetActionCode(int32_t code);
    void ApplyPathParam(WalkMeshPathParam param);
};

struct WalkMeshContext {
    uint8_t m_pad00[0xb0];
    PathController *m_pController;
};

extern GameStateManager *g_pGameStateManager;

struct WalkMeshAgent {
    uint8_t m_pad00[0x8c];
    WalkMeshContext *m_pContext;

    void NotifyState(int32_t code, int32_t flag);
    void sub_00567960(WalkMeshPathParam param);
};

void WalkMeshAgent::sub_00567960(WalkMeshPathParam param) {
    if (g_pGameStateManager->IsBlocked() == 0) {
        NotifyState(0x2c, 0);
        if (m_pContext->m_pController != 0) {
            m_pContext->m_pController->SetActionCode(0x31);
            m_pContext->m_pController->ApplyPathParam(param);
        }
    }
}
