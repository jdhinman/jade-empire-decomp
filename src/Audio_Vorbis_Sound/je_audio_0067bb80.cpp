// Function: je_audio_0067bb80
// Address:  0x0067bb80 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:00:41.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_0067bb80
/*
 * Notes:
 * CSoundChannel::CSoundChannel (Audio_Sound.cpp, __thiscall, 154 B) default-constructs an audio channel object, allocating and zero-initializing its 0x54-byte stream buffer structure and resetting all channel state fields.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`CSoundChannel*` in `ecx`/`esi`):
 *   - `m_nFlags` (`+0x00`, `uint32_t`), `m_nChannelId` (`+0x04`, `int32_t`, initialized to `-1`).
 *   - `m_pStreamBuffer` (`+0x08`, `CSoundStreamBuffer*`), `m_nStatus` (`+0x0c`, `uint32_t`).
 *   - `m_sResourceName` (`+0x10`, 12-byte `CExoStringEx`, constructed via default ctor with SEH state 0).
 *   - `m_nVolumeParam` (`+0x1c`, `uint32_t`), `m_nPitchParam` (`+0x20`, `uint32_t`).
 * - `CSoundStreamBuffer` (`0x54` bytes): contains `m_nStreamState` (`+0x20`) and three 12-byte `CExoArrayList` members at `+0x2c`, `+0x38`, and `+0x44`.
 * 
 * Algorithm & Compiler Codegen:
 * Allocates `CSoundStreamBuffer` via `new`, which zero-initializes the three `CExoArrayList` members (`+0x2c..+0x4c`), then clears the full `0x54`-byte buffer via `memset` (`rep stosd`, `0x15` dwords) and resets `m_nStreamState` and channel fields. Because BioWare's `CExoArrayList(int32_t nInitialSize = 0)` has an `if (nInitialSize > 0) Allocate(nInitialSize)` branch, MSVC 7.1 reserves the 4-byte `new` unwind slot (`sub esp, 0x8`) while constant-folding `Allocate` away.
 */

#include "je_common.h"
#include <string.h>

struct CExoStringEx {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;
    CExoStringEx();
    ~CExoStringEx();
};

struct CExoArrayListStub {
    void *m_pElements;
    int32_t m_nNumAllocated;
    int32_t m_nNumElements;

    void Allocate(int32_t nCount);
    CExoArrayListStub(int32_t nInitialSize = 0)
        : m_pElements(0), m_nNumAllocated(0), m_nNumElements(0) {
        if (nInitialSize > 0) {
            Allocate(nInitialSize);
        }
    }
    ~CExoArrayListStub();
};

struct CSoundStreamBuffer {
    uint32_t m_aHeader[8];
    uint32_t m_nStreamState;
    uint32_t m_nReserved24;
    uint32_t m_nReserved28;
    CExoArrayListStub m_list2C;
    CExoArrayListStub m_list38;
    CExoArrayListStub m_list44;
    uint32_t m_nFooter50;
};

struct CSoundChannel {
    uint32_t m_nFlags;
    int32_t m_nChannelId;
    CSoundStreamBuffer *m_pStreamBuffer;
    uint32_t m_nStatus;
    CExoStringEx m_sResourceName;
    uint32_t m_nVolumeParam;
    uint32_t m_nPitchParam;

    CSoundChannel();
};

CSoundChannel::CSoundChannel() {
    m_pStreamBuffer = new CSoundStreamBuffer;
    if (m_pStreamBuffer != 0) {
        memset(m_pStreamBuffer, 0, sizeof(CSoundStreamBuffer));
        m_pStreamBuffer->m_nStreamState = 0;
    }
    m_nStatus = 0;
    m_nVolumeParam = 0;
    m_nFlags = 0;
    m_nPitchParam = 0;
    m_nChannelId = -1;
}
