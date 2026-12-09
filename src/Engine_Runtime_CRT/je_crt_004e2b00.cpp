// Function: je_crt_004e2b00
// Address:  0x004e2b00 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:28:53.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2b00
/*
 * Notes:
 * Subsystem: Audio Channel / Sound Group Management (`CSoundGroup`, `CSoundChannel`, `CAudioSystem`).
 * 
 * Role: `CSoundGroup::SetActive(int bActive)` (`__thiscall`, 1 stack parameter) enables or disables playback across all sound channels in a sound group when the global audio system is active.
 * 
 * Parameters & Key Struct Offsets:
 * - `g_pAudioSystem` (`0x76c92c`): Global audio manager; `m_bEnabled` at `+0x260` gates the entire method (early return when zero).
 * - `this` (`ecx`, preserved in `esi`): `CSoundGroup` instance.
 *   - `+0x04`: `int m_bMuted` — updated to `(bActive == 0)` whenever `m_nState == -1`.
 *   - `+0x10`: `int m_nState` — default/unassigned state sentinel `-1` (`0xffffffff`).
 *   - `+0x38`: `CExoArrayList<CSoundChannel*> m_aChannels` (`m_nNum` at `+0x38`, `m_nAllocated` at `+0x3c`, `m_pElements` at `+0x40`).
 * - `bActive` (`[esp+0xc]` after `push esi; push ebp`, cached in `ebp`): Non-zero to activate eligible channels, zero to stop all channels.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `g_pAudioSystem->m_bEnabled == 0`.
 * 2. If `m_nState == -1`, sets `m_bMuted = (bActive == 0)` via `sete cl`.
 * 3. Iterates `i` (`ebx`) from `0` while `i < m_aChannels.m_nNum`:
 *    - Retrieves `pChannel = m_aChannels[i]` with inlined `CExoArrayList::operator[]` bounds assertion (`exobase.h` line `0x72b`).
 *    - If `pChannel` is non-null, evaluates `bEligible = IsChannelEligible(pChannel)` (`0x6768b0`) unconditionally.
 *    - If `bActive && bEligible`, invokes `StartChannel(pChannel)` (`0x677520`); otherwise calls `pChannel->Stop()` (`0x6765a0`).
 * 
 * Compiler Codegen Notes:
 * Evaluating `IsChannelEligible(pChannel)` into a local before testing `bActive && bEligible` reproduces the exact call-before-branch order (`call 0x6768b0; test ebp, ebp; je; test eax, eax; je`) and shrink-wrapped `push ebp` / `push ebx` / `push edi`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CAudioSystem {
    unsigned char m_pad00[0x260];
    int m_bEnabled;
};

extern CAudioSystem* g_pAudioSystem;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CSoundChannel {
    void Stop();
};

class CSoundGroup {
public:
    unsigned char m_pad00[0x4];
    int m_bMuted;
    unsigned char m_pad08[0x8];
    int m_nState;
    unsigned char m_pad14[0x24];
    CExoArrayList<CSoundChannel*> m_aChannels;

    int IsChannelEligible(CSoundChannel* pChannel);
    void StartChannel(CSoundChannel* pChannel);
    void SetActive(int bActive);
};

void CSoundGroup::SetActive(int bActive) {
    if (!g_pAudioSystem->m_bEnabled) {
        return;
    }

    if (m_nState == -1) {
        m_bMuted = (bActive == 0);
    }

    for (int i = 0; i < m_aChannels.m_nNum; ++i) {
        CSoundChannel* pChannel = m_aChannels[i];
        if (pChannel) {
            int bEligible = IsChannelEligible(pChannel);
            if (bActive && bEligible) {
                StartChannel(pChannel);
            } else {
                pChannel->Stop();
            }
        }
    }
}
