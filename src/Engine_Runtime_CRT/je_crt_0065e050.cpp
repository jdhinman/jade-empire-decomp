// Function: je_crt_0065e050
// Address:  0x0065e050 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:19:26.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e050
/*
 * Notes:
 * Subsystem & Role:
 * Default constructor (`CExo2DATable::CExo2DATable`) in `Engine_Runtime_CRT.cpp` (adjacent to `exobase.cpp` and 2DA loader strings `2DAs`, `UseExcel`, `Workbook`, `Worksheet`, `File`) that initializes a 20-byte 2DA descriptor containing an embedded `CExoArrayList` member and sets its mode flag from a global configuration integer (`0x0076c59c`).
 * 
 * Parameters & Struct Layout:
 * Uses standard MSVC `__thiscall` constructor convention (`this` passed in `ECX`, returned in `EAX`, plain `ret`):
 * - `+0x00` (`m_pData`): 4-byte pointer cleared in the constructor body.
 * - `+0x04..+0x0f` (`m_aRows`): embedded 12-byte `CExoArrayList` (`m_pElements` at `+0x04`, `m_nCount` at `+0x08`, `m_nAllocated` at `+0x0c`), default-constructed inline before the body executes.
 * - `+0x10` (`m_bUseBinaryTable`): 4-byte boolean flag set to `(g_nUseExcel2DAFlag == 0)`.
 * 
 * Algorithm & Side Effects:
 * 1. Moves `this` (`ECX`) into `EAX` for the constructor return value and zeroes `ECX`.
 * 2. Inline-constructs `m_aRows`, zeroing `+0x04`, `+0x08`, and `+0x0c`.
 * 3. Clears `EDX`, sets `+0x00` to `0`, compares global `0x0076c59c` against `0`, sets `DL` via `sete dl`, and writes the result to `+0x10`.
 * 4. Returns `this` in `EAX`.
 * 
 * Compiler Codegen Notes:
 * Modeling `+0x04..+0x0f` as an embedded `CExoArrayList` with an inline member-initializer constructor causes MSVC 7.1 `/O2 /Oy` to schedule `xor edx, edx` after the three array-list stores, reproducing all 11 instructions (30 bytes) with zero stack delta.
 */

extern int g_nUseExcel2DAFlag;

struct CExoArrayList {
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;

    CExoArrayList() : m_pElements(0), m_nCount(0), m_nAllocated(0) {}
};

class CExo2DATable {
public:
    void* m_pData;
    CExoArrayList m_aRows;
    int m_bUseBinaryTable;

    CExo2DATable();
};

CExo2DATable::CExo2DATable() {
    m_pData = 0;
    m_bUseBinaryTable = (g_nUseExcel2DAFlag == 0);
}
