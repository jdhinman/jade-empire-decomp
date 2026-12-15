// Function: je_game_00408c20
// Address:  0x00408c20 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:11:27.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408c20
/*
 * Notes:
 * CGameDialogController::SetPendingEvent (BioWare_GameLogic.cpp, 59 bytes, __thiscall, ret 0xc) queues a pending event on a game-logic controller by recording the event type, copying two 12-byte engine string parameters into member fields, and raising the pending-event flag.
 * 
 * Parameters (stack, callee-cleaned via `ret 0xc`):
 * - `this` (ECX): `CGameDialogController*` instance.
 * - `nEventType` (`[esp+0x4]`): `int` event/action identifier stored at `this+0x878`.
 * - `sPrimary` (`[esp+0x8]`): `const CGameString&` copied into `this+0x860`.
 * - `sSecondary` (`[esp+0xc]`): `const CGameString&` copied into `this+0x86c`.
 * 
 * Struct Layout & Callee Details:
 * - `+0x860`: `m_sPrimary` (`CGameString`, 12 bytes: `char* m_sString`, `uint32_t m_nBufferLength`, `uint32_t m_nStringLength`).
 * - `+0x86c`: `m_sSecondary` (`CGameString`, 12 bytes).
 * - `+0x878`: `m_nEventType` (`int`).
 * - `+0x880`: `m_bHasPendingEvent` (`int`, set to `1`).
 * - Both string assignments invoke `CGameString::operator=(const CGameString&)` (VA 0x00653700), which guards against self-assignment (`cmp esi, ebp`) and computes the source string length before reallocating/copying.
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 `/O2` loads `nEventType` into `eax` before `push esi`, overlaps the `m_nEventType` store with preparing the first `operator=` call (`lea ecx, [esi+0x860]`), performs the second `operator=` call on `[esi+0x86c]`, sets `[esi+0x880] = 1`, and cleans 12 bytes of stack arguments (`ret 0xc`), matching all 15 instructions and 59 bytes with stack_delta 0.
 */

class CGameString {
public:
    CGameString& operator=(const CGameString& rOther);

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class CGameDialogController {
public:
    void SetPendingEvent(int nEventType, const CGameString& sPrimary, const CGameString& sSecondary);

    unsigned char m_padController[0x860];
    CGameString m_sPrimary;
    CGameString m_sSecondary;
    int m_nEventType;
    int m_nReserved;
    int m_bHasPendingEvent;
};

void CGameDialogController::SetPendingEvent(int nEventType, const CGameString& sPrimary, const CGameString& sSecondary) {
    m_nEventType = nEventType;
    m_sPrimary = sPrimary;
    m_sSecondary = sSecondary;
    m_bHasPendingEvent = 1;
}
