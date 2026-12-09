// Function: je_crt_0066ca80
// Address:  0x0066ca80 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:57:59.983Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066ca80
/*
 * Notes:
 * Registers an audio stream in `CAudioManager`'s `CExoArrayList<CAudioStream*>` slot array (`CAudioManager::RegisterStream`, 0x0066ca80), reusing the first free null slot or appending via `CExoArrayList::Add`, and writing the assigned slot index into the stream object. Exact twin of `CAudioManager::RegisterChannel` (0x0066c990) operating on the stream table.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CAudioManager`, embedding `CExoArrayList<CAudioStream*> m_aStreams` at offset `+0x344` (`+0x344` `m_nNum`, `+0x348` `m_nArraySize`, `+0x34c` `m_pElements`).
 * - `pStream`: pointer to `CAudioStream`, whose `unsigned int m_nSlotIndex` resides at offset `+0x1c`.
 * 
 * Algorithm and side effects:
 * - Scans `unsigned int i` from `0` up to `(unsigned int)m_aStreams.m_nNum` using bounds-checked `CExoArrayList::operator[]` (`..\commoninclude\exobase.h` line 1835 / `0x72b`), breaking at the first null slot.
 * - Stores `pStream->m_nSlotIndex = i`.
 * - If `i >= (unsigned int)m_aStreams.m_nNum`, appends `pStream` via `m_aStreams.Add(pStream)` (0x0049ff40); otherwise stores `m_aStreams[i] = pStream` through `operator[]`.
 * 
 * Compiler codegen notes:
 * - Defining `CExoArrayList<T>::Add(const T&)` as `__declspec(noinline)` in the same TU matches the original `exobase.h` template visibility, allowing MSVC 7.1 to prove `&pStream` does not escape into `AssertFail` and keep `pStream` in `ebx` across the second bounds-check assertion with zero local stack frame.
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

struct CAudioStream {
    unsigned char m_pad00[0x1c];
    unsigned int m_nSlotIndex;
};

class CAudioManager {
public:
    unsigned char m_pad00[0x344];
    CExoArrayList<CAudioStream*> m_aStreams;

    void RegisterStream(CAudioStream* pStream);
};

void CAudioManager::RegisterStream(CAudioStream* pStream) {
    unsigned int i = 0;
    for (; i < (unsigned int)m_aStreams.m_nNum; ++i) {
        if (m_aStreams[i] == 0) {
            break;
        }
    }

    pStream->m_nSlotIndex = i;
    if (i >= (unsigned int)m_aStreams.m_nNum) {
        m_aStreams.Add(pStream);
    } else {
        m_aStreams[i] = pStream;
    }
}
