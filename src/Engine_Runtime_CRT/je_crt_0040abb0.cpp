// Function: je_crt_0040abb0
// Address:  0x0040abb0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:16.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040abb0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall constructor (VA 0x0040ABB0, 132 bytes, 0 stack args, returns `this` in EAX) for a three-level derived runtime object (`RuntimeNodeBase -> RuntimeNodeMid -> sub_0040abb0`) with MSVC /EHsc exception unwinding (`fs:0`). First, the inlined base constructor runs its embedded subobject at +0x10 (`+0x10=-1`, `+0x14=0`, `+0x18=0`, `+0x1c=0`, byte `+0x20=0`), then initializes base scalar fields (`+0x00=0` type tag, `+0x04=-1`, `+0x08=-1`, `+0x0c=0`, `+0x60=-1`). Next, the intermediate base constructs a 12-byte managed container at +0x88 via `je_crt_00653480`, loads a global 32-bit default value into +0x94, updates the type tag at +0x00 to 3, and advances the EH unwind state to 0 so +0x88 is destroyed if subsequent construction throws. Finally, the derived constructor invokes `je_crt_00653480` on a second managed container at +0xa0, sets the final type tag at +0x00 to 6, restores the `fs:0` SEH chain, and returns `this`. Edge cases: if the second `je_crt_00653480` call throws, MSVC EH unwinds state 0 using the saved `this` slot at `[esp+0x8]` to destroy the +0x88 container cleanly.
 */

#include "je_common.h"

extern uint32_t g_nDefaultConfigValue;

struct ManagedContainer {
    uint32_t m_pElements;
    uint32_t m_nCount;
    uint32_t m_nCapacity;
    ManagedContainer();
    ~ManagedContainer();
};

struct EmbeddedHandleState {
    int32_t m_nHandleId;
    uint32_t m_nFlags;
    uint32_t m_nStateA;
    uint32_t m_nStateB;
    uint8_t m_bActive;
    EmbeddedHandleState() {
        m_nHandleId = -1;
        m_nFlags = 0;
        m_nStateA = 0;
        m_nStateB = 0;
        m_bActive = 0;
    }
};

struct RuntimeNodeBase {
    uint32_t m_nNodeType;
    int32_t m_nParentId;
    int32_t m_nOwnerId;
    uint32_t m_nRuntimeFlags;
    EmbeddedHandleState m_handleState;
    uint8_t m_pad24[0x3c];
    int32_t m_nAuxIndex;
    uint8_t m_pad64[0x24];
    RuntimeNodeBase() {
        m_nNodeType = 0;
        m_nParentId = -1;
        m_nOwnerId = -1;
        m_nRuntimeFlags = 0;
        m_nAuxIndex = -1;
    }
};

struct RuntimeNodeMid : public RuntimeNodeBase {
    ManagedContainer m_primaryContainer;
    uint32_t m_nConfigValue;
    uint32_t m_nReserved98;
    uint32_t m_nReserved9C;
    RuntimeNodeMid() {
        m_nConfigValue = g_nDefaultConfigValue;
        m_nNodeType = 3;
    }
};

struct sub_0040abb0 : public RuntimeNodeMid {
    ManagedContainer m_secondaryContainer;
    sub_0040abb0();
};

sub_0040abb0::sub_0040abb0() {
    m_nNodeType = 6;
}
