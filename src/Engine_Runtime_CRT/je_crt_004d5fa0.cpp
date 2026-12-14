// Function: je_crt_004d5fa0
// Address:  0x004d5fa0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:13:02.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d5fa0
/*
 * Notes:
 * CGameStateController::ApplyAndRefresh forwards a single 32-bit parameter to SetStateParam (0x4D8A50) and immediately follows it with a zero-argument RefreshState (0x4D5150) call on the same instance.
 * 
 * Subsystem & Parameters:
 * - Part of the game state / controller subsystem (__thiscall, cleans 4 bytes via ret 0x4).
 * - Takes int nParam ([esp+0x4]); returns void.
 * 
 * Key Call Targets:
 * - 0x4D8A50: SetStateParam(int nParam) (__thiscall, callee-cleans 4 bytes).
 * - 0x4D5150: RefreshState() (__thiscall, zero stack arguments).
 * 
 * Algorithm & Side Effects:
 * - Preserves esi, saves this in esi, pushes nParam, calls SetStateParam, reloads this into ecx, calls RefreshState, restores esi, and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * - Because ApplyAndRefresh cleans 4 bytes (ret 0x4) while RefreshState cleans 0 bytes, MSVC 7.1 (/O2) cannot sibling-tail-call RefreshState and emits the exact 9-instruction call/pop/ret 0x4 sequence.
 */

class CGameStateController {
public:
    void SetStateParam(int nParam);
    void RefreshState();

    void ApplyAndRefresh(int nParam);
};

void CGameStateController::ApplyAndRefresh(int nParam)
{
    SetStateParam(nParam);
    RefreshState();
}
