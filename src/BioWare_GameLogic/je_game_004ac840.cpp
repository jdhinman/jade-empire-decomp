// Function: je_game_004ac840
// Address:  0x004ac840 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:13.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ac840
/*
 * Notes:
 * Purpose: Class destructor (sub_004ac840) in BioWare_GameLogic.cpp that tears down two fixed-size arrays of heap-allocated polymorphic objects. Struct layout: +0x00 vftable pointer (4 bytes, reset at entry via mov [ebx], <addr>), +0x04 unknown 4-byte field (m_unk04), +0x08 first pointer array of 5 elements (20 bytes, +0x08..+0x1b), +0x1c second pointer array of 7 elements (28 bytes, +0x1c..+0x37). ABI and codegen: Uses __thiscall (this in ECX, preserved in EBX, plain ret). Each loop iterates with pointer stride +4 in ESI and reverse counter in EDI (5 then 7) using Pentium 4 /G7 tuning (sub edi, 1 instead of dec edi) and invokes slot 0 of the element vtable (scalar deleting destructor with flag 1) only when the slot pointer is non-null. Edge cases: Null entries are safely skipped without dereferencing a vptr or writing zero, while non-null entries are deleted and immediately cleared to NULL inside the branch.
 */

#include "je_common.h"

class Item {
public:
    virtual ~Item();
};

class sub_004ac840 {
public:
    uint32_t m_unk04;
    Item* m_arr1[5];
    Item* m_arr2[7];
    virtual ~sub_004ac840();
};

sub_004ac840::~sub_004ac840() {
    for (int i = 0; i < 5; ++i) {
        if (m_arr1[i] != 0) {
            delete m_arr1[i];
            m_arr1[i] = 0;
        }
    }
    for (int i = 0; i < 7; ++i) {
        if (m_arr2[i] != 0) {
            delete m_arr2[i];
            m_arr2[i] = 0;
        }
    }
}
