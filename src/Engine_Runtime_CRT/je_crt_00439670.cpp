// Function: je_crt_00439670
// Address:  0x00439670 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:58:22.238Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439670
/*
 * Notes:
 * CCombatBehaviorState::ResetState resets all runtime combat-behavior timers, flags, and counters to their default idle state and seeds a randomized cooldown timer between 0.60 and 1.19 seconds.
 * 
 * The method zeros 24 32-bit state fields across the object (+0x0c, +0x10, +0x14, +0x78, +0x90..+0xa4, +0xd8, +0xe0, +0xe8..+0xf0, +0xf8..+0x104, +0x118..+0x11c, +0x148..+0x150) using a cached zero register (edi) and sets m_nField7C (+0x7c) to 5. It then calls CRT rand(), takes the remainder modulo 60 (0x3c), sets m_nFieldF4 (+0xf4) to -1, and computes m_fActionTimer (+0xe4) = ((float)(rand() % 60) + 60.0f) * 0.01f. Finally, if the optional pointer m_pField80 (+0x80) is non-null, it writes 0 to *m_pField80. Assigning m_nFieldF4 = -1 between computing nRand and evaluating the float expression matches MSVC 7.1's exact instruction schedule around idiv and fild/fadd/fmul.
 */

#include <stdlib.h>

class CCombatBehaviorState {
public:
    unsigned char m_pad00[0xc];
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    unsigned char m_pad18[0x60];
    int m_nField78;
    int m_nField7C;
    int* m_pField80;
    unsigned char m_pad84[0xc];
    int m_nField90;
    int m_nField94;
    int m_nField98;
    int m_nField9C;
    int m_nFieldA0;
    int m_nFieldA4;
    unsigned char m_padA8[0x30];
    int m_nFieldD8;
    unsigned char m_padDC[0x4];
    int m_nFieldE0;
    float m_fActionTimer;
    int m_nFieldE8;
    int m_nFieldEC;
    int m_nFieldF0;
    int m_nFieldF4;
    int m_nFieldF8;
    int m_nFieldFC;
    int m_nField100;
    int m_nField104;
    unsigned char m_pad108[0x10];
    int m_nField118;
    int m_nField11C;
    unsigned char m_pad120[0x28];
    int m_nField148;
    int m_nField14C;
    int m_nField150;

    void ResetState();
};

void CCombatBehaviorState::ResetState() {
    m_nField0C = 0;
    m_nField10 = 0;
    m_nField90 = 0;
    m_nField94 = 0;
    m_nFieldE8 = 0;
    m_nFieldEC = 0;
    m_nFieldD8 = 0;
    m_nFieldF0 = 0;
    m_nFieldF8 = 0;
    m_nFieldFC = 0;
    m_nField100 = 0;
    m_nField78 = 0;
    m_nField7C = 5;
    m_nField98 = 0;
    m_nField9C = 0;
    m_nFieldE0 = 0;
    m_nField14 = 0;
    m_nField104 = 0;
    m_nField118 = 0;
    m_nField11C = 0;
    m_nFieldA0 = 0;
    m_nFieldA4 = 0;
    m_nField14C = 0;
    m_nField148 = 0;
    m_nField150 = 0;

    int nRand = rand() % 60;
    m_nFieldF4 = -1;
    m_fActionTimer = ((float)nRand + 60.0f) * 0.01f;

    if (m_pField80) {
        *m_pField80 = 0;
    }
}
