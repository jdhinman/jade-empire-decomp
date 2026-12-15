// Function: je_crt_00569b90
// Address:  0x00569b90 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:04:59.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569b90
/*
 * Notes:
 * CSessionHandler::TriggerInitialTransition (0x00569b90, 66 bytes, Engine_Runtime_CRT.cpp) executes a one-shot initialization or state-transition dispatch guarded by a function-local static flag.
 * 
 * Signature & ABI:
 * - __thiscall member function (this in ECX, 0 stack args, plain `ret`), returning void.
 * 
 * Key struct offsets & globals:
 * - Function-local static `s_bTriggered` (0x0076cc70): 32-bit one-shot guard; once set to 1, subsequent calls return immediately.
 * - CSessionHandler+0x28 (m_pSubSystem): pointer to a polymorphic subsystem object whose vtable[0] (`GetContainer(int32_t)`) returns a `CSlotContainer*`.
 * - CSessionHandler+0x127C (m_bUseStateController): 32-bit flag selecting between the subsystem slot reset path and the global state controller path.
 * - g_pStateController (0x0076c92c): global `CStateController*` whose __thiscall method at 0x00669280 (`SetPendingState(uint16_t, int32_t, int32_t)`) queues state 0x24B8 (9400).
 * 
 * Algorithm & codegen notes:
 * 1. If `s_bTriggered == 0`, sets `s_bTriggered = 1` and branches on `m_bUseStateController`.
 * 2. When 0, calls `m_pSubSystem->GetContainer(0x63)->ClearSlot(0)` (0x005653b0); otherwise calls `g_pStateController->SetPendingState(0x24B8, 0, 0)` (0x00669280).
 * 3. Because `s_bTriggered` is a function-local static (non-aliasing with `this`), MSVC 7.1 (/O2 /Oy) schedules `cmp [ecx+0x127c], 0` before `mov s_bTriggered, 1` and hoists the common rightmost argument `push 0` before the `jne`.
 */

#include "je_common.h"

class CSlotContainer {
public:
    void ClearSlot(int32_t nSlotIndex);
};

class CSubSystem {
public:
    virtual CSlotContainer* GetContainer(int32_t nContainerId);
};

class CStateController {
public:
    void SetPendingState(uint16_t nStateId, int32_t bImmediate, int32_t nParam);
};

extern CStateController* g_pStateController;

class CSessionHandler {
public:
    uint8_t m_pad00[0x28];
    CSubSystem* m_pSubSystem;
    uint8_t m_pad2C[0x1250];
    int32_t m_bUseStateController;

    void TriggerInitialTransition();
};

void CSessionHandler::TriggerInitialTransition() {
    static int32_t s_bTriggered = 0;
    if (s_bTriggered == 0) {
        s_bTriggered = 1;
        if (m_bUseStateController == 0) {
            m_pSubSystem->GetContainer(0x63)->ClearSlot(0);
        } else {
            g_pStateController->SetPendingState(0x24B8, 0, 0);
        }
    }
}
