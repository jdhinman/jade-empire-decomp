// Function: je_game_00481de0
// Address:  0x00481de0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:48:59.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481de0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora/NWScript virtual machine command handler in BioWare_GameLogic.cpp. Reads a 32-bit state/object value from the active game world state (`g_pEngineContext->m_pWorldState->m_nCurrentObjectId`), pushes it onto the script VM stack via `m_pScriptRuntime->PushObjectId`, and returns an NWScript execution status code (`0` on success, `-99` on stack push failure).
 * 
 * Parameters & Layout:
 * - `this` (ECX, unused): Script command table/handler object (`__thiscall` with 2 stack args, `ret 0x8`).
 * - `nCommandId` (`[esp+0x4]`, `int`): NWScript command ID (unused).
 * - `nNumParams` (`[esp+0x8]`, `int`): Number of script parameters (unused).
 * - Global `CEngineContext* g_pEngineContext`:
 *   - Offset +0x9c (`CScriptRuntime* m_pScriptRuntime`): Script VM instance.
 *   - Offset +0xa0 (`CGameWorldState* m_pWorldState`): Active world/module state, whose offset `+0x1a0` holds the 32-bit value to push.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_pEngineContext`, extracts `m_pScriptRuntime` (`+0x9c`) and `m_pWorldState` (`+0xa0`), and reads `m_pWorldState->m_nCurrentObjectId` (`+0x1a0`).
 * 2. Calls `m_pScriptRuntime->PushObjectId(value)`.
 * 3. Maps the boolean/integer result branchlessly: returns `0` if non-zero, or `-99` (`0xffffff9d`, NWScript `CVirtualMachine::ERROR_STACK_OVERFLOW` / command error) if zero.
 * 
 * Edge Cases & Codegen Details:
 * - MSVC 7.1 (/O2) converts `cond ? 0 : -99` into the branchless sequence `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`, requiring no jumps or stack frame.
 */

class CScriptRuntime {
public:
    int PushObjectId(int nObjectId);
};

class CGameWorldState {
public:
    unsigned char m_pad00[0x1a0];
    int m_nCurrentObjectId;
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
    int ExecuteGetCurrentObject(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteGetCurrentObject(int nCommandId, int nNumParams) {
    CScriptRuntime* pVM = g_pEngineContext->m_pScriptRuntime;
    CGameWorldState* pWorld = g_pEngineContext->m_pWorldState;
    return pVM->PushObjectId(pWorld->m_nCurrentObjectId) ? 0 : -99;
}
