// Function: je_crt_0052b3b0
// Address:  0x0052b3b0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:58:56.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052b3b0
/*
 * Notes:
 * CScrollController::ResetState (VA 0x0052b3b0, 111 bytes, Engine_Runtime_CRT.cpp) clears internal state, offset vector, and counters on a GUI/camera scroll controller and records the current millisecond timestamp from the global world timer.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CScrollController` (`m_nState` at +0x50, `CZeroVec3 m_vOffset` at +0x54..+0x5C, five 32-bit state fields at +0xD4..+0xE4, `uint32_t m_nLastTimestampMs` at +0xE8).
 * - `g_pAppManager->m_pWorldTimer` (+0xD4): High-resolution timer providing `GetHighResTimeUs()` (`0x4a5750`, returning 64-bit microseconds in `EDX:EAX`).
 * 
 * Algorithm & Side Effects:
 * 1. Clears `m_nState`, assigns default-constructed zero `CZeroVec3()` to `m_vOffset`, and zeroes fields `+0xD4` through `+0xE4`.
 * 2. Queries `g_pAppManager->m_pWorldTimer->GetHighResTimeUs()` and divides the 64-bit unsigned microsecond count by `1000` (`0x3E8`) via CRT helper `_aulldiv` (0x6b28e0), storing the lower 32 bits into `m_nLastTimestampMs` (+0xE8).
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 keeps zero in EDI throughout the function and initializes the 12-byte stack temporary `CZeroVec3` right before the timer call.
 */

#include "je_common.h"

struct CZeroVec3 {
    float x, y, z;

    CZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CWorldTimer {
public:
    uint64_t GetHighResTimeUs();
};

class CAppManager {
public:
    unsigned char m_pad00[0xD4];
    CWorldTimer* m_pWorldTimer;
};

extern CAppManager* g_pAppManager;

class CScrollController {
public:
    unsigned char m_pad00[0x50];
    int m_nState;
    CZeroVec3 m_vOffset;
    unsigned char m_pad60[0x74];
    int m_nFieldD4;
    int m_nFieldD8;
    int m_nFieldDC;
    int m_nFieldE0;
    int m_nFieldE4;
    uint32_t m_nLastTimestampMs;

    void ResetState();
};

void CScrollController::ResetState() {
    m_nState = 0;
    m_vOffset = CZeroVec3();
    m_nFieldD4 = 0;
    m_nFieldD8 = 0;
    m_nFieldDC = 0;
    m_nFieldE0 = 0;
    m_nFieldE4 = 0;
    CZeroVec3 vUnused;
    (void)vUnused;
    m_nLastTimestampMs = (uint32_t)(g_pAppManager->m_pWorldTimer->GetHighResTimeUs() / 1000);
}
