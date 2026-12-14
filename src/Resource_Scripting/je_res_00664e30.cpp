// Function: je_res_00664e30
// Address:  0x00664e30 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:13:22.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664e30
/*
 * Notes:
 * CResDataStream::InitializeReadView lazily binds the active data buffer pointer and byte length of a resource stream object from its backing resource payload and marks the stream initialized.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CResDataStream*`, passed in ECX): BioWare Aurora resource stream/reader in `Resource_Scripting.cpp`.
 * - `this + 0x10` (`void* m_pData`): backing resource data pointer; must be non-null for initialization to succeed.
 * - `this + 0x18` (`uint32_t m_nSize`): backing resource payload size in bytes.
 * - `this + 0x28` (`int m_bInitialized`): nonzero once the active view has been bound.
 * - `this + 0x2C` (`uint32_t m_nActiveSize`): active read-view byte length copied from `m_nSize`.
 * - `this + 0x30` (`void* m_pActiveData`): active read-view buffer pointer copied from `m_pData`.
 * 
 * Algorithm and side effects:
 * 1. Loads `m_pData` (`[ecx + 0x10]`) into `eax`; if null, returns `0` immediately using the already-zeroed `eax`.
 * 2. Checks `m_bInitialized` (`[ecx + 0x28]`); if already nonzero, returns `1` without overwriting the active read-view fields.
 * 3. Copies `m_nSize` (`[ecx + 0x18]`) into `m_nActiveSize` (`[ecx + 0x2C]`), copies `m_pData` into `m_pActiveData` (`[ecx + 0x30]`), sets `m_bInitialized = 1`, and returns `1`.
 * 
 * Edge cases and invariants:
 * - Idempotent after first successful initialization: subsequent calls preserve any advances to `m_pActiveData` / `m_nActiveSize` and return `1`.
 * - Safely fails with `0` when no backing data buffer is loaded (`m_pData == nullptr`).
 * 
 * Compiler codegen details:
 * - Writing `m_nActiveSize = m_nSize;` before `m_pActiveData = m_pData;` keeps `m_pData` live in `eax`, forcing MSVC 7.1 `/O2` to load `m_nSize` into `edx`, interleave `mov [ecx+0x30], eax` and `mov eax, 1`, then store `[ecx+0x2C]` and `[ecx+0x28]` (38 bytes, 14 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CResDataStream {
public:
    uint8_t m_pad000[0x10];
    void* m_pData;
    uint32_t m_nReserved;
    uint32_t m_nSize;
    uint8_t m_pad01C[0x0C];
    int m_bInitialized;
    uint32_t m_nActiveSize;
    void* m_pActiveData;

    int InitializeReadView();
};

int CResDataStream::InitializeReadView() {
    if (m_pData == 0) {
        return 0;
    }
    if (m_bInitialized != 0) {
        return 1;
    }
    m_nActiveSize = m_nSize;
    m_pActiveData = m_pData;
    m_bInitialized = 1;
    return 1;
}
