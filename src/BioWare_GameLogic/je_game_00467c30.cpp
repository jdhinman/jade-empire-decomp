// Function: je_game_00467c30
// Address:  0x00467c30 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:23:45.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467c30
/*
 * Notes:
 * Behaviour. CAnimNode::UpdateLoops is a small state-refresh routine on an animation node. It first guards against a missing controller: it loads the controller pointer stored at this+0x30 and bails out to the epilogue when that pointer is null. It then reads a single status byte at controller+0xf0 and compares it against 1; any value other than 1 also falls through to the epilogue. Only when the controller exists and its status byte equals 1 does the function fire three animation-loop start requests, one per loop layer.
 * 
 * Calls. Each request is a non-static member call on the controller object (this pointer in ECX, arguments on the stack, callee pops 0x14 bytes). The five arguments are, in source order: a loop name string ("animloop1", "animloop2", "animloop3"), a start time of 1.0f, a loop count of 8, a flags/offset value of 0, and an end time of -1.0f. The identical numeric tuple with three different names suggests three parallel animation channels (base loop plus two overlay loops) being restarted in lockstep. The callee returns a bool and walks its own internal lists, dispatching a virtual call per element, but the caller discards the result.
 * 
 * Codegen notes. The controller pointer is re-read from this+0x30 before every call instead of being cached in a callee-saved register: that is what the original compiler emitted, because the callee may write memory, so a compliant C++ source must address m_controller through the object each time. Both floating point arguments are compile-time constants and MSVC 2003 with /O2 folds their bit patterns directly into push immediates (0x3F800000 for 1.0f and 0xBF800000 for -1.0f) rather than materialising them through a temporary. The two guards share one tail label, which is what short-circuit evaluation of the conjunction produces without extra branches.
 * 
 * Role in engine. This is the per-frame or per-state-transition hook that restarts looping animations after a state change: the flag at controller+0xf0 looks like an "animation enabled/playing" mode selector, and only mode 1 (looping) triggers the restart. * /
 * 
 * struct CAnimController {
 *     char pad[0xf0];
 *     unsigned char m_state;
 * 
 *     bool PlayLoop(const char* name, float start, int loops, int flags, float end);
 * };
 * 
 * struct CAnimNode {
 *     char pad[0x30];
 *     CAnimController* m_controller;
 * 
 *     void UpdateLoops();
 * };
 * 
 * void CAnimNode::UpdateLoops()
 * {
 *     if (m_controller != 0 && m_controller->m_state == 1) {
 *         m_controller->PlayLoop("animloop1", 1.0f, 8, 0, -1.0f);
 *         m_controller->PlayLoop("animloop2", 1.0f, 8, 0, -1.0f);
 *         m_controller->PlayLoop("animloop3", 1.0f, 8, 0, -1.0f);
 *     }
 * }
 */

#include "je_common.h"

struct CAnimController {
    char pad[0xf0];
    unsigned char m_state;

    bool PlayLoop(const char* name, float start, int loops, int flags, float end);
};

struct CAnimNode {
    char pad[0x30];
    CAnimController* m_controller;

    void UpdateLoops();
};

void CAnimNode::UpdateLoops()
{
    if (m_controller != 0 && m_controller->m_state == 1) {
        m_controller->PlayLoop("animloop1", 1.0f, 8, 0, -1.0f);
        m_controller->PlayLoop("animloop2", 1.0f, 8, 0, -1.0f);
        m_controller->PlayLoop("animloop3", 1.0f, 8, 0, -1.0f);
    }
}
