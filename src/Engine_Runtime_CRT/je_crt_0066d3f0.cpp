// Function: je_crt_0066d3f0
// Address:  0x0066d3f0 (519 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:59:44.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066d3f0
/*
 * Notes:
 * CAudioEngine::SelectSoundBank (VA 0x0066d3f0, Engine_Runtime_CRT.cpp) locates a named sound bank in m_pBanks438 (+0x438, count at +0x42c), registers all of its 0x20-byte CSoundEntry records with 6-character zero-padded numeric keys, and opens the corresponding audio stream at +0x3d0.
 * 
 * Bank search: clears m_pActiveBank43C (+0x43c) and iterates i < m_nBankCount42C while m_pActiveBank43C == null, matching each 0x14-byte CSoundBank::m_sName against szBankName.
 * 
 * Entry registration: on match, loops over all m_nEntryCount (+0x0c) entries in m_pEntries (+0x10). For each non-null entry, converts m_nId0C (+0x0c) to a CExoString, left-pads with "0" via CExoString::operator+ while strlen(sKey.CStr()) < 6, and calls RegisterEntry(&sKey, pEntry->m_nField18, &pEntry->m_nField14, &pEntry->m_nField10). Records m_pActiveBank43C = &m_pBanks438[i].
 * 
 * Stream activation: resets m_stream3D0 with flag 1 and calls LoadBankStream(&m_stream3D0, szBankName, -1, 0, 1). Modders adding voice/SFX banks should note the 6-digit zero-padded key convention.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" uint32_t __cdecl strlen(const char* szStr);

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* szText);
    CExoString(int32_t nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
    int32_t operator==(const char* szText) const;
    const char* CStr() const;
};

struct CSoundEntry {
    uint8_t m_pad00[0x0c];
    int32_t m_nId0C;          // 0x0c
    uint32_t m_nField10;      // 0x10
    uint32_t m_nField14;      // 0x14
    uint32_t m_nField18;      // 0x18
    uint32_t m_pad1C;         // 0x1c (total 0x20)
};

struct CSoundBank {
    CExoString m_sName;       // 0x00..0x0b
    uint32_t m_nEntryCount;   // 0x0c
    CSoundEntry* m_pEntries;  // 0x10 (total 0x14)
};

class CAudioStream {
public:
    uint8_t m_data[0x5c];
    void Reset(int32_t bFlag);
};

class CAudioEngine {
public:
    uint8_t m_pad000[0x3d0];
    CAudioStream m_stream3D0;     // 0x3d0..0x42b
    uint32_t m_nBankCount42C;     // 0x42c
    uint8_t m_pad430[0x08];
    CSoundBank* m_pBanks438;      // 0x438
    CSoundBank* m_pActiveBank43C; // 0x43c

    void RegisterEntry(CExoString* pKey, uint32_t nField18, uint32_t* pField14, uint32_t* pField10);
    void LoadBankStream(CAudioStream* pStream, const char* szBankName, int32_t nFlag1, int32_t nFlag2, int32_t nFlag3);
    void SelectSoundBank(const char* szBankName);
};

void CAudioEngine::SelectSoundBank(const char* szBankName) {
    CExoString sUnused;
    m_pActiveBank43C = 0;

    for (uint32_t i = 0; i < m_nBankCount42C && m_pActiveBank43C == 0; ++i) {
        if (m_pBanks438[i].m_sName == szBankName) {
            for (uint32_t j = 0; j < m_pBanks438[i].m_nEntryCount; ++j) {
                CSoundEntry* pEntry = &m_pBanks438[i].m_pEntries[j];
                if (pEntry != 0) {
                    CExoString sKey(pEntry->m_nId0C);
                    while (strlen(sKey.CStr()) < 6) {
                        sKey = CExoString("0") + sKey;
                    }
                    RegisterEntry(&sKey, pEntry->m_nField18, &pEntry->m_nField14, &pEntry->m_nField10);
                }
            }
            m_pActiveBank43C = &m_pBanks438[i];
        }
    }

    m_stream3D0.Reset(1);
    LoadBankStream(&m_stream3D0, szBankName, -1, 0, 1);
}
