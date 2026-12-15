// Function: je_anim_0045f240
// Address:  0x0045f240 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:54:19.049Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045f240
/*
 * Notes:
 * CAnimChannelList::ResetAllChannels() is a __thiscall member function in Animation_Skeleton.cpp (VA 0x0045f240, 71 B) called from 0x004608c0 within the skeleton/animation subsystem. It iterates over all channels in the list and resets active ones while invalidating the track index of inactive ones.
 * 
 * Parameters & Key Offsets:
 * - this (ECX -> ESI): CAnimChannelList* container.
 * - this +0x00: CAnimChannel** m_pChannels (pointer array of animation channels).
 * - this +0x04: uint32_t m_nBaseCount.
 * - this +0x08: uint32_t m_nExtraCount (total channel count is m_nBaseCount + m_nExtraCount).
 * - CAnimChannel vtable +0x90 (slot 36): virtual int IsActive().
 * - CAnimChannel vtable +0xA0 (slot 40): virtual void ResetChannel().
 * - CAnimChannel +0x38: int m_nTrackIndex (set to -1 when inactive).
 * 
 * Algorithm & Edge Cases:
 * 1. Computes total = m_nBaseCount + m_nExtraCount; if 0, returns immediately.
 * 2. Loops unsigned uint32_t i from 0 while i < m_nBaseCount + m_nExtraCount, reloading m_pChannels and the counts on every iteration so virtual calls can safely mutate the list.
 * 3. Calls m_pChannels[i]->IsActive(); if non-zero calls m_pChannels[i]->ResetChannel(), otherwise sets m_pChannels[i]->m_nTrackIndex = -1.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy /G7) keeps i in EDI and this in ESI, hoists the post-call m_pChannels[i] reload above the branch (`je`), aligns the loop head with `mov edi, edi`, and uses `add edi, 1; cmp edi, edx; jb` (/G7).
 */

#include "je_common.h"

class CAnimChannel {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc31() = 0;
    virtual void VFunc32() = 0;
    virtual void VFunc33() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual int IsActive() = 0;      // vtable + 0x90 (slot 36)
    virtual void VFunc37() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc39() = 0;
    virtual void ResetChannel() = 0; // vtable + 0xA0 (slot 40)

    uint8_t m_pad04[0x34];
    int m_nTrackIndex;               // +0x38
};

class CAnimChannelList {
public:
    CAnimChannel** m_pChannels; // +0x00
    uint32_t m_nBaseCount;      // +0x04
    uint32_t m_nExtraCount;     // +0x08

    void ResetAllChannels();
};

void CAnimChannelList::ResetAllChannels() {
    for (uint32_t i = 0; i < m_nBaseCount + m_nExtraCount; ++i) {
        if (m_pChannels[i]->IsActive()) {
            m_pChannels[i]->ResetChannel();
        } else {
            m_pChannels[i]->m_nTrackIndex = -1;
        }
    }
}
