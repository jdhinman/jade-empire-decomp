// Function: je_game_0068e4f0
// Address:  0x0068e4f0 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:57:18.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e4f0
/*
 * Notes:
 * CEmitterPoolManager::GetNextEmitter advances an internal stateful iterator across six embedded heterogeneous emitter pools (`m_poolA` at `+0x0000`, `m_poolB` at `+0xb984`, `m_poolC` at `+0xf274`, `m_poolD` at `+0xe598`, `m_poolE` at `+0xe9d4`, and `m_poolF` at `+0xeb7c`), maintaining iterator state at `+0x20984` (`m_pIterPool`), `+0x20988` (`m_nIterIndex`), `+0x2098c` (`m_pIterCurrent`), and `+0x20990` (`m_nIterCount`).
 * 
 * On each call, it increments `m_nIterIndex`. If `m_nIterIndex < m_nIterCount`, it steps within the current pool via virtual `m_pIterCurrent->GetNextElement()` (vtable `+0x18`), stores the resulting pointer into `m_pIterCurrent`, and returns it.
 * 
 * When the current pool is exhausted, it resets `m_nIterIndex = 0` and transitions to the next pool in fixed sequence (`&m_poolA -> &m_poolB [30] -> &m_poolC [30] -> &m_poolD [3] -> &m_poolE [1] -> &m_poolF [5]`), updating `m_pIterPool`, `m_nIterCount`, and `m_pIterCurrent` and returning the new pool's base element. Once past `&m_poolE`'s successor (`&m_poolF`), it clears `m_pIterPool`, `m_pIterCurrent`, and `m_nIterCount` to 0 and returns null.
 * 
 * Under MSVC 7.1 `/O2`, reusing `edx = 1` for both `++m_nIterIndex` and `m_nIterCount = 1`, and shrink-wrapping `push edi` after the `&m_poolA` check, reproduces all 72 instructions identically.
 */

#include "je_common.h"

class CEmitterBase {
public:
    virtual void V00() {}
    virtual void V04() {}
    virtual void V08() {}
    virtual void V0C() {}
    virtual void V10() {}
    virtual void V14() {}
    virtual CEmitterBase* GetNextElement() { return 0; }
};

class CEmitterPoolManager {
public:
    CEmitterBase m_poolA;
    uint8_t m_pad0004[0xB980];
    CEmitterBase m_poolB;
    uint8_t m_padB988[0x2C10];
    CEmitterBase m_poolD;
    uint8_t m_padE59C[0x438];
    CEmitterBase m_poolE;
    uint8_t m_padE9D8[0x1A4];
    CEmitterBase m_poolF;
    uint8_t m_padEB80[0x6F4];
    CEmitterBase m_poolC;
    uint8_t m_padF278[0x1170C];
    CEmitterBase* m_pIterPool;
    int32_t m_nIterIndex;
    CEmitterBase* m_pIterCurrent;
    int32_t m_nIterCount;

    CEmitterBase* GetNextEmitter();
};

CEmitterBase* CEmitterPoolManager::GetNextEmitter() {
    ++m_nIterIndex;
    if (m_nIterIndex < m_nIterCount) {
        m_pIterCurrent = m_pIterCurrent->GetNextElement();
        return m_pIterCurrent;
    }

    m_nIterIndex = 0;
    if (m_pIterPool == &m_poolA) {
        m_pIterPool = &m_poolB;
        m_nIterCount = 30;
        m_pIterCurrent = &m_poolB;
        return &m_poolB;
    }
    if (m_pIterPool == &m_poolB) {
        m_pIterPool = &m_poolC;
        m_nIterCount = 30;
        m_pIterCurrent = &m_poolC;
        return &m_poolC;
    }
    if (m_pIterPool == &m_poolC) {
        m_pIterPool = &m_poolD;
        m_nIterCount = 3;
        m_pIterCurrent = &m_poolD;
        return &m_poolD;
    }
    if (m_pIterPool == &m_poolD) {
        m_pIterPool = &m_poolE;
        m_nIterCount = 1;
        m_pIterCurrent = &m_poolE;
        return &m_poolE;
    }
    if (m_pIterPool == &m_poolE) {
        m_pIterPool = &m_poolF;
        m_nIterCount = 5;
        m_pIterCurrent = &m_poolF;
        return &m_poolF;
    }

    m_pIterPool = 0;
    m_pIterCurrent = 0;
    m_nIterCount = 0;
    return 0;
}
