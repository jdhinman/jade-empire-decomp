// Function: je_render_0059dfa0
// Address:  0x0059dfa0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:32:15.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059dfa0
/*
 * Notes:
 * CAurEmitterInstance::ResetFromTemplate (Aurora renderer / particle emitter initialization subsystem) copies all default emission, color-ramp, physics, animation-frame, and transform parameters from the shared SEmitterTemplate into the runtime emitter instance.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAurEmitterInstance containing SEmitterTemplate* m_pTemplate at +0x04.
 *   - Transform & alpha: +0x08 Vector m_vPosition (from +0x10), +0x14 Quaternion m_qOrientation (from +0x1C), +0x24 m_nAlpha (from +0x34).
 *   - Color ramp: +0x44 Vector m_vColorStart (from +0x98), +0x5C Vector m_vColorMid (from +0xA4), +0xA4 Vector m_vColorEnd (from +0xB0).
 *   - Scalar dynamics & frame controls: +0x54 m_nBirthRate (from +0x88), +0x74 m_nSpread (from +0x84), +0x70 m_nVelocity (from +0x80), +0x94 m_nLifeExp (from +0x94), +0x50 m_nMass (from +0xBC), +0x58 m_nDrag (from +0xC0), +0x6C m_nBounceCo (from +0xC4), +0x90 m_nFrameStart (from +0xC8), +0xB0 m_nFrameEnd (from +0xCC), +0xB4 m_nFps (from +0xD0), +0x68 m_nRandomVel (from +0xD4).
 * 
 * Algorithm & Side Effects:
 * Pure straight-line field copy with no branches or calls. Assumes m_pTemplate is non-null and overwrites every runtime parameter in place.
 * 
 * Compiler Codegen Notes:
 * Using 12-byte Vector and 16-byte Quaternion structs reproduces the exact inline 3-dword and 4-dword lea/mov block copies using esi/edi while keeping scalar copies on edx/eax.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

struct SEmitterTemplate {
    uint8_t m_pad00[0x10];
    Vector m_vPosition;
    Quaternion m_qOrientation;
    uint8_t m_pad2C[0x08];
    uint32_t m_nAlpha;
    uint8_t m_pad38[0x48];
    uint32_t m_nVelocity;
    uint32_t m_nSpread;
    uint32_t m_nBirthRate;
    uint8_t m_pad8C[0x08];
    uint32_t m_nLifeExp;
    Vector m_vColorStart;
    Vector m_vColorMid;
    Vector m_vColorEnd;
    uint32_t m_nMass;
    uint32_t m_nDrag;
    uint32_t m_nBounceCo;
    uint32_t m_nFrameStart;
    uint32_t m_nFrameEnd;
    uint32_t m_nFps;
    uint32_t m_nRandomVel;
};

class CAurEmitterInstance {
public:
    uint32_t m_pad00;
    SEmitterTemplate* m_pTemplate;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    uint32_t m_nAlpha;
    uint8_t m_pad28[0x1C];
    Vector m_vColorStart;
    uint32_t m_nMass;
    uint32_t m_nBirthRate;
    uint32_t m_nDrag;
    Vector m_vColorMid;
    uint32_t m_nRandomVel;
    uint32_t m_nBounceCo;
    uint32_t m_nVelocity;
    uint32_t m_nSpread;
    uint8_t m_pad78[0x18];
    uint32_t m_nFrameStart;
    uint32_t m_nLifeExp;
    uint8_t m_pad98[0x0C];
    Vector m_vColorEnd;
    uint32_t m_nFrameEnd;
    uint32_t m_nFps;

    void ResetFromTemplate();
};

void CAurEmitterInstance::ResetFromTemplate() {
    SEmitterTemplate* pTmpl = m_pTemplate;
    m_nBirthRate = pTmpl->m_nBirthRate;
    m_nSpread = pTmpl->m_nSpread;
    m_nVelocity = pTmpl->m_nVelocity;
    m_nLifeExp = pTmpl->m_nLifeExp;
    m_vColorStart = pTmpl->m_vColorStart;
    m_vColorMid = pTmpl->m_vColorMid;
    m_vColorEnd = pTmpl->m_vColorEnd;
    m_nMass = pTmpl->m_nMass;
    m_nDrag = pTmpl->m_nDrag;
    m_nBounceCo = pTmpl->m_nBounceCo;
    m_nFrameStart = pTmpl->m_nFrameStart;
    m_nFrameEnd = pTmpl->m_nFrameEnd;
    m_nFps = pTmpl->m_nFps;
    m_nRandomVel = pTmpl->m_nRandomVel;
    m_vPosition = pTmpl->m_vPosition;
    m_qOrientation = pTmpl->m_qOrientation;
    m_nAlpha = pTmpl->m_nAlpha;
}
