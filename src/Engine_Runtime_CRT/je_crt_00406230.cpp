// Function: je_crt_00406230
// Address:  0x00406230 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:06:35.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406230
/*
 * Notes:
 * CEffectInstance::CEffectInstance (VA 0x00406230, 78 bytes, Engine_Runtime_CRT.cpp) is the default constructor for a 48-byte (0x30-byte) engine effect/playback instance descriptor, called when allocating or constructing entries managed by the effect/animation handle table.
 * 
 * Object layout (0x30 bytes):
 * - +0x00: CEffectHandle m_hEffect (4-byte handle wrapper initialized first from g_nInvalidEffectHandle at 0x006e832c, then reassigned from g_nDefaultEffectHandle at 0x0075b394).
 * - +0x04: float m_fElapsedTime (0.0f)
 * - +0x08: float m_fTimeScale (1.0f / 0x3f800000)
 * - +0x0C: int m_nState (0)
 * - +0x10: int m_nFlags (0)
 * - +0x14: float m_fDuration (-1.0f / 0xbf800000)
 * - +0x18: int m_nBlendMode (3)
 * - +0x1C: int m_nPriority (0)
 * - +0x20: float m_fFadeDuration (-1.0f / 0xbf800000)
 * - +0x24: void* m_pOwner (NULL)
 * - +0x28: void* m_pUserData (NULL)
 * - +0x2C: int m_nChannelMask (8)
 * 
 * Algorithm and side effects:
 * 1. Default-constructs embedded member m_hEffect at offset +0x00 by loading the invalid handle sentinel (0xFFFFFFFF from .rdata 0x006e832c).
 * 2. Increments the global live-instance counter g_nEffectInstanceCount (at 0x0076ac5c) by 1.
 * 3. Reassigns m_hEffect from g_nDefaultEffectHandle (0x0075b394) and initializes all remaining scalar and pointer members to their default values.
 * 4. Returns this in EAX per MSVC __thiscall constructor ABI.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Because the embedded CEffectHandle constructor writes to [eax] before the global increment on g_nEffectInstanceCount, MSVC preserves the initial store to [eax] rather than dead-store-eliminating it across the global memory access, and schedules the load of g_nDefaultEffectHandle into edx ahead of the add [g_nEffectInstanceCount], 1.
 * - Zero (xor ecx, ecx) and -1.0f (mov edx, 0xbf800000) are materialized once in registers and reused across all zero-initialized and -1.0f-initialized fields, while unique constants (1.0f, 3, 8) are emitted as immediate stores.
 */

#include "je_common.h"

extern const uint32_t g_nInvalidEffectHandle;
extern uint32_t g_nDefaultEffectHandle;
extern int g_nEffectInstanceCount;

struct CEffectHandle {
    uint32_t m_nId;
    CEffectHandle() : m_nId(g_nInvalidEffectHandle) {}
};

class CEffectInstance {
public:
    CEffectHandle m_hEffect;
    float m_fElapsedTime;
    float m_fTimeScale;
    int m_nState;
    int m_nFlags;
    float m_fDuration;
    int m_nBlendMode;
    int m_nPriority;
    float m_fFadeDuration;
    void* m_pOwner;
    void* m_pUserData;
    int m_nChannelMask;

    CEffectInstance();
};

CEffectInstance::CEffectInstance()
{
    g_nEffectInstanceCount++;
    m_hEffect.m_nId = g_nDefaultEffectHandle;
    m_fElapsedTime = 0.0f;
    m_fTimeScale = 1.0f;
    m_nState = 0;
    m_nFlags = 0;
    m_fDuration = -1.0f;
    m_nBlendMode = 3;
    m_nPriority = 0;
    m_pOwner = 0;
    m_pUserData = 0;
    m_fFadeDuration = -1.0f;
    m_nChannelMask = 8;
}
