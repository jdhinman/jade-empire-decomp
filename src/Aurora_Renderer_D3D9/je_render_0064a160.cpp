// Function: je_render_0064a160
// Address:  0x0064a160 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:13:43.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a160
/*
 * Notes:
 * CAuroraTimelineBase::SeekToCentiseconds (0x0064a160, Aurora_Renderer_D3D9.cpp) seeks a multi-segment animation/media timeline to a requested position in hundredths of a second (centiseconds), selecting the owning segment and computing the intra-segment offset.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CAuroraTimelineBase* (ECX, secondary polymorphic base at +0x29c inside CAuroraTrackPlayer); takes one int parameter nCentiseconds (ret 0x4) and returns -1.
 * 
 * Struct Offsets and Algorithm:
 * 1. Sets m_bPlaying (+0x64) = 1 and converts nCentiseconds to seconds via (float)nCentiseconds * 0.01f (0x006e2d84).
 * 2. If fTargetTime >= m_fTotalDuration (+0x58), zeroes m_fSegmentOffset (+0x60), calls virtual SetActiveSegment(m_nSegmentCount - 1) (vtable +0x44, m_nSegmentCount at +0x28), and returns -1.
 * 3. Otherwise zeroes fAccum and m_fSegmentOffset and iterates i = 0 .. m_nSegmentCount - 1 over m_ppSegments (+0x24), summing each segment's m_fDuration (+0x18).
 * 4. At the first segment where fAccum + duration > fTargetTime, sets m_fSegmentOffset = fTargetTime - fAccum, downcasts this by -0x29c to CAuroraTrackPlayer to call SyncPlaybackState (0x00649c30), and breaks out of the loop.
 * 5. Calls virtual SetActiveSegment(i) (vtable +0x44) and returns -1.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) reuses the dead nCentiseconds stack slot for fTargetTime, uses a 4-byte stack slot (push ecx) for fAccum, emits lea ecx, [esi-0x29c] for the polymorphic secondary-base static_cast, and duplicates the SetActiveSegment(i); return -1 epilogue for loop fallthrough vs early break.
 */

#include "je_common.h"

struct CAuroraTimelineSegment {
    unsigned char m_pad000[0x18];
    float m_fDuration;
};

class CAuroraBasePrimary {
public:
    virtual void PrimarySlot0();
    unsigned char m_pad004[0x298];
};

class CAuroraTimelineBase {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void SetActiveSegment(int nSegmentIndex);

    unsigned char m_pad004[0x20];
    CAuroraTimelineSegment** m_ppSegments;
    int32_t m_nSegmentCount;
    unsigned char m_pad02c[0x2c];
    float m_fTotalDuration;
    uint32_t m_nPad05c;
    float m_fSegmentOffset;
    uint8_t m_bPlaying;

    int SeekToCentiseconds(int nCentiseconds);
};

class CAuroraTrackPlayer : public CAuroraBasePrimary, public CAuroraTimelineBase {
public:
    void SyncPlaybackState();
};

int CAuroraTimelineBase::SeekToCentiseconds(int nCentiseconds) {
    m_bPlaying = 1;
    float fTargetTime = (float)nCentiseconds * 0.01f;
    if (fTargetTime >= m_fTotalDuration) {
        m_fSegmentOffset = 0.0f;
        SetActiveSegment(m_nSegmentCount - 1);
        return -1;
    }

    float fAccum = 0.0f;
    m_fSegmentOffset = 0.0f;
    int i;
    for (i = 0; i < m_nSegmentCount; ++i) {
        float fNext = fAccum + m_ppSegments[i]->m_fDuration;
        if (fNext > fTargetTime) {
            m_fSegmentOffset = fTargetTime - fAccum;
            static_cast<CAuroraTrackPlayer*>(this)->SyncPlaybackState();
            break;
        }
        fAccum = fNext;
    }
    SetActiveSegment(i);
    return -1;
}
