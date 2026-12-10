// Function: je_game_004b5a40
// Address:  0x004b5a40 (791 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:14:06.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5a40
/*
 * Notes:
 * CAreaAmbients::SetEnvironment (0x004b5a40, __thiscall, 791 bytes, careaambients.cpp) switches the area's active ambient sound environment, ducking flagged base ambient channels, resolving sound metadata for the target environment, stopping channels no longer present in the new environment while preserving matching playing channels, and starting newly required ambient channels.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CAreaAmbients*, ECX -> EBX): `+0x00 m_pArea` (CArea*, `+0x1c m_pStaticRes` with `+0x140 m_pBaseEnv` and `+0x144 m_nBaseEnvCount`), `+0x04 m_pBaseChannels` (CSoundChannel[m_nNumBaseChannels], stride `0x5c`), `+0x08 m_pEnvChannels` (CSoundChannel[m_nNumEnvChannels], stride `0x5c`), `+0x0c m_nNumEnvChannels`, `+0x10 m_nNumBaseChannels`, `+0x14 m_apSoundInfo` (CSoundInfo**), `+0x18 m_abMatched` (int*).
 * - `nEnvId` (`[esp+0x34]`): target environment ID; `0` clears the overlay environment, non-zero looks up `m_pArea->FindEnvironment(nEnvId)` and returns early if not found.
 * - `CSoundChannel` (size `0x5c`): `+0x04 m_pSoundHandle`, `+0x0c m_nSoundId`, `+0x18 m_bPlaying`.
 * - `CSoundEnvironment`: `+0x1c m_nDuckLevel`, `+0x20 m_pEntries` (CSoundEnvEntry[], stride `0x14`: `+0x0c m_bDuckVolume`, `+0x10 m_bEnabled`), `+0x24 m_nNumEntries`.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves `pNewEnv` when `nEnvId != 0`, returning immediately on lookup failure.
 * 2. Fetches `pBaseEnv = m_pArea->GetSoundEnvironment()` (asserting `carea.h:0x142` if `m_pStaticRes == NULL`); if present, iterates `m_nNumBaseChannels` and fades `"Volume"` to `pBaseEnv->m_nDuckLevel` over `0x5dc` (1500 ms) on every base channel whose entry has `m_bDuckVolume != 0`.
 * 3. Populates `m_apSoundInfo[0..m_nNumEnvChannels-1]` by calling `g_pAudioSystem->FindSoundInfo(pNewEnv->GetEntry(i)->GetSoundName())` for enabled entries (and nulling others), then zeroes `m_abMatched` via `memset`.
 * 4. Scans playing `m_pEnvChannels[i]`: searches `m_apSoundInfo[j]` for a matching `m_nSoundId` whose `g_pAudioSystem->GetSoundHandle(pInfo->m_nBankId)` matches `pChan->GetSoundHandle()`; if matched, sets `m_abMatched[j] = 1`, otherwise stops the channel with fade (`Stop(1)`).
 * 5. Scans `pNewEnv` entries `0..GetNumEntries()-1`: for each enabled, unmatched entry, advances `nSlot` past playing `m_pEnvChannels` (asserting `.\careaambients.cpp:0x104` if `nSlot >= pNewEnv->m_nNumEntries`) and starts playback via `g_pAudioSystem->PlayChannel(&m_pEnvChannels[nSlot], entry->GetSoundName(), -1, 0, 0)`.
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc` with 0x24-byte frame, 2 SEH unwind states (for the two `CExoString` sret returns from `GetSoundName()`), and in-place stack construction (`sub esp, 0xc`) for passing 12-byte `CExoString("Volume")` by value when `CExoString(const CExoString&)` is declared.
 * - Inline getters `CSoundChannel::IsPlaying()`, `GetSoundId()`, `GetSoundHandle()` and `CSoundEnvironment::GetNumEntries()` / `GetEntry()` establish the exact `ebx=this, esi=pChan, edi=j, ebp=bFound` register coloring in loop 3 and exact `stack_delta=0` across all 250 instructions.
 */

#include <string.h>

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString(const char* szStr);
    CExoString(const CExoString& sOther);
    ~CExoString();
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CSoundChannel {
    unsigned char m_pad00[0x04];
    void* m_pSoundHandle;               // +0x04
    unsigned char m_pad08[0x04];
    unsigned long m_nSoundId;           // +0x0c
    unsigned char m_pad10[0x08];
    int m_bPlaying;                     // +0x18
    unsigned char m_pad1C[0x40];        // total 0x5c

    void Stop(int bFade);
    __forceinline int IsPlaying() const { return m_bPlaying; }
    __forceinline unsigned long GetSoundId() const { return m_nSoundId; }
    __forceinline void* GetSoundHandle() const { return m_pSoundHandle; }
};

struct CSoundInfo {
    unsigned char m_pad00[0x04];
    unsigned long m_nSoundId;           // +0x04
    unsigned long m_nBankId;            // +0x08
};

