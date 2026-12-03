// Function: je_audio_00676110
// Address:  0x00676110 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:59:58.133Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676110
/*
 * Notes:
 * Resets an Odyssey audio/Vorbis playback channel state block while intentionally preserving the 20-byte configuration region at offsets +0x2C..+0x3F (such as static volume, 3D distance attenuation, and speaker panning calibration): clears active stream/loop counters to 0 and resets voiceHandle (+0x0C), queueSlot (+0x1C), groupHandle (+0x28), and emitterId (+0x44) to invalid sentinel -1 between sound playback sessions.
 */

#include "je_common.h"

struct OdysseyAudioChannelState {
    uint32_t streamPtr;
    uint32_t bufferBytes;
    uint32_t sampleRate;
    int32_t voiceHandle;
    uint32_t cursorOffset;
    uint32_t loopStart;
    uint32_t loopEnd;
    int32_t queueSlot;
    uint32_t flags;
    uint32_t fadeTimer;
    int32_t groupHandle;
    uint32_t preserved2C[5];
    uint32_t activeSubStream;
    int32_t emitterId;
    uint32_t pendingCmd;
    uint32_t errorCode;

    void sub_00676110();
};

void OdysseyAudioChannelState::sub_00676110() {
    streamPtr = 0;
    bufferBytes = 0;
    sampleRate = 0;
    voiceHandle = -1;
    cursorOffset = 0;
    loopStart = 0;
    loopEnd = 0;
    queueSlot = -1;
    flags = 0;
    fadeTimer = 0;
    groupHandle = -1;
    activeSubStream = 0;
    emitterId = -1;
    pendingCmd = 0;
    errorCode = 0;
}
