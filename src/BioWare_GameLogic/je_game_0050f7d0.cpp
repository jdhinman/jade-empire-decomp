// Function: je_game_0050f7d0
// Address:  0x0050f7d0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:22.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f7d0
/*
 * Notes:
 * Purpose: Recursive non-virtual destructor for a binary tree node in BioWare_GameLogic.cpp (sub_0050f7d0, VA 0x0050f7d0, 141 bytes). It destroys and frees both child subtrees and then destroys an embedded fixed-size array of six 12-byte container members (matching the BioWare Aurora/Odyssey CExoArrayList layout of element pointer, count, and capacity).
 * 
 * Struct offsets:
 * - +0x00..+0x2F (0x30 bytes): node header/spatial fields not accessed during destruction.
 * - +0x30 (sub_0050f7d0* m_pChildA): first child node pointer; deleted and reset to NULL if non-null.
 * - +0x34 (sub_0050f7d0* m_pChildB): second child node pointer; deleted and reset to NULL if non-null.
 * - +0x38..+0x67 (0x30 bytes): additional node fields not accessed during destruction.
 * - +0x68..+0xAF (CExoArrayList12 m_aLists[6], 6 * 0x0C = 0x48 bytes): six 12-byte elements with an out-of-line non-trivial destructor, torn down automatically in reverse order via CRT eh vector destructor iterator (je_crt_006b2816).
 * 
 * ABI and codegen rationale: As a non-static C++ destructor, this function uses MSVC __thiscall (this passed in ECX, preserved in ESI, and spilled to [esp+0x8] for unwind). Under /EHsc, having the non-trivially destructible member array m_aLists causes MSVC .NET 2003 to emit a standard fs:0x0 SEH frame with EH state 0 in the destructor body and state -1 right before calling eh vector destructor iterator. Placing both delete and pointer nulling inside if (ptr != 0) lets /O2 elide delete's redundant null check, emit direct recursive call sub_0050f7d0 + operator delete (je_crt_006b2306), and skip the zero-store when already NULL.
 * 
 * Edge cases: Leaf nodes with NULL child pointers safely skip straight to destroying m_aLists[6]. Because child teardown uses direct recursion, custom or modded trees must remain acyclic and reasonably balanced to avoid stack overflow. Zeroing each child pointer immediately after delete prevents stale pointers during exception unwinding or partial teardown.
 */

#include "je_common.h"

struct CExoArrayList12 {
    void* m_pElement;
    int32_t m_nNum;
    int32_t m_nArraySize;
    ~CExoArrayList12();
};

struct sub_0050f7d0 {
    uint8_t m_pad0[0x30];
    sub_0050f7d0* m_pChildA;
    sub_0050f7d0* m_pChildB;
    uint8_t m_pad1[0x30];
    CExoArrayList12 m_aLists[6];

    ~sub_0050f7d0();
};

sub_0050f7d0::~sub_0050f7d0() {
    if (m_pChildA != 0) {
        delete m_pChildA;
        m_pChildA = 0;
    }
    if (m_pChildB != 0) {
        delete m_pChildB;
        m_pChildB = 0;
    }
}
