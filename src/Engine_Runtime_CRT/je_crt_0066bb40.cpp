// Function: je_crt_0066bb40
// Address:  0x0066bb40 (387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:51:02.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066bb40
/*
 * Notes:
 * Activates a named audio wave bank in CExoSound (`.\exosound.cpp`) using binary search over the sorted wave bank table.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CExoSound* audio manager instance.
 * - `sWaveBankName` ([esp+0x24]): const CExoStringEx& (12-byte string: `m_sString` +0x00, `m_nBufferLength` +0x04, `m_nAllocId` +0x08).
 * - `nFlags` ([esp+0x28]): activation mode/flags forwarded to `CExoWaveBank::Activate`.
 * - `CExoSound` fields: `+0x260 m_bInitialized`, `+0x2BC m_pWaveBanks` (array of 0x24-byte `CExoWaveBank` entries with `m_sName` at `+0x0C`), `+0x2C8 m_nNumWaveBanks`.
 * 
 * Algorithm & Side Effects:
 * - Guards on `m_bInitialized` and checks `sWaveBankName.IsEmpty()`; logs an error via `g_pExoBase->m_pDebug->WriteToErrorFile(0x1620, ...)` and returns 0 if empty.
 * - Binary searches `[0, m_nNumWaveBanks)` with `nMid = (nLow + nHigh) >> 1` and inlined `GetWaveBank(nMid)` (which re-checks `m_bInitialized` and asserts on out-of-range index at line 0x166F), comparing bank names via `_stricmp`.
 * - On match, constructs local `CExoStringEx sEmpty("")` under SEH state 0 and returns `pWaveBank->Activate(nFlags, sEmpty, 0)`. Otherwise logs line 0x1647 and returns 0.
 * 
 * Codegen Notes:
 * - Caching `int bInit = m_bInitialized;` at entry emits `mov eax, [ebx+0x260]; test eax, eax` while `/G7` emits `cmp [ebx+0x260], 0` in the loop and `add esi, 1`, matching all 111 instructions.
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

class CExoStringEx {
public:
    CExoStringEx(const char* pStr);
    ~CExoStringEx();
    const char* CStr() const;

    bool IsEmpty() const {
        return !m_sString || m_sString[0] == '\0';
    }

    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nAllocId;
};

class CExoDebug {
public:
    void WriteToErrorFile(int nLine, const char* pFile, const char* pMsg);
    void AssertFail(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoWaveBank {
public:
    int Activate(int nFlags, const CExoStringEx& sPath, int bUnused);

    unsigned char m_pad00[0xc];
    CExoStringEx m_sName;
    unsigned char m_pad18[0xc];
};

class CExoSound {
public:
    CExoWaveBank* GetWaveBank(uint32_t nIndex) {
        if (!m_bInitialized) {
            return 0;
        }
        if (nIndex >= m_nNumWaveBanks) {
            g_pExoBase->m_pDebug->AssertFail(0x166f, ".\\exosound.cpp", "CExoSound::GetWaveBank() WaveBank index out of range");
        }
        return &m_pWaveBanks[nIndex];
    }

    int ActivateWaveBank(const CExoStringEx& sWaveBankName, int nFlags);

    unsigned char m_pad000[0x260];
    int m_bInitialized;
    unsigned char m_pad264[0x58];
    CExoWaveBank* m_pWaveBanks;
    unsigned char m_pad2C0[0x8];
    uint32_t m_nNumWaveBanks;
};

int CExoSound::ActivateWaveBank(const CExoStringEx& sWaveBankName, int nFlags) {
    int bInit = m_bInitialized;
    if (!bInit) {
        return 0;
    }

    if (sWaveBankName.IsEmpty()) {
        g_pExoBase->m_pDebug->WriteToErrorFile(0x1620, ".\\exosound.cpp", "CExoSound::ActivateWaveBank() WaveBank doesnt exist");
        return 0;
    }

    int nLow = 0;
    int nHigh = m_nNumWaveBanks;
    while (nHigh > nLow) {
        int nMid = (nLow + nHigh) >> 1;
        CExoWaveBank* pWaveBank = GetWaveBank(nMid);
        if (!pWaveBank) {
            return 0;
        }

        int nCmp = _stricmp(pWaveBank->m_sName.CStr(), sWaveBankName.CStr());
        if (nCmp == 0) {
            CExoStringEx sEmpty("");
            return pWaveBank->Activate(nFlags, sEmpty, 0);
        }
        if (nCmp < 0) {
            nLow = nMid + 1;
        } else {
            nHigh = nMid;
        }
    }

    g_pExoBase->m_pDebug->WriteToErrorFile(0x1647, ".\\exosound.cpp", "CExoSound::ActivateWaveBank() WaveBank doesnt exist");
    return 0;
}
