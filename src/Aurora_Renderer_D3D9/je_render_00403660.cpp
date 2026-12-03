// Function: je_render_00403660
// Address:  0x00403660 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:51:21.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403660
/*
 * Notes:
 * Bounds-checked float channel lookup for Aurora D3D9 material/controller objects: verifies 0 <= channelIndex < GetChannelCount() (vtable +0x1C) before reading float array m_pChannelValues at +0xB4, returning 0.0f when out of bounds. Modders adding custom animated shader parameters must ensure GetChannelCount() matches the allocated float buffer length at +0xB4.
 */

#include "je_common.h"

struct FloatHolder {
    float val;
};

struct AuroraChannelSet {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual int GetChannelCount();

    uint8_t pad04[0xB0];
    float* channelValues;

    float sub_00403660(int channelIndex);
};

float AuroraChannelSet::sub_00403660(int channelIndex) {
    FloatHolder zero;
    *(int*)&zero.val = 0;
    if (channelIndex >= 0 && channelIndex < GetChannelCount()) {
        return channelValues[channelIndex];
    }
    return zero.val;
}
