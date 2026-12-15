// Function: je_res_0069bf10
// Address:  0x0069bf10 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:32:08.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069bf10
/*
 * Notes:
 * Role & Subsystem:
 * Resource/scripting dispatch method (`CScriptExecutionUnit::DispatchRequest`) in the Jade Empire: Special Edition resource & scripting subsystem (`Resource_Scripting.cpp`, VA 0x0069bf10, 144 bytes). Allocates a transient 20-byte request descriptor, dispatches it against the active slot of the owning runtime context, frees the descriptor, and finalizes execution on success.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, saved in `edi`): `CScriptExecutionUnit` with:
 *   - `+0x00`: `CScriptRuntimeContext* m_pContext` — runtime context holding `m_nActiveSlot` (`int` at `+0x0c`) and an inline array of 40-byte (`0x28`) `CScriptSlotEntry` records starting at `+0x10` (with `m_nParamA` at `+0x10` and `m_nParamB` at `+0x14`).
 *   - `+0x04`: `void* m_pData` — execution unit payload passed as the first argument to `ExecuteSlotRequest`.
 * - `nMode` (`[esp+0x4]`, saved in `ebp`, `int`): request mode; `1` clears `m_bFlag` to `0`, any other value sets `m_bFlag` to `1`.
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates `bFlag = (nMode != 1)` and locates the active 40-byte slot entry `&m_pContext->m_aSlots[m_pContext->m_nActiveSlot]` (`eax + ecx*40 + 0x10`).
 * 2. Allocates a 20-byte (`0x14`) `CScriptRequest` via `operator new` (VA 0x006b27aa) with an inline non-throwing constructor zeroing offsets `+0x00`, `+0x04`, `+0x08`, `+0x10` and setting `+0x0c = -1`.
 * 3. Populates `m_bFlag`, `m_nMode`, and `m_pOwner = this`.
 * 4. Calls `m_pContext->ExecuteSlotRequest(m_pData, pSlot->m_nParamA, pSlot->m_nParamB, pRequest)` (VA 0x00695b70) and immediately frees `pRequest` via `operator delete` (VA 0x006b2306).
 * 5. If `nResult < 0`, returns `0`; otherwise invokes `FinalizeExecution(0, 1)` (VA 0x0069baf0) and returns its result.
 * 
 * Compiler Codegen Details:
 * Caching `CScriptRuntimeContext* pCtx = m_pContext;` before the call causes MSVC 7.1 `/O2` to load `ecx = [edi]` before `push esi; push eax;` and load `eax = [edi+0x4]` after `push eax`, matching all 60/60 instructions with zero stack delta.
 */

#include "je_common.h"

class CScriptExecutionUnit;

struct CScriptRequest {
    int m_bFlag;
    int m_nMode;
    int m_nField08;
    int m_nStatus;
    CScriptExecutionUnit* m_pOwner;

    CScriptRequest() {
        m_bFlag = 0;
        m_nMode = 0;
        m_nField08 = 0;
        m_pOwner = 0;
        m_nStatus = -1;
    }
};

struct CScriptSlotEntry {
    unsigned char m_pad00[0x10];
    uint32_t m_nParamA;
    uint32_t m_nParamB;
    unsigned char m_pad18[0x10];
};

class CScriptRuntimeContext {
public:
    unsigned char m_pad00[0x0c];
    int m_nActiveSlot;
    CScriptSlotEntry m_aSlots[1];

    int ExecuteSlotRequest(void* pData, uint32_t nParamA, uint32_t nParamB, CScriptRequest* pRequest);
};

class CScriptExecutionUnit {
public:
    CScriptRuntimeContext* m_pContext;
    void* m_pData;

    int FinalizeExecution(int nMode, int bCommit);
    int DispatchRequest(int nMode);
};

int CScriptExecutionUnit::DispatchRequest(int nMode) {
    int bFlag = (nMode != 1);
    CScriptSlotEntry* pSlot = &m_pContext->m_aSlots[m_pContext->m_nActiveSlot];

    CScriptRequest* pRequest = new CScriptRequest();
    pRequest->m_bFlag = bFlag;
    pRequest->m_nMode = nMode;
    pRequest->m_pOwner = this;

    CScriptRuntimeContext* pCtx = m_pContext;
    int nResult = pCtx->ExecuteSlotRequest(m_pData, pSlot->m_nParamA, pSlot->m_nParamB, pRequest);
    delete pRequest;

    if (nResult < 0) {
        return 0;
    }
    return FinalizeExecution(0, 1);
}
