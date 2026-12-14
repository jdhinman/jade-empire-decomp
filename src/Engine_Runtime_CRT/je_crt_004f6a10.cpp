// Function: je_crt_004f6a10
// Address:  0x004f6a10 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:37.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6a10
/*
 * Notes:
 * CNWSObjectTracker::AddEntry (0x004f6a10, 19 bytes) forwards an object ID passed by value to the embedded CEntrySet::Insert(const unsigned long&) method at member offset +0x368.
 * 
 * Parameters & Key Fields:
 * - this (CNWSObjectTracker*): Owner object containing embedded CEntrySet m_EntrySet at offset +0x368.
 * - oid (unsigned long): Object ID passed by value; its stack slot address [esp+0x4] is passed by reference to CEntrySet::Insert (0x004064a0).
 * 
 * Algorithm & Side Effects:
 * 1. Computes &oid via lea eax, [esp+0x4], pushes it, adjusts this += 0x368, calls CEntrySet::Insert (0x004064a0), and returns via ret 4.
 * 
 * Compiler & Codegen Notes:
 * - Leaf-like 5-instruction wrapper with zero local stack frame; cannot tail-call because it passes the address of its own stack parameter.
 */

#include "je_common.h"

class CEntrySet {
public:
    void Insert(const unsigned long& oid);
};

class CNWSObjectTracker {
public:
    unsigned char m_pad00[0x368];
    CEntrySet m_EntrySet;

    void AddEntry(unsigned long oid);
};

void CNWSObjectTracker::AddEntry(unsigned long oid) {
    m_EntrySet.Insert(oid);
}
