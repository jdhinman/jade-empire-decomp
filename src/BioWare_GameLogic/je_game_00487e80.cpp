// Function: je_game_00487e80
// Address:  0x00487e80 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:50:13.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487e80
/*
 * Notes:
 * Subsystem & Role:
 * Aurora/NWScript virtual machine command handler in BioWare_GameLogic.cpp. Sibling to other world-state getter commands, reading the 32-bit object/state identifier at offset `+0x30c` of `g_pEngineContext->m_pWorldState`, pushing it onto the script VM stack, and returning an NWScript status code (`0` on success, `-99` on stack push failure).
 * 
 * Parameters & Layout:
 * - `this` (ECX, unused): Script command handler object (`__thiscall` with 2 stack args, `ret 0x8`).
 * - `nCommandId` (`[esp+0x4]`, `int`): NWScript command ID (unused).
 * - `nNumParams` (`[esp+0x8]`, `int`): Number of script parameters (unused).
 * - Global `CEngineContext* g_pEngineContext`:
 *   - Offset +0x9c (`CScriptRuntime* m_pScriptRuntime`): Script VM instance.
 *   - Offset +0xa0 (`CGameWorldState* m_pWorldState`): Active world/module state, whose offset `+0x30c` holds the 32-bit object ID pushed to the VM stack.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `m_pScriptRuntime` (`+0x9c`) and `m_pWorldState` (`+0xa0`) from `g_pEngineContext`, then loads `m_pWorldState->m_nActiveTargetObjectId` (`+0x30c`).
 * 2. Calls `m_pScriptRuntime->PushObjectId(value)`.
 * 3. Converts the boolean result branchlessly to `0` (success) or `-99` (`0xffffff9d`, VM stack error).
 * 
 * Edge Cases & Codegen Details:
 * - Caching both subsystem pointers in locals produces the exact `ecx = [eax+0x9c]`, `eax = [eax+0xa0]`, `eax = [eax+0x30c]` register allocation order under MSVC 7.1 (/O2), followed by `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d; ret 8`.
 */

class CScriptRuntime {
public:
    int PushObjectId(int nObjectId);
};

class CGameWorldState {
public:
    unsigned char m_pad00[0x30c];
    int m_nActiveTargetObjectId;
};

class CEngineContext {
public:
    unsigned char m_pad00[0x9c];
    CScriptRuntime* m_pScriptRuntime;
    CGameWorldState* m_pWorldState;
};

extern CEngineContext* g_pEngineContext;

class CScriptCommandHandler {
public:
    int ExecuteGetActiveTargetObject(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteGetActiveTargetObject(int nCommandId, int nNumParams) {
    CScriptRuntime* pVM = g_pEngineContext->m_pScriptRuntime;
    CGameWorldState* pWorld = g_pEngineContext->m_pWorldState;
    return pVM->PushObjectId(pWorld->m_nActiveTargetObjectId) ? 0 : -99;
}
