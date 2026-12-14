// Function: je_audio_00676830
// Address:  0x00676830 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:31:52.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676830
/*
 * Notes:
 * Tests whether a 3D sound emitter in the Aurora audio subsystem lies within its maximum audible distance from the active audio listener.
 * 
 * Parameters & Struct Layout:
 * - this (CSoundEmitter* in ECX): float m_fMaxDistance at +0x0c, Vector3 m_vPosition at +0x14.
 * - g_pAudioSystem (global CAudioSystem*): int m_bListenerValid at +0x260, Vector3 m_vListenerPos at +0x268.
 * - Return value (int): 1 if the listener is valid and the Euclidean distance from listener to emitter is strictly less than m_fMaxDistance; 0 otherwise.
 * 
 * Algorithm & Side Effects:
 * - Checks g_pAudioSystem->m_bListenerValid; returns 0 immediately if no active listener is configured.
 * - Copies g_pAudioSystem->m_vListenerPos into a local Vector3 and computes vDiff = vListener - m_vPosition.
 * - Calls VectorLength(vDiff) and tests whether the distance is >= m_fMaxDistance, returning 0 when out of range and 1 when in range.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 reserves 0x18 bytes for vListener and vDiff, copies vListener via integer moves, computes each difference on the x87 stack while pushing &vDiff, and emits fcomp + fnstsw ax + test ah, 0x1 + jne for the >= comparison.
 */

#include "je_common.h"

extern float VectorLength(const Vector3& rVec);

struct CAudioSystem {
    unsigned char m_pad00[0x260];
    int m_bListenerValid;
    unsigned char m_pad264[0x4];
    Vector3 m_vListenerPos;
};

extern CAudioSystem* g_pAudioSystem;

class CSoundEmitter {
public:
    unsigned char m_pad00[0xc];
    float m_fMaxDistance;
    unsigned char m_pad10[0x4];
    Vector3 m_vPosition;

    int IsWithinAudibleRange();
};

int CSoundEmitter::IsWithinAudibleRange() {
    if (g_pAudioSystem->m_bListenerValid == 0) {
        return 0;
    }
    Vector3 vListener = g_pAudioSystem->m_vListenerPos;
    Vector3 vDiff;
    vDiff.x = vListener.x - m_vPosition.x;
    vDiff.y = vListener.y - m_vPosition.y;
    vDiff.z = vListener.z - m_vPosition.z;
    if (VectorLength(vDiff) >= m_fMaxDistance) {
        return 0;
    }
    return 1;
}
