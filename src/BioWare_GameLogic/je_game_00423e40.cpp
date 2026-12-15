// Function: je_game_00423e40
// Address:  0x00423e40 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:17:59.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423e40
/*
 * Notes:
 * CGameAnimationSet::~CGameAnimationSet() is the class destructor for a 0x10C-byte container holding eleven 24-byte CAnimObjectTable member tables (each owning an array of polymorphic animation entry pointers).
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CGameAnimationSet instance (no stack arguments, __thiscall ret 0).
 * - +0x00, +0x18: first two 24-byte CAnimObjectTable members (m_aIdleTable, m_aMovementTable).
 * - +0x30: 4-byte scalar field (m_nStateFlags) separating the first pair from the remaining nine tables.
 * - +0x34, +0x4C, +0x64, +0x7C, +0x94, +0xAC, +0xC4, +0xDC, +0xF4: nine contiguous 24-byte CAnimObjectTable members.
 * 
 * Algorithm & Side Effects:
 * Installs an x86 C++ EH frame with initial trylevel 9, then invokes CAnimObjectTable::~CAnimObjectTable() on each member in reverse declaration order from +0xF4 down to +0x00, decrementing the EH trylevel after each member destruction and setting it to -1 before destroying the final member at +0x00. Each member destructor iterates over its pointer array and invokes the scalar deleting destructor (vtable slot 0) on every non-null entry.
 * 
 * Compiler Codegen:
 * An empty user-defined destructor with eleven non-trivial 24-byte members and a 4-byte gap at +0x30 reproduces MSVC 7.1's exact EH state transitions, stack spill of this at [esp+0x4], and 47-instruction unwind sequence.
 */

class CAnimObjectTable {
public:
    void** m_ppEntries;
    unsigned int m_nBaseCount;
    unsigned int m_nExtraCount;
    unsigned int m_nCapacity;
    unsigned int m_nReserved0;
    unsigned int m_nReserved1;

    ~CAnimObjectTable();
};

class CGameAnimationSet {
public:
    CAnimObjectTable m_aIdleTable;
    CAnimObjectTable m_aMovementTable;
    int m_nStateFlags;
    CAnimObjectTable m_aCombatLightTable;
    CAnimObjectTable m_aCombatHeavyTable;
    CAnimObjectTable m_aDefenseTable;
    CAnimObjectTable m_aReactionTable;
    CAnimObjectTable m_aSpecialMoveTable;
    CAnimObjectTable m_aMagicTable;
    CAnimObjectTable m_aHarmonicTable;
    CAnimObjectTable m_aDialogueTable;
    CAnimObjectTable m_aCutsceneTable;

    ~CGameAnimationSet();
};

CGameAnimationSet::~CGameAnimationSet() {
}
