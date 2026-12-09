// Function: je_crt_0066c990
// Address:  0x0066c990 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:57:45.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066c990
/*
 * Notes:
 * Registers an audio channel in `CAudioManager`'s `CExoArrayList<CAudioChannel*>` slot array (`CAudioManager::RegisterChannel`, 0x0066c990), reusing the first null slot if one exists or appending to the end via `CExoArrayList::Add`, and recording the assigned slot index back into the channel object. Called during channel creation (0x0066ce90).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CAudioManager`, embedding `CExoArrayList<CAudioChannel*> m_aChannels` at offset `+0x204` (`+0x204` `m_nNum`, `+0x208` `m_nArraySize`, `+0x20c` `m_pElements`).
 * - `pChannel`: pointer to `CAudioChannel`, whose `unsigned int m_nSlotIndex` resides at offset `+0x10`.
 * 
 * Algorithm and side effects:
 * - Scans `unsigned int i` from `0` up to `(unsigned int)m_aChannels.m_nNum`, accessing each entry via bounds-checked `CExoArrayList::operator[]` (`..\commoninclude\exobase.h` line 1835 / `0x72b`), stopping at the first null entry.
 * - Stores `pChannel->m_nSlotIndex = i`.
 * - If `i >= (unsigned int)m_aChannels.m_nNum`, appends `pChannel` via `m_aChannels.Add(pChannel)` (0x0066bfd0); otherwise assigns `m_aChannels[i] = pChannel` (again bounds-checked via `operator[]`).
 * 
 * Compiler codegen notes:
 * - Defining `CExoArrayList<T>::Add(const T&)` as `__declspec(noinline)` in the same TU mirrors how `exobase.h` template methods are visible to MSVC 7.1's intra-TU escape/alias analysis: MSVC proves `&pChannel` does not escape to `AssertFail` and keeps `pChannel` live in `ebx` across the second bounds-check assertion.
 */

struct CExoAssertLogger {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBaseApp {
    unsigned char m_pad00[0x8];
    CExoAssertLogger* m_pLogger;
};

extern CExoBaseApp* g_pExoBaseApp;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseApp->m_pLogger->AssertFail(1835, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    __declspec(noinline) void Add(const T& elem) {
        if (m_nNum >= m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 1);
        }
        m_pElements[m_nNum++] = elem;
    }

    void Allocate(int nSize);
};

struct CAudioChannel {
    unsigned char m_pad00[0x10];
    unsigned int m_nSlotIndex;
};

class CAudioManager {
public:
    unsigned char m_pad00[0x204];
    CExoArrayList<CAudioChannel*> m_aChannels;

    void RegisterChannel(CAudioChannel* pChannel);
};

void CAudioManager::RegisterChannel(CAudioChannel* pChannel) {
    unsigned int i = 0;
    for (; i < (unsigned int)m_aChannels.m_nNum; ++i) {
        if (m_aChannels[i] == 0) {
            break;
        }
    }

    pChannel->m_nSlotIndex = i;
    if (i >= (unsigned int)m_aChannels.m_nNum) {
        m_aChannels.Add(pChannel);
    } else {
        m_aChannels[i] = pChannel;
    }
}
