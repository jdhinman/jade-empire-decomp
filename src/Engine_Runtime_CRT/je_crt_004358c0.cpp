// Function: je_crt_004358c0
// Address:  0x004358c0 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:48:18.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004358c0
/*
 * Notes:
 * ### Overview
 * `sub_004358c0` (`CManager::CManager`) is the constructor for a non-polymorphic engine manager object (called from `sub_00409670` and `sub_0040ac40`). It initializes two embedded members and allocates four heap-owned subsystem objects under full C++ exception handling.
 * 
 * ### Struct Layout & Owned Subsystems
 * - `0x00`: `m_n00` (zeroed).
 * - `0x04`: `m_n04` (zeroed).
 * - `0x08`: `m_p08` — `new CSub9C(this)` (`0x9C` bytes, UI subsystem constructed by `sub_0044a940`, EH `trylevel 2`).
 * - `0x0C`: `m_p0C` — `new CSub8C(this)` (`0x8C` bytes, AI subsystem constructed by `sub_0044b940`, EH `trylevel 3`).
 * - `0x10`: `m_p10` — `new CSub6E0(this)` (`0x6E0` bytes, game subsystem constructed by `sub_00445950`, EH `trylevel 4`).
 * - `0x14`: `m_p14` — `new CSub0C()` (`0x0C` bytes, constructed by `sub_004353f0`, EH `trylevel 5`).
 * - `0x18..0x23`: `m_18` (`sub_00653480`, non-trivial destructor, EH `trylevel 0`).
 * - `0x24`, `0x2C`: `m_n24`, `m_n2C` (zeroed).
 * - `0x30..0x3B`: `m_30` (3-dword array/list container, inline-zeroed with non-trivial destructor at `trylevel 1`, then initialized via `sub_00435610`).
 * 
 * ### Modding Notes
 * - The manager passes `this` to the first three subsystems (`m_p08`, `m_p0C`, `m_p10`) as back-pointers, making this object the central hub for cross-subsystem lookups in this module.
 */

#include "je_common.h"

class CManager;

struct CSub9C {
    uint8_t m_data[0x9c];
    CSub9C(CManager* pOwner);
};

struct CSub8C {
    uint8_t m_data[0x8c];
    CSub8C(CManager* pOwner);
};

struct CSub6E0 {
    uint8_t m_data[0x6e0];
    CSub6E0(CManager* pOwner);
};

struct CSub0C {
    uint8_t m_data[0x0c];
    CSub0C();
};

struct CMem18 {
    uint8_t m_data[0x0c];
    CMem18();
    ~CMem18();
};

struct CList30 {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    CList30() : m_pData(0), m_nNum(0), m_nAlloc(0) {}
    ~CList30();
    void Init();
};

class CManager {
public:
    int32_t m_n00;
    int32_t m_n04;
    CSub9C* m_p08;
    CSub8C* m_p0C;
    CSub6E0* m_p10;
    CSub0C* m_p14;
    CMem18 m_18;
    int32_t m_n24;
    int32_t m_n28;
    int32_t m_n2C;
    CList30 m_30;

    CManager();
};

CManager::CManager() {
    m_n2C = 0;
    m_n04 = 0;
    m_n00 = 0;
    m_p08 = new CSub9C(this);
    m_p0C = new CSub8C(this);
    m_p10 = new CSub6E0(this);
    m_p14 = new CSub0C();
    m_n24 = 0;
    m_30.Init();
}
