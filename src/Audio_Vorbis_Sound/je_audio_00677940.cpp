// Function: je_audio_00677940
// Address:  0x00677940 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:40:06.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677940
/*
 * Notes:
 * CAudioBankMgr::CAudioBankMgr constructs a 0x64-byte audio bank manager containing five embedded 0x14-byte CAudioBank entries (m_banks[0..4]), initialized via eh_vector_constructor_iterator under EH state 0. It then initializes each bank's slot table and priority/category level: bank 0 gets 15 slots (0x3c bytes) with priority 5, banks 1 through 3 each get 20 slots (0x50 bytes) with priority 2, and bank 4 gets 20 slots (0x50 bytes) with priority 3. Each slot array is allocated with operator new and zero-initialized via inline rep stosd (memset). Modders increasing simultaneous sound channel limits or adjusting audio bank priorities can patch the slot counts (15/20) or priority constants (5/2/3) right here.
 */

#include <string.h>

typedef unsigned int uint32_t;
typedef int int32_t;

class CAudioBank {
public:
    uint32_t* m_pSlots;
    uint32_t m_f04;
    uint32_t m_f08;
    int32_t m_nCapacity;
    int32_t m_nPriority;

    CAudioBank();
    ~CAudioBank();

    void Init(int32_t nCap, int32_t nPrio) {
        m_nCapacity = nCap;
        m_pSlots = new uint32_t[nCap];
        m_nPriority = nPrio;
        memset(m_pSlots, 0, nCap * 4);
    }
};

class CAudioBankMgr {
public:
    CAudioBank m_banks[5];

    CAudioBankMgr();
};

CAudioBankMgr::CAudioBankMgr() {
    m_banks[0].Init(15, 5);
    m_banks[1].Init(20, 2);
    m_banks[2].Init(20, 2);
    m_banks[3].Init(20, 2);
    m_banks[4].Init(20, 3);
}
