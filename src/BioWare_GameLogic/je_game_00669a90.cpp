// Function: je_game_00669a90
// Address:  0x00669a90 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:57:24.983Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669a90
/*
 * Notes:
 * Retrieves a pointer to a sound bank entry by index from BioWare's Aurora/Odyssey audio manager (`CExoSound::GetSoundBank`, VA `0x00669a90`, 76 bytes, originally in `exosound.cpp` line `0x165b` / 5723).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CExoSound*` in `ECX`, 1 stack argument, `ret 0x4`).
 * - `nIndex` (`uint32_t`, `[esp+0x4]`): zero-based unsigned index into the sound bank array.
 * - `CExoSound+0x260`: `int m_bInitialized` — non-zero when the audio subsystem has been initialized.
 * - `CExoSound+0x2b8`: `CExoSoundBank* m_pSoundBanks` — contiguous array of 36-byte (`0x24`) `CExoSoundBank` records.
 * - `CExoSound+0x2c4`: `uint32_t m_nNumSoundBanks` — current number of entries in `m_pSoundBanks`.
 * - Global `g_pExoBase` (`0x76c588`): `CExoBase*` singleton whose `+0x8` field holds `CExoDebug* m_pExoDebug`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bInitialized` (`this+0x260`) is zero, returns `NULL` immediately without saving `ESI`.
 * 2. Compares `nIndex` against `m_nNumSoundBanks` (`this+0x2c4`) using an unsigned comparison (`jb`).
 * 3. If `nIndex >= m_nNumSoundBanks`, logs a debug assertion via `g_pExoBase->m_pExoDebug->Assert(0x165b, ".\\exosound.cpp", "CExoSound::GetSoundBank() SoundBank index out of range")` (`0x6531f0`).
 * 4. Computes and returns `&m_pSoundBanks[nIndex]` (`m_pSoundBanks + nIndex * 36`).
 * 
 * Edge Cases & Codegen:
 * - The out-of-range assertion does not abort or clamp `nIndex` in release builds; it still computes and returns `&m_pSoundBanks[nIndex]`.
 * - MSVC 7.1 `/O2` shrinks the early-return path by deferring `push esi` until after the `m_bInitialized` check, and lowers `* 36` into `lea ecx, [esi+esi*8]` followed by `lea eax, [edx+ecx*4]`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoSoundBank {
    unsigned char m_data[0x24];
};

class CExoSound {
public:
    unsigned char m_pad00[0x260];
    int m_bInitialized;
    unsigned char m_pad264[0x54];
    CExoSoundBank* m_pSoundBanks;
    unsigned char m_pad2bc[0x8];
    uint32_t m_nNumSoundBanks;

    CExoSoundBank* GetSoundBank(uint32_t nIndex);
};

CExoSoundBank* CExoSound::GetSoundBank(uint32_t nIndex) {
    if (!m_bInitialized) {
        return 0;
    }

    if (nIndex >= m_nNumSoundBanks) {
        g_pExoBase->m_pExoDebug->Assert(
            0x165b,
            ".\\exosound.cpp",
            "CExoSound::GetSoundBank() SoundBank index out of range");
    }

    return &m_pSoundBanks[nIndex];
}