struct CAudioSystem {
    void SetChannelParam(CSoundChannel* pChan, CExoString sParam, int nValue, int nFadeMs);
    CSoundInfo* FindSoundInfo(const CExoString& sName);
    void* GetSoundHandle(unsigned long nBankId);
    void PlayChannel(CSoundChannel* pChan, const CExoString& sName, int nLoop, int nFlags, int nPriority);
};

extern CAudioSystem* g_pAudioSystem;

struct CSoundEnvEntry {
    unsigned char m_pad00[0x0c];
    int m_bDuckVolume;                  // +0x0c
    int m_bEnabled;                     // +0x10

    CExoString GetSoundName();
};

struct CSoundEnvironment {
    unsigned char m_pad00[0x1c];
    int m_nDuckLevel;                   // +0x1c
    CSoundEnvEntry* m_pEntries;         // +0x20
    unsigned long m_nNumEntries;        // +0x24

    __forceinline unsigned long GetNumEntries() const { return m_nNumEntries; }
    __forceinline CSoundEnvEntry* GetEntry(unsigned long nIndex) {
        if (nIndex < m_nNumEntries) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

struct CAreaStaticRes {
    unsigned char m_pad00[0x140];
    CSoundEnvironment* m_pBaseEnv;      // +0x140
    int m_nBaseEnvCount;                // +0x144
};

struct CArea {
    unsigned char m_pad00[0x1c];
    CAreaStaticRes* m_pStaticRes;       // +0x1c

    CSoundEnvironment* FindEnvironment(int nEnvId);

    __forceinline CSoundEnvironment* GetSoundEnvironment() {
        if (!m_pStaticRes) {
            g_pExoBase->m_pDebug->Assert(0x142, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
                                         "CArea::GetSoundEnvironment() Static CResObject NULL");
        }
        if (m_pStaticRes->m_nBaseEnvCount > 0) {
            return m_pStaticRes->m_pBaseEnv;
        }
        return 0;
    }
};

struct CAreaAmbients {
    CArea* m_pArea;                     // +0x00
    CSoundChannel* m_pBaseChannels;     // +0x04
    CSoundChannel* m_pEnvChannels;      // +0x08
    unsigned long m_nNumEnvChannels;    // +0x0c
    unsigned long m_nNumBaseChannels;   // +0x10
    CSoundInfo** m_apSoundInfo;         // +0x14
    int* m_abMatched;                   // +0x18

    void SetEnvironment(int nEnvId);
};

void CAreaAmbients::SetEnvironment(int nEnvId) {
    CSoundEnvironment* pNewEnv = 0;
    if (nEnvId != 0) {
        pNewEnv = m_pArea->FindEnvironment(nEnvId);
        if (!pNewEnv) {
            return;
        }
    }

    CSoundEnvironment* pBaseEnv = m_pArea->GetSoundEnvironment();
    if (pBaseEnv) {
        int nDuckLevel = pBaseEnv->m_nDuckLevel;
        for (unsigned long i = 0; i < m_nNumBaseChannels; ++i) {
            if (pBaseEnv->GetEntry(i)->m_bDuckVolume) {
                g_pAudioSystem->SetChannelParam(&m_pBaseChannels[i], "Volume", nDuckLevel, 0x5dc);
            }
        }
    }

    for (unsigned long i = 0; i < m_nNumEnvChannels; ++i) {
        if (pNewEnv && pNewEnv->GetEntry(i) && pNewEnv->GetEntry(i)->m_bEnabled) {
            m_apSoundInfo[i] = g_pAudioSystem->FindSoundInfo(pNewEnv->GetEntry(i)->GetSoundName());
        } else {
            m_apSoundInfo[i] = 0;
        }
    }

    memset(m_abMatched, 0, m_nNumEnvChannels * 4);

    for (unsigned long i = 0; i < m_nNumEnvChannels; ++i) {
        CSoundChannel* pChan = &m_pEnvChannels[i];
        int bFound = 0;
        if (pChan->IsPlaying()) {
            unsigned long j = 0;
            while (pNewEnv && !bFound && j < pNewEnv->GetNumEntries()) {
                CSoundInfo* pInfo = m_apSoundInfo[j];
                if (pInfo && pChan->GetSoundId() == pInfo->m_nSoundId) {
                    void* pHandle = g_pAudioSystem->GetSoundHandle(pInfo->m_nBankId);
                    if (pHandle && pHandle == pChan->GetSoundHandle()) {
                        bFound = 1;
                        m_abMatched[j] = 1;
                    }
                }
                ++j;
            }
            if (!bFound) {
                pChan->Stop(1);
            }
        }
    }

    unsigned long nSlot = 0;
    for (unsigned long i = 0; pNewEnv && i < pNewEnv->GetNumEntries(); ++i) {
        if (pNewEnv->GetEntry(i)->m_bEnabled && !m_abMatched[i]) {
            while (m_pEnvChannels[nSlot].m_bPlaying) {
                ++nSlot;
                if (nSlot >= pNewEnv->m_nNumEntries) {
                    g_pExoBase->m_pDebug->Assert(0x104, ".\\careaambients.cpp", 0);
                }
            }
            g_pAudioSystem->PlayChannel(&m_pEnvChannels[nSlot], pNewEnv->GetEntry(i)->GetSoundName(), -1, 0, 0);
        }
    }
}
