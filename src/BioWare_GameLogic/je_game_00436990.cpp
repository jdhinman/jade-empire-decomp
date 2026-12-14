// Function: je_game_00436990
// Address:  0x00436990 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:44.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436990
/*
 * Notes:
 * Subsystem & Role:
 * Inventory/collection membership predicate CInventorySet::ContainsItem in BioWare_GameLogic.cpp. Queries the embedded CItemIdList at offset +0x14 via FindIndex (0x00435CC0) and returns 1 if the item is found (index != -1) or 0 otherwise.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CInventorySet* with embedded CItemIdList at +0x14.
 * - nItemId ([esp+0x04]): int item identifier to search for.
 * 
 * Algorithm & Side Effects:
 * 1. Advances ECX by +0x14 and invokes m_itemList.FindIndex(nItemId).
 * 2. Tests the returned index against -1 (0xFFFFFFFF) and converts the inequality flag to 0/1 via xor ecx, ecx; setne cl; mov eax, ecx (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 embedded-member query with setne boolean materialization.
 */

class CItemIdList {
public:
    int FindIndex(int nItemId);
};

class CInventorySet {
public:
    unsigned char m_pad00[0x14];
    CItemIdList m_itemList;

    int ContainsItem(int nItemId);
};

int CInventorySet::ContainsItem(int nItemId) {
    return m_itemList.FindIndex(nItemId) != -1;
}
