// Function: je_game_0045fb70
// Address:  0x0045fb70 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:58:44.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045fb70
/*
 * Notes:
 * CNWSObjectRegistry::CNWSObjectRegistry (0x0045FB70, 310 bytes, BioWare_GameLogic.cpp) is the default constructor for the game object registry container, zero-initializing eleven embedded CExoIndexedTable sub-objects and resetting the registry ID counter.
 * 
 * Parameters & Key Offsets:
 * - this (CNWSObjectRegistry*, ecx -> eax, returned in eax per MSVC constructor ABI):
 *   - +0x0000 m_table0 (CExoIndexedTable, 0x18 bytes): contains CExoArrayListRaw (+0x00 m_pElements, +0x04 m_nLength, +0x08 m_nCapacity) and three int32_t counters (+0x0C, +0x10, +0x14).
 *   - +0x0018 m_table1 (CExoIndexedTable, 0x18 bytes).
 *   - +0x0030 m_nNextId (int32_t): zeroed last in the constructor body after all member sub-object constructors finish.
 *   - +0x0034 .. +0x010B m_table2 .. m_table10 (nine additional 0x18-byte CExoIndexedTable members).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs each of the eleven CExoIndexedTable members in declaration order: each CExoArrayListRaw constructor sets m_nLength = 0 (+0x04), m_nCapacity = 0 (+0x08), and m_pElements = 0 (+0x00), followed by zeroing the three trailing int32_t fields (+0x0C, +0x10, +0x14).
 * 2. In the constructor body, sets m_nNextId (+0x30) = 0 and returns this.
 * 
 * Codegen Details:
 * - MSVC 7.1 inlines all eleven nested CExoArrayListRaw and CExoIndexedTable constructors into straight-line mov [eax+off], ecx zero stores (using xor ecx, ecx once), emitting zero branches and zero calls across 70 instructions.
 */

typedef signed int int32_t;

struct CExoArrayListRaw {
    void* m_pElements;
    int32_t m_nLength;
    int32_t m_nCapacity;

    CExoArrayListRaw() {
        m_nLength = 0;
        m_nCapacity = 0;
        m_pElements = 0;
    }
};

struct CExoIndexedTable {
    CExoArrayListRaw m_aEntries;
    int32_t m_nField0C;
    int32_t m_nField10;
    int32_t m_nField14;

    CExoIndexedTable() {
        m_nField0C = 0;
        m_nField10 = 0;
        m_nField14 = 0;
    }
};

class CNWSObjectRegistry {
public:
    CExoIndexedTable m_table0;
    CExoIndexedTable m_table1;
    int32_t m_nNextId;
    CExoIndexedTable m_table2;
    CExoIndexedTable m_table3;
    CExoIndexedTable m_table4;
    CExoIndexedTable m_table5;
    CExoIndexedTable m_table6;
    CExoIndexedTable m_table7;
    CExoIndexedTable m_table8;
    CExoIndexedTable m_table9;
    CExoIndexedTable m_table10;

    CNWSObjectRegistry();
};

CNWSObjectRegistry::CNWSObjectRegistry() {
    m_nNextId = 0;
}
