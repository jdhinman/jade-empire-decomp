// Function: je_crt_004f6680
// Address:  0x004f6680 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:03:24.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6680
/*
 * Notes:
 * CWanderBehavior::CWanderBehavior (0x004f6680, 178 B) is the __thiscall constructor of a 3-level polymorphic steering-behavior class (CSteeringBase -> CSteeringMid -> CWanderBehavior, called from factory 0x004f7300) that initializes base vectors, object IDs, wander parameters, and a randomized initial heading offset in [-pi/4, +pi/4].
 * 
 * Parameters and layout:
 * - this (ecx): 0x68-byte CWanderBehavior* (returns this in eax).
 * - CSteeringBase (+0x00..+0x27): vtable1 (0x006f3398), CVec3 m_vPosition (+0x08..+0x10), CObjectID m_oidOwner (+0x24, initialized from g_nInvalidObjectId at 0x006e832c).
 * - CSteeringMid (+0x28..+0x33): vtable2 (0x006f33c4), zeroes base fields +0x04/+0x14/+0x18/+0x20, sets m_oidTarget (+0x28) to g_nInvalidObjectId and m_fWeight (+0x30) to 0.5f.
 * - CWanderBehavior (+0x34..+0x67): vtable3 (0x006f3484), CVec3 m_vAnchorPos (+0x34), m_fHeading (+0x40), m_fAngleOffset (+0x44), m_fElapsed (+0x48), m_fTurnRate (+0x4C), m_fSpeed (+0x50), m_bActive (+0x54 = 1), CVec3 m_vDirection (+0x58), m_fRadius (+0x64 = 0.75f).
 * 
 * Algorithm and edge cases:
 * - Computes m_fAngleOffset = ((float)rand() / 32768.0f) * g_fQuarterPi (0.7853982f, pi/4) and negates it (*= -1.0f) when rand() % 2 != 0.
 * 
 * Compiler codegen:
 * - Default-constructing CVec3 and CObjectID members in CSteeringBase while assigning m_oidTarget in CSteeringMid's body and using extern g_fQuarterPi prevents both the vtable2 schedule swap at L9/L10 and constant folding of the two fmul instructions across all 51 instructions.
 */

#include "je_common.h"
#include <stdlib.h>

extern uint32_t g_nInvalidObjectId;
extern float g_fQuarterPi;

struct CObjectID {
    uint32_t m_id;
    CObjectID() : m_id(g_nInvalidObjectId) {}
};

struct CVec3 {
    float x;
    float y;
    float z;
    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CSteeringBase {
    uint32_t m_nField04;    // +0x04
    CVec3 m_vPosition;      // +0x08
    uint32_t m_nField14;    // +0x14
    uint32_t m_nField18;    // +0x18
    uint32_t m_nField1C;    // +0x1C
    uint32_t m_nField20;    // +0x20
    CObjectID m_oidOwner;   // +0x24

    virtual ~CSteeringBase();

    CSteeringBase() {}
};

struct CSteeringMid : public CSteeringBase {
    uint32_t m_oidTarget;   // +0x28
    uint32_t m_nField2C;    // +0x2C
    float m_fWeight;        // +0x30

    CSteeringMid() {
        m_nField04 = 0;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField20 = 0;
        m_oidTarget = g_nInvalidObjectId;
        m_fWeight = 0.5f;
    }
};

struct CWanderBehavior : public CSteeringMid {
    CVec3 m_vAnchorPos;     // +0x34
    float m_fHeading;       // +0x40
    float m_fAngleOffset;   // +0x44
    float m_fElapsed;       // +0x48
    float m_fTurnRate;      // +0x4C
    float m_fSpeed;         // +0x50
    int m_bActive;          // +0x54
    CVec3 m_vDirection;     // +0x58
    float m_fRadius;        // +0x64

    CWanderBehavior();
};

CWanderBehavior::CWanderBehavior() {
    m_fElapsed = 0.0f;
    m_fRadius = 0.75f;
    m_fTurnRate = 0.0f;
    m_fSpeed = 0.0f;
    m_bActive = 1;
    m_fHeading = 0.0f;
    m_fAngleOffset = ((float)rand() / 32768.0f) * g_fQuarterPi;
    if (rand() % 2 != 0) {
        m_fAngleOffset *= -1.0f;
    }
}
