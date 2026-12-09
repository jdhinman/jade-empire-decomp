// Function: je_crt_006789a0
// Address:  0x006789a0 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:09:50.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006789a0
/*
 * Notes:
 * Unloads a sound bank (`CSoundBank::Unload`, 0x006789a0), releasing every active audio handle in the bank's sound entry table, deleting the entry array and auxiliary heap buffer, and closing the backing file stream. Called during sound bank teardown and reload (0x0066d600, 0x00678a40, 0x00679410).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CSoundBank`.
 *   - `+0x00`: `SSoundBankHeader* m_pHeader`, holding `unsigned int m_nNumSounds` at `+0x20` and `SSoundEntryDesc* m_pSounds` at `+0x24` (each entry is `0x11c` bytes with `int m_nHandle` at `+0x114`).
 *   - `+0x04`: `void* m_pBuffer` (heap buffer freed via `delete[]` at 0x006b2306).
 *   - `+0x08`: `void* m_pFile` (`FILE*` closed via `fclose` at 0x006b2a4e).
 * 
 * Algorithm and side effects:
 * - When `m_pHeader`, `m_pHeader->m_nNumSounds > 0`, and `m_pHeader->m_pSounds` are all valid, iterates `unsigned int i` from `0` to `m_nNumSounds - 1`. For each entry with `m_nHandle != -1`, calls `ReleaseSoundHandle(m_nHandle)` (0x00672d10) and resets `m_nHandle = -1`.
 * - Zeroes `m_pHeader->m_nNumSounds`, deletes `m_pHeader->m_pSounds` via `delete[]`, and clears `m_pHeader->m_pSounds = 0`.
 * - Independently deletes and nulls `m_pBuffer` if non-null, and closes and nulls `m_pFile` if non-null.
 * 
 * Compiler codegen notes:
 * - Reuses `ebx = 0` for null comparisons and zero stores before and after the loop (resetting `xor ebx, ebx` after the loop uses `ebx` as the induction variable) and steps `ebp` by `0x11c` bytes per `SSoundEntryDesc` entry with zero local stack frame.
 */

extern "C" int fclose(void* pFile);
extern void ReleaseSoundHandle(int nHandle);

struct SSoundEntryDesc {
    unsigned char m_pad00[0x114];
    int m_nHandle;
    unsigned char m_pad118[0x4];
};

struct SSoundBankHeader {
    unsigned char m_pad00[0x20];
    unsigned int m_nNumSounds;
    SSoundEntryDesc* m_pSounds;
};

class CSoundBank {
public:
    SSoundBankHeader* m_pHeader;
    void* m_pBuffer;
    void* m_pFile;

    void Unload();
};

void CSoundBank::Unload() {
    if (m_pHeader && m_pHeader->m_nNumSounds > 0 && m_pHeader->m_pSounds) {
        for (unsigned int i = 0; i < m_pHeader->m_nNumSounds; ++i) {
            SSoundEntryDesc* pEntry = &m_pHeader->m_pSounds[i];
            if (pEntry && pEntry->m_nHandle != -1) {
                ReleaseSoundHandle(pEntry->m_nHandle);
                pEntry->m_nHandle = -1;
            }
        }
        m_pHeader->m_nNumSounds = 0;
        delete[] m_pHeader->m_pSounds;
        m_pHeader->m_pSounds = 0;
    }

    if (m_pBuffer) {
        delete[] m_pBuffer;
        m_pBuffer = 0;
    }

    if (m_pFile) {
        fclose(m_pFile);
        m_pFile = 0;
    }
}
