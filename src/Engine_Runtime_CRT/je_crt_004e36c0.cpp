// Function: je_crt_004e36c0
// Address:  0x004e36c0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:34:46.206Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e36c0
/*
 * Notes:
 * Subsystem: Audio Channel / Sound Group Slot Allocation (`CSoundGroup`, `CSoundChannel`, `CExoArrayList`).
 * 
 * Role: `CSoundGroup::AddChannel(CSoundChannel* pChannel)` (`__thiscall`, 1 stack parameter) inserts a sound channel into the first vacant (null) slot in `m_aChannels`, or appends it via `CExoArrayList::Add` when all existing slots are occupied, recording the assigned slot index back onto `pChannel`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, with `&m_aChannels` cached in `edi`): `CSoundGroup` instance.
 *   - `+0x38`: `CExoArrayList<CSoundChannel*> m_aChannels` (`m_nNum` at `+0x38`, `m_nAllocated` at `+0x3c`, `m_pElements` at `+0x40`).
 * - `pChannel` (`[esp+0x10]`, cached in `ebx`): Channel to register.
 *   - `+0x1c`: `unsigned int m_nChannelIndex` — assigned the chosen slot index `i`.
 * 
 * Algorithm & Side Effects:
 * 1. Scans `unsigned int i = 0` while `i < (unsigned int)m_aChannels.m_nNum`, checking `m_aChannels[i]` (with `exobase.h` line `0x72b` signed bounds assertion) and breaking on the first null entry.
 * 2. Stores `pChannel->m_nChannelIndex = i`.
 * 3. If `i >= (unsigned int)m_aChannels.m_nNum` (no free slot found), appends via `m_aChannels.Add(pChannel)` (`0x49ff40`, passing `&pChannel`); otherwise stores `pChannel` into `m_aChannels[i]`.
 * 
 * Compiler Codegen Notes:
 * Defining `CExoArrayList<T>::Add(const T&)` in the same TU (as in `exobase.h`, marked `__declspec(noinline)` to match the out-of-line call at `0x49ff40`) enables MSVC 7.1 `/O2` interprocedural alias analysis to prove `&pChannel` does not escape, allowing `pChannel` to stay cached in `ebx` across `AssertFailure`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    __declspec(noinline) void Add(const T& elem) {
        if (m_nNum > m_nAllocated) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nNum] = elem;
        ++m_nNum;
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CSoundChannel {
    unsigned char m_pad00[0x1c];
    unsigned int m_nChannelIndex;
};

class CSoundGroup {
public:
    unsigned char m_pad00[0x38];
    CExoArrayList<CSoundChannel*> m_aChannels;

    void AddChannel(CSoundChannel* pChannel);
};

void CSoundGroup::AddChannel(CSoundChannel* pChannel) {
    unsigned int i;
    for (i = 0; i < (unsigned int)m_aChannels.m_nNum; ++i) {
        if (!m_aChannels[i]) {
            break;
        }
    }

    pChannel->m_nChannelIndex = i;
    if (i >= (unsigned int)m_aChannels.m_nNum) {
        m_aChannels.Add(pChannel);
    } else {
        m_aChannels[i] = pChannel;
    }
}
