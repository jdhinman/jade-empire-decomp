// Function: je_crt_0066f2f0
// Address:  0x0066f2f0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:05:21.438Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066f2f0
/*
 * Notes:
 * Plays a named sound or voice-over entry through `CExoSound` (`CExoSound::PlayVoiceOver`, 0x0066f2f0), resolving the sound entry and audio player, preparing playback state, and returning the resulting sound handle.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CExoSound`.
 *   - `+0x260`: `int m_bInitialized`.
 *   - `+0x2d4`: `int m_nDefaultVolume` passed to `CSoundPlayer::Play`.
 * - `pName`: `const CExoString*` sound resource name (`m_sString` at `+0x00`).
 * - `nParam`: `int` playback parameter forwarded to `CSoundPlayer::Play`.
 * - `g_pSoundManager` (`0x0076c92c`): global `CSoundManager*` used to resolve the player via `GetPlayer` (0x00669a90).
 * 
 * Algorithm and edge cases:
 * - Initializes `int nHandle = 0`. Returns `0` immediately if `pName->m_sString` is null/empty or `m_bInitialized == 0`.
 * - Looks up `CSoundEntry* pEntry = FindSoundEntry(pName)` (0x00669360); returns `0` if not found.
 * - Resolves `CSoundPlayer* pPlayer = g_pSoundManager->GetPlayer(pEntry->m_nPlayerId)` (`+0x08`); returns `0` if null.
 * - If `pPlayer->IsReady()` (0x0067db20) returns non-zero, calls `PreparePlayback()` (0x0066e720) and `pPlayer->Play(0, pEntry->m_nSoundData, nParam, m_nDefaultVolume, &nHandle)` (0x0067ab50), then returns `nHandle`.
 * 
 * Compiler codegen notes:
 * - Splitting all three guards (`!pName->m_sString`, `pName->m_sString[0] == '\0'`, `!m_bInitialized`) into separate early `return 0;` statements places the shared `xor eax, eax; pop esi; pop ecx; ret 8` epilogue inline before pushing `edi` and `ebx` (which are shrink-wrapped around the subsequent lookups).
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
};

struct CSoundEntry {
    unsigned char m_pad00[0x4];
    unsigned int m_nSoundData;
    unsigned int m_nPlayerId;
};

struct CSoundPlayer {
    int IsReady();
    void Play(int nFlags, unsigned int nSoundData, int nParam, int nVolume, int* pOutHandle);
};

struct CSoundManager {
    CSoundPlayer* GetPlayer(unsigned int nPlayerId);
};

extern CSoundManager* g_pSoundManager;

class CExoSound {
public:
    unsigned char m_pad00[0x260];
    int m_bInitialized;
    unsigned char m_pad264[0x70];
    int m_nDefaultVolume;

    CSoundEntry* FindSoundEntry(const CExoString* pName);
    void PreparePlayback();
    int PlayVoiceOver(const CExoString* pName, int nParam);
};

int CExoSound::PlayVoiceOver(const CExoString* pName, int nParam) {
    int nHandle = 0;
    if (!pName->m_sString) {
        return 0;
    }
    if (pName->m_sString[0] == '\0') {
        return 0;
    }
    if (!m_bInitialized) {
        return 0;
    }

    CSoundEntry* pEntry = FindSoundEntry(pName);
    if (!pEntry) {
        return 0;
    }

    CSoundPlayer* pPlayer = g_pSoundManager->GetPlayer(pEntry->m_nPlayerId);
    if (!pPlayer) {
        return 0;
    }

    if (pPlayer->IsReady()) {
        PreparePlayback();
        pPlayer->Play(0, pEntry->m_nSoundData, nParam, m_nDefaultVolume, &nHandle);
    }
    return nHandle;
}
