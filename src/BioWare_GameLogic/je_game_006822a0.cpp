// Function: je_game_006822a0
// Address:  0x006822a0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:06:23.891Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006822a0
/*
 * Notes:
 * CGameSubSystem::ProcessEntry(int nIndex) (BioWare_GameLogic.cpp, __thiscall, 11 bytes) is a thin forwarding wrapper that delegates directly to the embedded CEntryTable member (`m_table`) located at byte offset +0x448 inside CGameSubSystem.
 * 
 * Parameters & Layout:
 * - `this` (`CGameSubSystem*`, passed in `ecx`): parent subsystem object embedding `CEntryTable m_table` at offset +0x448.
 * - `nIndex` (`int`, stack argument `[esp+4]`): zero-based table entry index forwarded unchanged to `CEntryTable::ProcessEntry`.
 * 
 * Behavior & Downstream Target:
 * The target method `CEntryTable::ProcessEntry` (at 0x00690f10) scales `nIndex` by 0x84 bytes (132-byte entry stride via `(nIndex * 33) * 4`), indexes into the entry buffer stored at `m_table + 0x20974`, reads the entry state/type discriminator at `+0x44`, and dispatches through a 14-case jump table (`0..13`). All state mutations and return values are handled by the callee.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, because the forwarding call is in tail position with identical `__thiscall` stack arguments (`int nIndex`), the compiler adjusts `ecx` in place (`add ecx, 0x448`) and emits a direct sibling tail jump (`jmp CEntryTable::ProcessEntry`), avoiding any stack frame or prologue/epilogue overhead.
 */

class CEntryTable {
public:
    int ProcessEntry(int nIndex);
};

class CGameSubSystem {
public:
    unsigned char m_pad00[0x448];
    CEntryTable m_table;

    int ProcessEntry(int nIndex);
};

int CGameSubSystem::ProcessEntry(int nIndex) {
    return m_table.ProcessEntry(nIndex);
}
