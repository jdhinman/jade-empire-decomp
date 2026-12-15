// Function: je_render_00402ff0
// Address:  0x00402ff0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:26:56.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402ff0
/*
 * Notes:
 * Function Role & Subsystem:
 * Bounds-checked virtual dispatcher on a contiguous array of 0xC4-byte polymorphic track/element objects (CAuroraCameraTrackList::GetCurrentPositionAndTarget) in Aurora_Renderer_D3D9.cpp. Queries two 3D vectors from the currently selected entry or zeroes both output vectors when the selection index is out of range.
 * 
 * Parameters & Data Structures:
 * - this (CAuroraCameraTrackList*, ecx):
 *   - +0x00: CAuroraCameraTrack* m_pTracks (array of elements of size 0xC4 / 196 bytes, each with vtable at +0x00).
 *   - +0x04: int m_nCount (number of valid elements in m_pTracks).
 *   - +0x08: int m_nCurrentIndex (active element index).
 * - vPos (Vector3&, [esp+0x04]): First output 3D vector.
 * - vTarget (Vector3&, [esp+0x08]): Second output 3D vector.
 * 
 * Algorithm & Side Effects:
 * Checks whether m_nCurrentIndex >= 0 and m_nCurrentIndex < m_nCount. When in bounds, computes &m_pTracks[m_nCurrentIndex] (index * 196 via 49*4 strength reduction) and tail-calls virtual method index 5 (vtable+0x14) forwarding vPos and vTarget. Otherwise zeroes all three components of vPos and vTarget and returns 0.
 * 
 * Edge Cases & Codegen Notes:
 * Safely handles negative or out-of-range m_nCurrentIndex without dereferencing m_pTracks. Compiled as __thiscall (ret 0x8) with /Oy; MSVC 7.1 CSE-hoists 0 into edx for both the lower-bound compare and the six float 0.0f stores, and chained right-to-left assignment (x = y = z = 0.0f) reproduces the exact +0x8, +0x4, +0x0 store order.
 */

#include "je_common.h"

class CAuroraCameraTrack {
public:
    virtual ~CAuroraCameraTrack();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual int GetPositionAndTarget(Vector3& vPos, Vector3& vTarget);

    unsigned char m_pad004[0xC0];
};

class CAuroraCameraTrackList {
public:
    CAuroraCameraTrack* m_pTracks;
    int m_nCount;
    int m_nCurrentIndex;

    int GetCurrentPositionAndTarget(Vector3& vPos, Vector3& vTarget);
};

int CAuroraCameraTrackList::GetCurrentPositionAndTarget(Vector3& vPos, Vector3& vTarget) {
    if (m_nCurrentIndex >= 0 && m_nCurrentIndex < m_nCount) {
        return m_pTracks[m_nCurrentIndex].GetPositionAndTarget(vPos, vTarget);
    }
    vPos.x = vPos.y = vPos.z = 0.0f;
    vTarget.x = vTarget.y = vTarget.z = 0.0f;
    return 0;
}
