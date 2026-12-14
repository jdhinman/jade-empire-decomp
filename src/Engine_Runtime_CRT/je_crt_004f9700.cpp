// Function: je_crt_004f9700
// Address:  0x004f9700 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:11:30.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9700
/*
 * Notes:
 * Role & Subsystem: State reset/reinitialization member function on a derived engine component in Engine_Runtime_CRT.cpp, delegating common cleanup to the base class before restoring four derived-class status and timing fields to their default values.
 * 
 * Parameters & Struct Layout: Standard __thiscall (object pointer in ECX, zero stack arguments, plain ret). Invokes base-class method ResetBase() (0x4d80d0) on this, then writes four 32-bit fields on the derived object: m_nActiveFlag (+0x1C8 = 1), m_fElapsedTime (+0x1CC = -1.0f, IEEE-754 0xbf800000), m_nStateFlags (+0x238 = 0), and m_nSecondaryCount (+0x23C = 0).
 * 
 * Algorithm & Side Effects: Calls ResetBase() first so any derived-class field overrides take precedence over base defaults, then sets m_nActiveFlag to 1, clears m_nSecondaryCount to 0, sets m_fElapsedTime to the sentinel -1.0f (inactive/unstarted timer), and clears m_nStateFlags to 0.
 * 
 * Edge Cases & Invariants: Assumes this is non-null. Because the derived fields are written strictly after ResetBase(), even if ResetBase() touches overlapping or adjacent state, these four fields are guaranteed to hold their post-reset defaults upon return.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) saves this in ESI across the base call, zeroes EAX once via xor eax, eax to share the zero constant across both +0x23C and +0x238 stores, emits immediate 32-bit stores for 1 (+0x1C8) and the bit-pattern 0xbf800000 for -1.0f (+0x1CC) without touching the x87 FPU, and finishes with pop esi, ret.
 */

#include "je_common.h"

class CBaseComponent {
public:
    void ResetBase();
};

class CDerivedComponent : public CBaseComponent {
public:
    unsigned char m_pad00[0x1C8];
    int m_nActiveFlag;         // +0x1C8
    float m_fElapsedTime;      // +0x1CC
    unsigned char m_pad1D0[0x68];
    int m_nStateFlags;         // +0x238
    int m_nSecondaryCount;     // +0x23C

    void ResetState();
};

void CDerivedComponent::ResetState() {
    ResetBase();
    m_nActiveFlag = 1;
    m_nSecondaryCount = 0;
    m_fElapsedTime = -1.0f;
    m_nStateFlags = 0;
}
