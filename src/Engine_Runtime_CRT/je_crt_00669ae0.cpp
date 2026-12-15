// Function: je_crt_00669ae0
// Address:  0x00669ae0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:57:02.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669ae0
/*
 * Notes:
 * CExoSound::GetWaveBank (VA 0x00669ae0, 76 bytes, Engine_Runtime_CRT.cpp / original BioWare source .\exosound.cpp) retrieves a pointer to an audio wave bank entry by zero-based index from the CExoSound subsystem.
 * 
 * Parameters (__thiscall, this in ECX, ret 0x4):
 * - nIndex (stack +0x4): unsigned 32-bit index into the wave bank table.
 * 
 * Key Object Layout:
 * - CExoSound+0x260 m_bInitialized (int): non-zero when the sound engine has been initialized.
 * - CExoSound+0x2BC m_pWaveBanks (CExoWaveBank*): contiguous array of 36-byte (0x24) wave bank descriptor records.
 * - CExoSound+0x2C8 m_nNumWaveBanks (uint32_t): number of allocated entries in m_pWaveBanks.
 * - Global 0x0076C588 g_pExoBase (CExoBase*): global base subsystem pointer whose +0x08 member (m_pExoDebug) exposes CExoDebug::Assert (VA 0x006531F0).
 * 
 * Algorithm & Side Effects:
 * 1. If m_bInitialized is 0, immediately returns NULL without touching the index or wave bank array.
 * 2. Performs an unsigned bounds check (nIndex >= m_nNumWaveBanks). If out of range, invokes g_pExoBase->m_pExoDebug->Assert(5743, ".\\exosound.cpp", "CExoSound::GetWaveBank() WaveBank index out of range") before continuing.
 * 3. Computes and returns &m_pWaveBanks[nIndex] (base + nIndex * 36).
 * 
 * Edge Cases & Compiler Codegen Notes:
 * The assertion does not prevent out-of-bounds pointer arithmetic if execution continues past Assert. MSVC 7.1 (/O2 /Oy) shrink-wraps the push of ESI (nIndex) past the m_bInitialized early-return path and lowers the 36-byte stride indexing into lea ecx, [esi+esi*8]; lea eax, [edx+ecx*4], matching all 23 instructions with zero stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoWaveBank {
    unsigned char m_data[36];
};

class CExoSound {
public:
    unsigned char m_pad00[0x260];
    int m_bInitialized;
    unsigned char m_pad264[0x58];
    CExoWaveBank* m_pWaveBanks;
    unsigned char m_pad2C0[0x8];
    uint32_t m_nNumWaveBanks;

    CExoWaveBank* GetWaveBank(uint32_t nIndex);
};

CExoWaveBank* CExoSound::GetWaveBank(uint32_t nIndex) {
    if (!m_bInitialized) {
        return 0;
    }

    if (nIndex >= m_nNumWaveBanks) {
        g_pExoBase->m_pExoDebug->Assert(
            5743,
            ".\\exosound.cpp",
            "CExoSound::GetWaveBank() WaveBank index out of range");
    }

    return &m_pWaveBanks[nIndex];
}
