// Function: je_game_00436910
// Address:  0x00436910 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:45:01.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436910
/*
 * Notes:
 * Role & Subsystem:
 * Bounds-checked indexed record accessor (CGameRecordOwner::GetRecordAt) in the BioWare Aurora game logic subsystem (BioWare_GameLogic.cpp). Retrieves a pointer to the nIndex-th 188-byte (0xbc) SGameRecordItem entry from an array embedded at offset +0x4c inside the owner's container sub-object (pointed to at +0x0c).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGameRecordOwner instance.
 *   - Offset +0x0c (m_pContainer): Pointer to CGameRecordContainer.
 *   - CGameRecordContainer + 0x4c (m_aRecords): Dynamic array header with SGameRecordItem* m_pElements at +0x00 and unsigned int m_nCount at +0x04.
 * - nIndex ([esp+0x4]): Unsigned 32-bit zero-based record index.
 * - SGameRecordItem: 188-byte (0xbc = 47 * 4) record structure.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor with no side effects. Dereferences m_pContainer and checks nIndex < m_aRecords.m_nCount (unsigned comparison). If in bounds, returns &m_aRecords.m_pElements[nIndex] in EAX; otherwise returns NULL (0).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) advances the container pointer by 0x4c once, checks bounds via cmp ecx,[eax+0x4] / jae null_ret, and strength-reduces the 188-byte element stride into lea edx,[ecx+ecx*2] (3x), shl edx,4 (48x), sub edx,ecx (47x), and lea eax,[eax+edx*4] (188x) before ret 0x4.
 */

struct SGameRecordItem {
    unsigned char m_data[188];
};

struct SGameRecordArray {
    SGameRecordItem* m_pElements;
    unsigned int m_nCount;
};

struct CGameRecordContainer {
    unsigned char m_pad00[0x4c];
    SGameRecordArray m_aRecords;
};

class CGameRecordOwner {
public:
    unsigned char m_pad00[0x0c];
    CGameRecordContainer* m_pContainer;

    SGameRecordItem* GetRecordAt(unsigned int nIndex);
};

SGameRecordItem* CGameRecordOwner::GetRecordAt(unsigned int nIndex) {
    SGameRecordArray* pArray = &m_pContainer->m_aRecords;
    if (nIndex < pArray->m_nCount) {
        return &pArray->m_pElements[nIndex];
    }
    return 0;
}
