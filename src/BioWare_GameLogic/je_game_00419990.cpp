// Function: je_game_00419990
// Address:  0x00419990 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:05:38.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419990
/*
 * Notes:
 * CStatusTracker::AddStatusBit activates a status bitmask on an owned creature, replacing any prior instance of that bit, updating the faction leader's aggregate status counter when the owner is the faction leader, and incrementing the active status count.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CStatusTracker*` with layout:
 *   - `+0x1F0`: `uint32_t m_nActiveCount`
 *   - `+0x1F4`: `uint32_t m_nActiveMask`
 *   - `+0x1F8`: `CCreatureObject* m_pOwner`
 * - `nBitMask` (stack arg 1): 32-bit status flag bitmask to activate.
 * - `CCreatureObject`: exposes virtual `GetFaction()` at vtable `+0x7C` (slot 31) and stores `uint32_t m_nObjectID` at `+0x08`.
 * - `CFactionInfo`: stores `uint32_t m_nLeaderID` at `+0x78` and `uint32_t m_nStatusCount` at `+0x90`.
 * 
 * Algorithm and Side Effects:
 * 1. Returns immediately if `m_pOwner == 0`.
 * 2. If `(m_nActiveMask & nBitMask) != 0`, invokes `ClearStatusBit(nBitMask)` before re-adding it.
 * 3. Queries `m_pOwner->GetLeaderID()` (returns `GetFaction()->m_nLeaderID` if `GetFaction() != 0`, else `0xFFFFFFFF`). If it matches `m_pOwner->m_nObjectID`:
 *    - If `GetFaction()->m_nStatusCount > 0` (unsigned comparison), increments it via `AddStatusCount(1)`.
 *    - Otherwise initializes `GetFaction()->m_nStatusCount = 1`.
 * 4. Sets `m_nActiveMask |= nBitMask` and increments `m_nActiveCount`.
 * 
 * Compiler Notes:
 * Updating `m_nStatusCount` via inline `AddStatusCount(1)` avoids a split `add eax, 0x90` address calculation, emitting a direct `add DWORD PTR [eax+0x90], edi` (with `edi = 1` cached across both counter updates) and duplicating the shared epilogue.
 */

#include "je_common.h"

struct CFactionInfo {
    uint8_t m_pad00[0x78];
    uint32_t m_nLeaderID;     // +0x78
    uint8_t m_pad7C[0x14];
    uint32_t m_nStatusCount;  // +0x90
    void AddStatusCount(uint32_t nDelta) { m_nStatusCount += nDelta; }
};

struct CCreatureObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CFactionInfo* GetFaction(); // +0x7C (slot 31)

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectID;     // +0x08

    uint32_t GetLeaderID() {
        if (GetFaction() != 0) {
            return GetFaction()->m_nLeaderID;
        }
        return 0xFFFFFFFF;
    }
};

struct CStatusTracker {
    uint8_t m_pad00[0x1F0];
    uint32_t m_nActiveCount;  // +0x1F0
    uint32_t m_nActiveMask;   // +0x1F4
    CCreatureObject* m_pOwner;// +0x1F8

    void ClearStatusBit(uint32_t nBitMask);
    void AddStatusBit(uint32_t nBitMask);
};

void CStatusTracker::AddStatusBit(uint32_t nBitMask) {
    if (m_pOwner == 0) {
        return;
    }

    if (m_nActiveMask & nBitMask) {
        ClearStatusBit(nBitMask);
    }

    if (m_pOwner->GetLeaderID() == m_pOwner->m_nObjectID) {
        if (m_pOwner->GetFaction()->m_nStatusCount > 0) {
            m_pOwner->GetFaction()->AddStatusCount(1);
        } else {
            m_pOwner->GetFaction()->m_nStatusCount = 1;
        }
    }

    m_nActiveMask |= nBitMask;
    m_nActiveCount++;
}
