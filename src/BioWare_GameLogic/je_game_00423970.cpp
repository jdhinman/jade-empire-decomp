// Function: je_game_00423970
// Address:  0x00423970 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:57:21.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423970
/*
 * Notes:
 * Subsystem & Role:
 * CGameStateTable::WriteFieldIfChanged() is a conditional serialization/update wrapper in BioWare_GameLogic.cpp. It avoids redundant writes when a candidate field value already matches its default value, returning success (1) immediately and otherwise delegating to the 3-argument WriteField() method on the same object.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 4 32-bit stack arguments, callee cleans 16 bytes via ret 0x10, integer status returned in EAX).
 * - Parameters:
 *   - nKey ([esp+0x4]): field/tag identifier.
 *   - nValue ([esp+0x8]): value to write.
 *   - nFlags ([esp+0xc]): write flags/metadata.
 *   - nDefaultValue ([esp+0x10]): baseline/default value to compare against nValue.
 * 
 * Algorithm & Side Effects:
 * Compares nValue against nDefaultValue. If they are equal, returns 1 without modifying object state. Otherwise forwards (nKey, nValue, nFlags) to this->WriteField(...) and returns its integer status code in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) loads nValue into EAX, compares directly with [esp+0x10], takes an inline early return (mov eax, 1; ret 0x10) on equality, and on inequality pushes nFlags (via EDX), nValue (EAX), and nKey (reloaded into EAX from the adjusted [esp+0xc]), leaving ECX (this) untouched across the entire function before calling WriteField and returning via ret 0x10.
 */

class CGameStateTable {
public:
    int WriteFieldIfChanged(int nKey, int nValue, int nFlags, int nDefaultValue);
    int WriteField(int nKey, int nValue, int nFlags);
};

int CGameStateTable::WriteFieldIfChanged(int nKey, int nValue, int nFlags, int nDefaultValue) {
    if (nValue == nDefaultValue) {
        return 1;
    }
    return WriteField(nKey, nValue, nFlags);
}
