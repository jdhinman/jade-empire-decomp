// Function: je_crt_00529e30
// Address:  0x00529e30 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:45:22.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529e30
/*
 * Notes:
 * CInventoryContainer::GetTotalItemCount sums the element counts of four parallel 12-byte container/list structures embedded inside a game container object.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the const CInventoryContainer instance.
 * - this+0x08 (m_nCategory0Count): item count of the first embedded 12-byte array/list.
 * - this+0x14 (m_nCategory1Count): item count of the second embedded 12-byte array/list.
 * - this+0x20 (m_nCategory2Count): item count of the third embedded 12-byte array/list.
 * - this+0x2c (m_nCategory3Count): item count of the fourth embedded 12-byte array/list.
 * 
 * Algorithm and side effects:
 * Loads m_nCategory3Count into eax and sequentially adds m_nCategory2Count, m_nCategory1Count, and m_nCategory0Count, returning the total count in eax with no side effects.
 * 
 * Compiler codegen notes:
 * Summing the four fields in descending offset order (+0x2c, +0x20, +0x14, +0x08) reproduces MSVC 7.1's exact 5-instruction sequence (13 bytes, zero stack frame).
 */

struct CInventoryContainer {
    unsigned char m_pad00[0x08];
    int m_nCategory0Count;
    unsigned char m_pad0c[0x08];
    int m_nCategory1Count;
    unsigned char m_pad18[0x08];
    int m_nCategory2Count;
    unsigned char m_pad24[0x08];
    int m_nCategory3Count;

    int GetTotalItemCount() const;
};

int CInventoryContainer::GetTotalItemCount() const {
    return m_nCategory3Count + m_nCategory2Count + m_nCategory1Count + m_nCategory0Count;
}
