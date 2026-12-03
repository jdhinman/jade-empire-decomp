// Function: je_crt_004fa500
// Address:  0x004fa500 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:23:56.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa500
/*
 * Notes:
 * Purpose: constructor for an animation track container (its only caller is je_anim_0045ec30 in the animation/skeleton code). It builds the base object, installs its own vtable, starts with two empty pointer arrays (tracks at +0x40, events at +0x4c, each {data,count,capacity}), constructs a 40-byte channel block at +0x60 and a 16-byte queue at +0x88, calls Init(), and finally sets two floats at +0x58 and +0x5c to 1.0 (time scale and weight are my best guess from the default value; the names are inference). Layout: total size at least 0x98. Exception safety: the EH state counter is 0 after the base, 2 after both arrays, 3 after the queue, so a throw in any later constructor or in Init() unwinds exactly the members that exist. Note that Init() runs before the two floats are set, so anything Init() does with +0x58/+0x5c is overwritten. Compiler note: MSVC .NET 2003 interleaves the vptr store with the zeroing of the inline array members, and materialises 1.0f (0x3f800000) once in EAX for both stores.
 */

#include "je_common.h"

struct AnimObjectBase {
    uint32_t m_base04[0xf];
    AnimObjectBase();
    ~AnimObjectBase();
    virtual void Reset();
};

struct AnimPtrArray {
    void** m_data;
    uint32_t m_count;
    uint32_t m_capacity;

    AnimPtrArray() : m_data(0), m_count(0), m_capacity(0) {}
    ~AnimPtrArray();
};

struct AnimChannelBlock {
    uint32_t m_words[0xa];
    AnimChannelBlock();
};

struct AnimEventQueue {
    uint32_t m_words[0x4];
    AnimEventQueue();
    ~AnimEventQueue();
};

struct AnimTrackSet : public AnimObjectBase {
    AnimPtrArray m_tracks;
    AnimPtrArray m_events;
    float m_timeScale;
    float m_weight;
    AnimChannelBlock m_channels;
    AnimEventQueue m_queue;

    AnimTrackSet();
    virtual void Reset();
    void Init();
};

AnimTrackSet::AnimTrackSet()
    : m_tracks()
    , m_events()
    , m_channels()
    , m_queue()
{
    Init();
    m_timeScale = 1.0f;
    m_weight = 1.0f;
}
