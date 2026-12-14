// Function: je_crt_00577e10
// Address:  0x00577e10 (507 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:52.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577e10
/*
 * Notes:
 * Initializes the 18 character-sheet / combat-style stat display entries starting at offset 0x3f2c to default sentinel values (-1, 0xC1, -1) and assigns each entry's localized TLK string reference ID (CGuiCharacterSheet::InitStatEntries, Engine_Runtime_CRT.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX with 0 stack arguments (`ret`), returning void.
 * 
 * Key Struct Offsets:
 * - +0x3f2c..+0x4003: CGuiStatEntry m_aStats[18] (each entry is 12 bytes: int m_nValue at +0x0, int m_nLabelStrRef at +0x4, int m_nBonus at +0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes the first 10 entries (0..9) in two unrolled passes (m_nValue = -1 / m_nBonus = -1, then m_nLabelStrRef = 0xC1) and resets the remaining 8 entries (10..17) to {-1, 0xC1, -1}.
 * 2. Assigns each of the 18 entries its specific TLK StrRef (0xC2, 0x17A, 0xB6, 0xB3, 0xBB, 0xB1, 0xB8, 0xA549, 0xBE, 0x1227B, 0xBF, 0xBE, 0xEB, 0x17A, 0xEC, 0xED, 0xB1, 0xB8).
 * 
 * Codegen Notes:
 * - Splitting the first 10 entries into two 10-iteration loops (which MSVC 7.1 fully unrolls) followed by 8 inline Reset() calls matches all 77/77 instructions with 0 branches, 0 calls, and exact register reuse of eax=-1, edx=0xC1, edx=0xB8, eax=0xBE.
 */

#include "je_common.h"

struct CGuiStatEntry {
    int m_nValue;
    int m_nLabelStrRef;
    int m_nBonus;
    void Reset() {
        m_nValue = -1;
        m_nLabelStrRef = 0xC1;
        m_nBonus = -1;
    }
};

class CGuiCharacterSheet {
public:
    unsigned char m_pad00[0x3F2C];
    CGuiStatEntry m_aStats[18];

    void InitStatEntries();
};

void CGuiCharacterSheet::InitStatEntries() {
    for (int i = 0; i < 10; i++) {
        m_aStats[i].m_nValue = -1;
        m_aStats[i].m_nBonus = -1;
    }
    for (int i = 0; i < 10; i++) {
        m_aStats[i].m_nLabelStrRef = 0xC1;
    }
    m_aStats[10].Reset();
    m_aStats[11].Reset();
    m_aStats[12].Reset();
    m_aStats[13].Reset();
    m_aStats[14].Reset();
    m_aStats[15].Reset();
    m_aStats[16].Reset();
    m_aStats[17].Reset();

    m_aStats[0].m_nLabelStrRef = 0xC2;
    m_aStats[1].m_nLabelStrRef = 0x17A;
    m_aStats[2].m_nLabelStrRef = 0xB6;
    m_aStats[3].m_nLabelStrRef = 0xB3;
    m_aStats[4].m_nLabelStrRef = 0xBB;
    m_aStats[5].m_nLabelStrRef = 0xB1;
    m_aStats[6].m_nLabelStrRef = 0xB8;
    m_aStats[7].m_nLabelStrRef = 0xA549;
    m_aStats[8].m_nLabelStrRef = 0xBE;
    m_aStats[9].m_nLabelStrRef = 0x1227B;
    m_aStats[10].m_nLabelStrRef = 0xBF;
    m_aStats[11].m_nLabelStrRef = 0xBE;
    m_aStats[12].m_nLabelStrRef = 0xEB;
    m_aStats[13].m_nLabelStrRef = 0x17A;
    m_aStats[14].m_nLabelStrRef = 0xEC;
    m_aStats[15].m_nLabelStrRef = 0xED;
    m_aStats[16].m_nLabelStrRef = 0xB1;
    m_aStats[17].m_nLabelStrRef = 0xB8;
}
