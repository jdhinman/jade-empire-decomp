// Function: je_crt_0066b9c0
// Address:  0x0066b9c0 (384 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:42:35.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066b9c0
/*
 * Notes:
 * CExoSound::ActivateSoundBank(const CExoString& sBankName, int nPriority) (from `.\exosound.cpp`) locates a named sound bank via case-insensitive binary search and activates it with the requested priority/flag.
 * 
 * Parameters & Layout:
 * - `this` (ECX/EBX): `CExoSound` with `int m_bInitialized` at +0x260, `CSoundBank* m_pSoundBanks` at +0x2b8, and `int m_nNumSoundBanks` at +0x2c4.
 * - `sBankName` ([esp+0x24] / [esp+0x30]): `const CExoString&` (12 bytes) naming the target sound bank.
 * - `nPriority` ([esp+0x34]): Integer priority/mode written to `pBank->m_nPriority` (+0x00) before activation.
 * - `CSoundBank` (0x24 = 36 bytes): `int m_nPriority` at +0x00 and `CExoString m_sName` at +0x10.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if `!IsInitialized()`.
 * 2. If `sBankName.IsEmpty()`, logs a warning (`exosound.cpp` line `0x15e4`) via `g_pExoBase->m_pExoDebug->Warning` and returns 0.
 * 3. Binary-searches `[nLow=0, nHigh=m_nNumSoundBanks)` while `nHigh > nLow`, computing `nMid = (nLow + nHigh) >> 1`, fetching `pBank = GetSoundBank(nMid)` (which asserts on out-of-range unsigned index at line `0x165b`), and comparing `pBank->m_sName.CStr()` against `sBankName.CStr()` via `_stricmp`.
 * 4. On exact match, stores `pBank->m_nPriority = nPriority`, constructs a local `CExoString sEmpty("")`, and returns `pBank->Activate(sEmpty, 0)`.
 * 5. If not found, logs a warning at line `0x1604` and returns 0.
 * 
 * Codegen Notes:
 * Inlining `IsInitialized()`, passing `unsigned int` to `GetSoundBank`, writing `while (nHigh > nLow)`, and using a named `CExoString sEmpty("")` matches all 111 instructions under MSVC 7.1 `/O2 /G7`, including shrink-wrapped `ebp/esi/edi` pushes and the 0x10-byte SEH frame.
 */

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocatorId;

    CExoString(const char* szSource);
    ~CExoString();
    const char* CStr() const;

    int IsEmpty() const {
        return !m_sString || m_sString[0] == '\0';
    }
};

class CExoDebug {
public:
    void Warning(int nLine, const char* szFile, const char* szMessage);
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CSoundBank {
public:
    int m_nPriority;                // +0x00
    unsigned char m_pad04[0x0c];    // +0x04..+0x0f
    CExoString m_sName;             // +0x10..+0x1b
    unsigned char m_pad1c[0x08];    // +0x1c..+0x23 (total 0x24)

    int Activate(const CExoString& sParam, int bFlag);
};

class CExoSound {
public:
    unsigned char m_pad000[0x260];
    int m_bInitialized;             // +0x260
    unsigned char m_pad264[0x54];
    CSoundBank* m_pSoundBanks;      // +0x2b8
    unsigned char m_pad2bc[0x08];
    int m_nNumSoundBanks;           // +0x2c4

    int IsInitialized() const { return m_bInitialized; }

    CSoundBank* GetSoundBank(unsigned int nIndex) {
        if (!m_bInitialized) {
            return 0;
        }
        if (nIndex >= (unsigned int)m_nNumSoundBanks) {
            g_pExoBase->m_pExoDebug->Assert(0x165b, ".\\exosound.cpp", "CExoSound::GetSoundBank() SoundBank index out of range");
        }
        return &m_pSoundBanks[nIndex];
    }

    int ActivateSoundBank(const CExoString& sBankName, int nPriority);
};

int CExoSound::ActivateSoundBank(const CExoString& sBankName, int nPriority) {
    if (!IsInitialized()) {
        return 0;
    }

    if (sBankName.IsEmpty()) {
        g_pExoBase->m_pExoDebug->Warning(0x15e4, ".\\exosound.cpp", "CExoSound::ActivateSoundBank() SoundBank doesnt exist");
        return 0;
    }

    int nLow = 0;
    int nHigh = m_nNumSoundBanks;
    while (nHigh > nLow) {
        int nMid = (nLow + nHigh) >> 1;
        CSoundBank* pBank = GetSoundBank(nMid);
        int nCmp = _stricmp(pBank->m_sName.CStr(), sBankName.CStr());
        if (nCmp == 0) {
            pBank->m_nPriority = nPriority;
            CExoString sEmpty("");
            return pBank->Activate(sEmpty, 0);
        }
        if (nCmp < 0) {
            nLow = nMid + 1;
        } else {
            nHigh = nMid;
        }
    }

    g_pExoBase->m_pExoDebug->Warning(0x1604, ".\\exosound.cpp", "CExoSound::ActivateSoundBank() SoundBank doesnt exist");
    return 0;
}
