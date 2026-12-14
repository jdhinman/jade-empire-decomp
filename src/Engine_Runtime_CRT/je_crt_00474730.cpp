// Function: je_crt_00474730
// Address:  0x00474730 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:23:27.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474730
/*
 * Notes:
 * Subsystem & Role: Resource data subobject constructor (`CResSectionTable::CResSectionTable`) embedded at offset `+0xa0` inside a `CRes`-derived resource wrapper (constructed at `0x004a9530`, destroyed via `0x00474770`). Initializes a 0x3c-byte (60-byte) five-section heap-backed resource table to its empty/unloaded state.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, returned in `eax` per MSVC `__thiscall` constructor ABI):
 *   - `+0x00..+0x08`: Three 32-bit header/metadata fields (`m_nVersion`, `m_nEntryCount`, `m_nTotalSize`), zero-initialized.
 *   - `+0x0c..+0x1c`: Five heap-allocated section data pointers (`m_pSection0`..`m_pSection4`), zero-initialized; the sibling destructor (`0x00474770`) frees each of these five pointers via `operator delete`.
 *   - `+0x20`: 32-bit flags/state field (`m_nFlags`), zero-initialized.
 *   - `+0x24..+0x34`: Five signed 32-bit sentinel indices (`m_nIndex0`..`m_nIndex4`), initialized to `-1` (`0xffffffff`).
 *   - `+0x38`: 32-bit loaded/status flag (`m_nLoaded`), zero-initialized.
 * 
 * Algorithm & Codegen:
 * Copies `this` from `ecx` into `eax`, materializes `0` in `ecx` (`xor ecx, ecx`) and `-1` in `edx` (`or edx, 0xffffffff`), then stores all 15 consecutive dwords without branching or stack usage before returning `this` in `eax`. MSVC 7.1 (`/O2`) keeps the two constants live in `ecx` and `edx` across all stores, matching all 19 instructions identically.
 */

#include "je_common.h"

class CResSectionTable {
public:
    uint32_t m_nVersion;
    uint32_t m_nEntryCount;
    uint32_t m_nTotalSize;
    void* m_pSection0;
    void* m_pSection1;
    void* m_pSection2;
    void* m_pSection3;
    void* m_pSection4;
    uint32_t m_nFlags;
    int32_t m_nIndex0;
    int32_t m_nIndex1;
    int32_t m_nIndex2;
    int32_t m_nIndex3;
    int32_t m_nIndex4;
    uint32_t m_nLoaded;

    CResSectionTable();
};

CResSectionTable::CResSectionTable() {
    m_nVersion = 0;
    m_nEntryCount = 0;
    m_nTotalSize = 0;
    m_pSection0 = 0;
    m_pSection1 = 0;
    m_pSection2 = 0;
    m_pSection3 = 0;
    m_pSection4 = 0;
    m_nFlags = 0;
    m_nIndex0 = -1;
    m_nIndex1 = -1;
    m_nIndex2 = -1;
    m_nIndex3 = -1;
    m_nIndex4 = -1;
    m_nLoaded = 0;
}
