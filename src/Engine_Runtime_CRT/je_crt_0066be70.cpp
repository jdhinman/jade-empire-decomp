// Function: je_crt_0066be70
// Address:  0x0066be70 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:03:18.754Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066be70
/*
 * Notes:
 * Removes a `CSoundSource` from `CExoSound`'s muted-looping list (`CExoSound::RemoveFromMutedLoopingList`, `.\exosound.cpp` line 6491 / `0x195b`), verifying that the slot matches `pSound` before nulling it out and resetting `pSound->m_nMutedLoopIndex` to `-1`. Called when muted looping sounds are stopped or destroyed (0x00676ab0, 0x00676e80, 0x00676ed0, 0x006776e0).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CExoSound`, embedding `CExoArrayList<CSoundSource*> m_aMutedLoopingList` at offset `+0x204` (`+0x204` `m_nNum`, `+0x208` `m_nArraySize`, `+0x20c` `m_pElements`).
 * - `pSound`: pointer to `CSoundSource`, holding `int m_nMutedLoopIndex` at offset `+0x10` (`-1` when not listed).
 * 
 * Algorithm and edge cases:
 * - Does nothing if `pSound->m_nMutedLoopIndex < 0`.
 * - Otherwise indexes `m_aMutedLoopingList[pSound->m_nMutedLoopIndex]` using bounds-checked `CExoArrayList::operator[]` (`..\commoninclude\exobase.h` line 1835 / `0x72b`).
 * - If the slot holds `pSound`, clears `m_aMutedLoopingList[pSound->m_nMutedLoopIndex] = 0`, sets `pSound->m_nMutedLoopIndex = -1`, and returns.
 * - If the slot does not match `pSound`, logs an error via `g_pExoBaseApp->m_pLogger->LogError(6491, ".\\exosound.cpp", ...)` (0x005a3290) and resets `pSound->m_nMutedLoopIndex = -1`.
 * 
 * Compiler codegen notes:
 * - Because the first `operator[]` call can invoke `AssertFail`, MSVC 7.1 reloads `pSound->m_nMutedLoopIndex` and re-checks bounds on the second `operator[]` assignment, emitting an early return on the matching path with zero local stack frame.
 */

struct CExoAssertLogger {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
    void LogError(int nLine, const char* sFile, const char* sMessage);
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
};

struct CSoundSource {
    unsigned char m_pad00[0x10];
    int m_nMutedLoopIndex;
};

class CExoSound {
public:
    unsigned char m_pad00[0x204];
    CExoArrayList<CSoundSource*> m_aMutedLoopingList;

    void RemoveFromMutedLoopingList(CSoundSource* pSound);
};

void CExoSound::RemoveFromMutedLoopingList(CSoundSource* pSound) {
    if (pSound->m_nMutedLoopIndex >= 0) {
        if (m_aMutedLoopingList[pSound->m_nMutedLoopIndex] == pSound) {
            m_aMutedLoopingList[pSound->m_nMutedLoopIndex] = 0;
            pSound->m_nMutedLoopIndex = -1;
            return;
        }
        g_pExoBaseApp->m_pLogger->LogError(
            6491,
            ".\\exosound.cpp",
            "CExoSound::RemoveFromMutedLoopingList()  CSoundSource mismatch"
        );
        pSound->m_nMutedLoopIndex = -1;
    }
}
