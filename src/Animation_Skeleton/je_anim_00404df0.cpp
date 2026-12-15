// Function: je_anim_00404df0
// Address:  0x00404df0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:29:48.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404df0
/*
 * Notes:
 * CAnimMotionController::CAnimMotionController default-constructs a skeletal animation motion controller by nulling its sample buffer pointer and invoking an inlined Reset() routine to establish default timing, blend, and state parameters.
 * 
 * Parameters & Struct Layout (`this` in `ECX`, returned in `EAX`):
 * - `+0x00` (`void* m_pSampleBuffer`): Dynamically allocated sample/keyframe buffer pointer, initialized to `NULL`.
 * - `+0x04` (`float m_fFrameRate`): Default playback/sampling rate set to `60.0f` (`0x42700000`).
 * - `+0x08` (`float m_fMaxBlendTime`): Upper blend duration bound set to `4.0f` (`0x40800000`).
 * - `+0x0c` (`float m_fMinBlendTime`): Lower blend duration bound set to `2.0f` (`0x40000000`).
 * - `+0x10` (`float m_fCurrentTime`): Playback time position initialized to `0.0f`.
 * - `+0x14` (`float m_fElapsedTime`): Elapsed accumulator initialized to `0.0f`.
 * - `+0x18` (`float m_fDefaultBlendWeight`): Default blend weight/factor set to `3.0f` (`0x40400000`).
 * - `+0x1c` (`int m_nSampleCount`): Sample count cleared to `0`.
 * - `+0x20` (`int m_nCurrentSample`): Active sample index cleared to `0`.
 * - `+0x24` (`int m_bLooping`): Loop flag enabled (`1`).
 * - `+0x28` (`int m_bEnabled`): Active/enabled flag set to `1`.
 * 
 * Algorithm & Compiler Codegen:
 * 1. Initializes `m_pSampleBuffer = NULL` before calling inlined `Reset()`.
 * 2. `Reset()` invokes `operator delete[]` on `m_pSampleBuffer` (a safe no-op on `NULL`, preserved in the compiled code as `push edi; call operator delete[]; add esp, 4`) and re-nulls `m_pSampleBuffer`.
 * 3. Under MSVC .NET 2003 (`/O2 /Oy`), `edi` holds zero across the `delete[]` call to zero-initialize fields `+0x00`, `+0x14`, `+0x10`, `+0x1c`, `+0x20`, `eax` holds `1` for `+0x24` and `+0x28`, `edi` is popped early once its live range ends, and the four non-zero float literals are stored directly as 32-bit IEEE-754 immediates before returning `this` in `eax`.
 */

#include "je_common.h"

class CAnimMotionController {
public:
    void* m_pSampleBuffer;
    float m_fFrameRate;
    float m_fMaxBlendTime;
    float m_fMinBlendTime;
    float m_fCurrentTime;
    float m_fElapsedTime;
    float m_fDefaultBlendWeight;
    int m_nSampleCount;
    int m_nCurrentSample;
    int m_bLooping;
    int m_bEnabled;

    void Reset();
    CAnimMotionController();
};

inline void CAnimMotionController::Reset() {
    delete[] (unsigned char*)m_pSampleBuffer;
    m_pSampleBuffer = 0;
    m_fElapsedTime = 0.0f;
    m_fCurrentTime = 0.0f;
    m_nSampleCount = 0;
    m_nCurrentSample = 0;
    m_bLooping = 1;
    m_bEnabled = 1;
    m_fFrameRate = 60.0f;
    m_fMinBlendTime = 2.0f;
    m_fMaxBlendTime = 4.0f;
    m_fDefaultBlendWeight = 3.0f;
}

CAnimMotionController::CAnimMotionController() {
    m_pSampleBuffer = 0;
    Reset();
}
