// Function: je_game_00680dc0
// Address:  0x00680dc0 (526 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:29.641Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680dc0
/*
 * Notes:
 * Purpose: Tears down and releases three tiers of dynamically allocated pathfinding/grid lookup tables (1D, 2D, and 3D pointer arrays) owned by a PathfindGridTables instance, clears its grid header and state fields, and returns 1 (TRUE) to indicate successful cleanup.
 * 
 * Struct Offsets:
 * - +0x28, +0x2C, +0x30: Three 3D pointer tables (m_p3dTable0..2, T***), freed bottom-up over [0..m_nSize-1]x[0..m_nSize-1], then each row pointer, then the outer pointer arrays, which are nulled.
 * - +0x34, +0x38, +0x3C: Three 2D pointer tables (m_p2dTable0..2, T**), freed per-row over [0..m_nSize-1] with guards on both the outer array and each row pointer, then the outer arrays are deleted and nulled.
 * - +0x40, +0x44, +0x48: Three 1D pointer tables (m_p1dTable0..2, T*), deleted if non-null and nulled.
 * - +0x4C: Pointer to GridHeader (m_pHeader) containing an unsigned 8-bit dimension/count byte at +0x08 (m_nSize). Cleared to NULL after all loops complete.
 * - +0x50, +0x54: Two 32-bit state/metadata fields (m_nField50, m_nField54) zeroed before returning.
 * - +0x58: 32-bit initialized flag (m_bInitialized) cleared to 0 immediately at function entry.
 * 
 * ABI & Codegen Rationale: Non-static member function using implicit MSVC __thiscall (this in ECX, 0 stack args, plain ret). Because the deallocated element types are POD pointers without destructors, delete[] calls operator delete[] (je_crt_006b2306) directly without emitting SEH (/EHsc) unwind frames. MSVC 2003 reserves 4 bytes via push ecx to spill the outer uint8_t loop counter across the nested loop, keeps EDI zeroed across the first and final sections for null checks/stores, hoists i*4 into EBP in the inner loop, and reloads m_pHeader->m_nSize on each iteration due to potential aliasing across external delete[] calls.
 * 
 * Edge Cases: If m_pHeader is NULL, dereferencing m_pHeader->m_nSize will crash, so callers must ensure m_pHeader is valid before invoking cleanup. In the 2D cleanup loop, null checks guard both the outer pointer and each row; in the 3D loop, m_p3dTable0..2 and m_p3dTable0..2[i] are assumed non-null whenever m_nSize > 0, while leaf pointers m_p3dTable*[i][j] and row pointers m_p3dTable*[i] are null-checked before delete[]. When m_nSize == 0, both loops are skipped safely and outer arrays are still freed if non-null.
 */

#include "je_common.h"
#include <stddef.h>

struct GridHeader {
    uint32_t m_pad0;
    uint32_t m_pad4;
    uint8_t m_nSize;
};

struct PathfindGridTables {
    uint8_t m_pad0[0x28];
    int*** m_p3dTable0;
    int*** m_p3dTable1;
    int*** m_p3dTable2;
    int** m_p2dTable0;
    int** m_p2dTable1;
    int** m_p2dTable2;
    int* m_p1dTable0;
    int* m_p1dTable1;
    int* m_p1dTable2;
    GridHeader* m_pHeader;
    int32_t m_nField50;
    int32_t m_nField54;
    int32_t m_bInitialized;

    int32_t sub_00680dc0();
};

int32_t PathfindGridTables::sub_00680dc0() {
    m_bInitialized = 0;

    if (m_p1dTable0) {
        delete[] m_p1dTable0;
        m_p1dTable0 = NULL;
    }
    if (m_p1dTable1) {
        delete[] m_p1dTable1;
        m_p1dTable1 = NULL;
    }
    if (m_p1dTable2) {
        delete[] m_p1dTable2;
        m_p1dTable2 = NULL;
    }

    for (uint8_t i = 0; i < m_pHeader->m_nSize; i++) {
        if (m_p2dTable0 && m_p2dTable0[i]) {
            delete[] m_p2dTable0[i];
        }
        if (m_p2dTable1 && m_p2dTable1[i]) {
            delete[] m_p2dTable1[i];
        }
        if (m_p2dTable2 && m_p2dTable2[i]) {
            delete[] m_p2dTable2[i];
        }
    }

    if (m_p2dTable0) {
        delete[] m_p2dTable0;
        m_p2dTable0 = NULL;
    }
    if (m_p2dTable1) {
        delete[] m_p2dTable1;
        m_p2dTable1 = NULL;
    }
    if (m_p2dTable2) {
        delete[] m_p2dTable2;
        m_p2dTable2 = NULL;
    }

    for (uint8_t i = 0; i < m_pHeader->m_nSize; i++) {
        for (uint8_t j = 0; j < m_pHeader->m_nSize; j++) {
            if (m_p3dTable0[i][j]) {
                delete[] m_p3dTable0[i][j];
            }
            if (m_p3dTable1[i][j]) {
                delete[] m_p3dTable1[i][j];
            }
            if (m_p3dTable2[i][j]) {
                delete[] m_p3dTable2[i][j];
            }
        }
        if (m_p3dTable0[i]) {
            delete[] m_p3dTable0[i];
        }
        if (m_p3dTable1[i]) {
            delete[] m_p3dTable1[i];
        }
        if (m_p3dTable2[i]) {
            delete[] m_p3dTable2[i];
        }
    }

    if (m_p3dTable0) {
        delete[] m_p3dTable0;
        m_p3dTable0 = NULL;
    }
    if (m_p3dTable1) {
        delete[] m_p3dTable1;
        m_p3dTable1 = NULL;
    }
    if (m_p3dTable2) {
        delete[] m_p3dTable2;
        m_p3dTable2 = NULL;
    }

    m_pHeader = NULL;
    m_nField50 = 0;
    m_nField54 = 0;
    return 1;
}
