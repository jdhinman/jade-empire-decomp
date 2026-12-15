// Function: je_crt_00440a50
// Address:  0x00440a50 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:54:53.684Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440a50
/*
 * Notes:
 * Subsystem / Role:
 * Current action/entry ID query (`CActionQueueController::GetCurrentEntryId`) in `Engine_Runtime_CRT.cpp`. Returns the identifier of the active entry from an embedded fixed-capacity queue buffer when either pending entries exist or the controller is both active and ready; otherwise returns `-1`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`, 0 stack args): pointer to `CActionQueueController`:
 *   - `+0x04`: `int m_bQueueReady` — secondary readiness flag checked when pending count <= 0.
 *   - `+0x0c`: `int m_bQueueActive` — primary active flag checked when pending count <= 0.
 *   - `+0x14`: `CActionQueueBuffer m_queueBuffer` — embedded queue object:
 *     - `+0x000..+0x2bf` (`this + 0x14`): `CActionQueueEntry m_aEntries[11]`, each 64 bytes (`0x40`) with `int m_nEntryId` at `+0x00`.
 *     - `+0x2c4` (`this + 0x2d8`): `int m_nCurrentIndex` — index into `m_aEntries`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = -1`.
 * 2. Calls `m_queueBuffer.GetPendingCount()`.
 * 3. If `GetPendingCount() > 0`, or if both `m_bQueueActive != 0` and `m_bQueueReady != 0`, reads `m_queueBuffer.GetCurrentId()` (`m_aEntries[m_nCurrentIndex].m_nEntryId`) into `nResult`.
 * 4. Returns `nResult` in `EAX` with no state modifications.
 * 
 * Edge Cases & Codegen Notes:
 * - Returns `-1` when the queue has no pending entries and either `m_bQueueActive` or `m_bQueueReady` is zero.
 * - Inlining `CActionQueueBuffer::GetCurrentId()` causes MSVC 7.1 `/O2` to keep `&m_queueBuffer` in `EDI` across `GetPendingCount()`, initialize `EBX = -1` (`or ebx, -1`), index `m_aEntries` via `shl eax, 6; mov eax, [eax+edi]`, and emit duplicated epilogues for both return paths.
 */

struct CActionQueueEntry {
    int m_nEntryId;
    unsigned char m_pad04[60];
};

class CActionQueueBuffer {
public:
    CActionQueueEntry m_aEntries[11];
    int m_nReserved2C0;
    int m_nCurrentIndex;

    int GetPendingCount();
    int GetCurrentId() {
        return m_aEntries[m_nCurrentIndex].m_nEntryId;
    }
};

class CActionQueueController {
public:
    unsigned char m_pad00[4];
    int m_bQueueReady;
    int m_nReserved08;
    int m_bQueueActive;
    int m_nReserved10;
    CActionQueueBuffer m_queueBuffer;

    int GetCurrentEntryId();
};

int CActionQueueController::GetCurrentEntryId() {
    int nResult = -1;
    if (m_queueBuffer.GetPendingCount() > 0 || (m_bQueueActive && m_bQueueReady)) {
        nResult = m_queueBuffer.GetCurrentId();
    }
    return nResult;
}
