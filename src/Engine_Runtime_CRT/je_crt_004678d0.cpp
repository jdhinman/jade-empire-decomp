// Function: je_crt_004678d0
// Address:  0x004678d0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:14:09.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004678d0
/*
 * Notes:
 * CSWArea::ClearAreaData() resets key runtime state fields of a game area instance in Engine_Runtime_CRT.cpp (part of the CSWArea lifecycle, invoked during area teardown/reset).
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the `CSWArea` instance.
 * - `m_pWalkmesh` (`this + 0x34`): pointer to the area's `CAurWalkmesh` collision/height-query object, cleared to NULL.
 * - `m_cAreaResRef` (`this + 0x16C`): 16-byte `CResRef` storing the area's resource reference, cleared via `operator=(const char*)` with `""`.
 * - `m_nStateFlags` (`this + 0x19C`): 32-bit area state/flag field, cleared to 0.
 * - `m_nLoadState` (`this + 0x1B0`): 32-bit area load-state field, cleared to 0.
 * 
 * Algorithm and side effects:
 * Nulls `m_pWalkmesh` and `m_nStateFlags`, assigns the empty string `""` to `m_cAreaResRef` (which zero-fills all 16 bytes of the resource reference via `CResRef::operator=(const char*)`), and zeroes `m_nLoadState`. Does not free `m_pWalkmesh` directly (ownership/release occurs prior to this reset).
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy /GS), `CResRef::operator=(const char*)` returns a 16-byte `CResRef` by value, so the compiler reserves a 16-byte hidden return-value temporary (`sub esp, 0x10`) and passes its address as the hidden first argument before `""`. Because the 16-byte temporary is not a local `char` array of length >= 5 that triggers `/GS` 1.0 protection, no security cookie is emitted. `this` is preserved in ESI across the call, with the two zero stores to `0x34` and `0x19C` scheduled immediately before the call and `0x1B0` zeroed right after.
 */

#include "je_common.h"

class CAurWalkmesh;

struct CAurResRef {
    uint32_t m_nData[4];
    CAurResRef operator=(const char* sName);
};

class CSWArea {
public:
    uint8_t m_pad00[0x34];
    CAurWalkmesh* m_pWalkmesh;
    uint8_t m_pad38[0x134];
    CAurResRef m_cAreaResRef;
    uint8_t m_pad17c[0x20];
    int m_nStateFlags;
    uint8_t m_pad1a0[0x10];
    int m_nLoadState;

    void ClearAreaData();
};

void CSWArea::ClearAreaData() {
    m_pWalkmesh = 0;
    m_nStateFlags = 0;
    m_cAreaResRef = "";
    m_nLoadState = 0;
}
