// Function: je_crt_00430ba0
// Address:  0x00430ba0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:06:50.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430ba0
/*
 * Notes:
 * CAurAnimTrack::ComputeLocalTime (Engine_Runtime_CRT.cpp) is a __thiscall floating-point helper that converts an input timestamp into a track-local time using either absolute pass-through, a linked parent time source offset, or the track's own start-time and base-offset fields.
 * 
 * Struct layout (this in ECX):
 * - +0x04: int m_bUseAbsoluteTime — non-zero flag bypassing all offset subtraction.
 * - +0x28: float m_fStartTime — fallback track start timestamp.
 * - +0x34: float m_fBaseOffset — fallback secondary offset subtracted after m_fStartTime.
 * - +0x4C: CAurTimeOwner* m_pParentState — optional parent state pointer.
 * - CAurTimeOwner +0x48: CAurTimeSource* m_pTimeSource — optional nested time source pointer.
 * - CAurTimeSource +0x10: float m_fTimeOffset — external time offset used when both pointers are non-null.
 * 
 * Parameters and behavior:
 * - Takes a single 32-bit float argument fTime on the stack ([esp+0x4], callee-cleaned via ret 0x4) and returns float on x87 ST(0).
 * - If m_bUseAbsoluteTime != 0, returns fTime unchanged.
 * - Else if m_pParentState != NULL and m_pParentState->m_pTimeSource != NULL, returns fTime - m_pParentState->m_pTimeSource->m_fTimeOffset.
 * - Otherwise returns (fTime - m_fStartTime) - m_fBaseOffset.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Uses zero callee-saved registers, keeps all arithmetic directly on x87 ST(0) via fld/fsub, and emits three independent ret 0x4 exits.
 */

#include "je_common.h"

struct CAurTimeSource {
    unsigned char m_pad00[0x10];
    float m_fTimeOffset;
};

struct CAurTimeOwner {
    unsigned char m_pad00[0x48];
    CAurTimeSource* m_pTimeSource;
};

class CAurAnimTrack {
public:
    unsigned char m_pad00[0x4];
    int m_bUseAbsoluteTime;
    unsigned char m_pad08[0x20];
    float m_fStartTime;
    unsigned char m_pad2C[0x8];
    float m_fBaseOffset;
    unsigned char m_pad38[0x14];
    CAurTimeOwner* m_pParentState;

    float ComputeLocalTime(float fTime);
};

float CAurAnimTrack::ComputeLocalTime(float fTime)
{
    if (m_bUseAbsoluteTime) {
        return fTime;
    }
    if (m_pParentState && m_pParentState->m_pTimeSource) {
        return fTime - m_pParentState->m_pTimeSource->m_fTimeOffset;
    }
    return fTime - m_fStartTime - m_fBaseOffset;
}
