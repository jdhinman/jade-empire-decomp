// Function: je_crt_004fc9c0
// Address:  0x004fc9c0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:15:47.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc9c0
/*
 * Notes:
 * Subsystem: Animation / Engine Runtime (Engine_Runtime_CRT.cpp, interacting with animation subsystem helpers at 0x004fe880 and 0x004fb530).
 * 
 * Role: CAnimController::Reset tears down and resets a controller instance by running base-class reset logic, clearing its embedded animation track set, and destroying/nulling its heap-allocated animation blend data object.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAnimController* instance (0 stack arguments, plain ret).
 * - this+0x198: Embedded CAnimTrackSet member (m_trackSet), cleared via a __thiscall method (0x004fe880).
 * - this+0x1b8: CAnimBlendData* m_pBlendData, a heap-allocated animation helper with a non-trivial non-virtual destructor (0x004fb530).
 * 
 * Algorithm & Side Effects:
 * 1. Calls ResetBase() on this (0x004d8d00) to reset inherited state.
 * 2. Calls m_trackSet.Clear() on the embedded member at this+0x198 (0x004fe880).
 * 3. Loads m_pBlendData (+0x1b8); if non-null, invokes its destructor ~CAnimBlendData() (0x004fb530) and frees its memory via CRT operator delete (0x006b2306).
 * 4. Sets m_pBlendData (+0x1b8) to NULL unconditionally.
 * 
 * Edge Cases & Codegen:
 * Safely handles a NULL m_pBlendData pointer by skipping destruction and deallocation while still writing 0 to [esi+0x1b8]. MSVC 7.1 (/O2 /Oy) saves this in esi and m_pBlendData in edi, scheduling pop edi immediately before the final null store and pop esi; ret epilogue.
 */

#include "je_common.h"

struct CAnimTrackSet {
    unsigned char m_pad0[0x20];
    void Clear();
};

struct CAnimBlendData {
    int m_nDummy;
    ~CAnimBlendData();
};

struct CAnimController {
    unsigned char m_pad0[0x198];
    CAnimTrackSet m_trackSet;
    CAnimBlendData* m_pBlendData;

    void ResetBase();
    void Reset();
};

void CAnimController::Reset() {
    ResetBase();
    m_trackSet.Clear();
    if (m_pBlendData != 0) {
        delete m_pBlendData;
    }
    m_pBlendData = 0;
}
