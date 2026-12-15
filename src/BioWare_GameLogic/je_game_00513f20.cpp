// Function: je_game_00513f20
// Address:  0x00513f20 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:10:53.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513f20
/*
 * Notes:
 * Configures a 32-bit context parameter on a game-logic controller instance and registers that instance as the globally active context.
 * 
 * Role and subsystem: Part of the BioWare Aurora/Odyssey gameplay logic layer (BioWare_GameLogic.cpp). Used to bind a controller or state-handler object as the current singleton/active context while recording an associated parameter or handle in its member state.
 * 
 * Parameters and struct layout: Standard __thiscall member function receiving implicit this in ECX and a single 32-bit parameter nParam at [esp+0x4], returning void with callee cleanup (ret 0x4). Writes nParam into m_nContextParam at offset 0x14 of this and publishes this into the global pointer g_pActiveGameContext (VA 0x0076cb08).
 * 
 * Algorithm and side effects: Performs two unconditional stores in sequence: m_nContextParam = nParam followed by g_pActiveGameContext = this. Overwrites any previously active global context pointer without invoking cleanup or reference counting on the prior instance.
 * 
 * Compiler codegen: Under MSVC 7.1 /O2 /Oy, compiles to a 16-byte leaf function (4 instructions: mov eax,[esp+4]; mov [ecx+0x14],eax; mov ds:[g_pActiveGameContext],ecx; ret 4) with zero stack frame overhead and no register spills.
 */

class CGameContextController {
public:
    unsigned char m_pad00[0x14];
    uint32_t m_nContextParam;

    void ActivateWithParam(uint32_t nParam);
};

extern CGameContextController* g_pActiveGameContext;

void CGameContextController::ActivateWithParam(uint32_t nParam) {
    m_nContextParam = nParam;
    g_pActiveGameContext = this;
}
