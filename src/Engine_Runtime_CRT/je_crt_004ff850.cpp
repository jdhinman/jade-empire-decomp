// Function: je_crt_004ff850
// Address:  0x004ff850 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:44:11.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ff850
/*
 * Notes:
 * CPositionController::SetPosition updates a controller's cached target position (optionally recording a backup position) and forwards the new coordinates to the attached target object via two virtual position setters when unlocked.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CPositionController*` with layout:
 *   - `+0x28`: `Vector3 m_vSavedPosition` (12 bytes)
 *   - `+0x34`: `Vector3 m_vCurrentPosition` (12 bytes)
 *   - `+0x40`: `CCameraTarget* m_pTarget` (virtual `ApplyOrientedPosition` at `+0x110` / slot 68, `SetWorldPosition` at `+0x124` / slot 73)
 *   - `+0x44`: `int m_nOrientationParam`
 *   - `+0x48`: `int m_bHasSavedPosition`
 *   - `+0x4C`: `int m_bPositionLocked`
 * - `vPosition` (stack args 1..3, 12 bytes by value): `Vector3` target world coordinates.
 * - `bSaveBackup` (stack arg 4, 4 bytes): non-zero to store `vPosition` into `m_vSavedPosition`.
 * 
 * Algorithm and Side Effects:
 * 1. If `m_pTarget == 0`, returns `0` immediately.
 * 2. If `bSaveBackup != 0`, copies `m_vSavedPosition = vPosition` and sets `m_bHasSavedPosition = 1`.
 * 3. If `m_bPositionLocked == 0`, updates `m_vCurrentPosition = vPosition`, calls `m_pTarget->SetWorldPosition(vPosition, 1)`, and calls `m_pTarget->ApplyOrientedPosition(vPosition, m_nOrientationParam, 1)`.
 * 4. Returns `1` (TRUE).
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` loads the three 32-bit components of `vPosition` once into `ebp`, `ebx`, and `edi` and reuses those registers across both member vector assignments and the two `sub esp, 0xc; mov edx, esp` by-value `Vector3` argument copies.
 */

#include "je_common.h"

struct CCameraTarget {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void ApplyOrientedPosition(Vector3 vPos, int nParam, int bImmediate); // +0x110 (slot 68)
    virtual void V69(); virtual void V70(); virtual void V71(); virtual void V72();
    virtual void SetWorldPosition(Vector3 vPos, int bImmediate);                  // +0x124 (slot 73)
};

struct CPositionController {
    uint8_t m_pad00[0x28];
    Vector3 m_vSavedPosition;    // +0x28
    Vector3 m_vCurrentPosition;  // +0x34
    CCameraTarget* m_pTarget;    // +0x40
    int m_nOrientationParam;     // +0x44
    int m_bHasSavedPosition;     // +0x48
    int m_bPositionLocked;       // +0x4C

    int SetPosition(Vector3 vPosition, int bSaveBackup);
};

int CPositionController::SetPosition(Vector3 vPosition, int bSaveBackup) {
    if (m_pTarget == 0) {
        return 0;
    }

    if (bSaveBackup != 0) {
        m_vSavedPosition = vPosition;
        m_bHasSavedPosition = 1;
    }

    if (m_bPositionLocked == 0) {
        m_vCurrentPosition = vPosition;
        m_pTarget->SetWorldPosition(vPosition, 1);
        m_pTarget->ApplyOrientedPosition(vPosition, m_nOrientationParam, 1);
    }

    return 1;
}
