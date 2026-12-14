// Function: je_game_00685cd0
// Address:  0x00685cd0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:15.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685cd0
/*
 * Notes:
 * DispatchSiegeSAMCallback (BioWare_GameLogic.cpp, VA 0x00685cd0, 32 bytes) is a 3-argument cdecl visitor/event callback that checks whether the target entity's resource reference at offset +0x14 matches `"C_SiegeSAM_"` and, if so, tail-calls its virtual handler at vtable offset +0x20.
 * 
 * Role & Subsystem:
 * Belongs to the Jade Empire minigame / shooter logic (`BioWare_GameLogic.cpp`), specifically handling `"C_SiegeSAM_"` (Siege SAM turret/launcher) entities during scene or collision/traversal callbacks.
 * 
 * Parameters & Key Offsets:
 * - `pContext` (`[esp+0x4]`, unused): first callback context argument.
 * - `pUnused` (`[esp+0x8]`, unused): second callback argument.
 * - `pEntity` (`[esp+0xc]`, loaded into `esi` from `[esp+0x10]` after `push esi`): pointer to the `CSiegeMinigameEntity` instance.
 * - `+0x00`: vtable pointer; slot 8 (`+0x20`) is the zero-argument virtual method `OnSiegeSAMTriggered()`.
 * - `+0x14` (`m_resRef`): embedded `CResRef` identifier queried via `CResRef::MatchesPrefix` (`0x00654f00`).
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and loads the third argument `pEntity` into `esi`.
 * 2. Calls `pEntity->m_resRef.MatchesPrefix("C_SiegeSAM_")` (`0x00654f00`) with `ecx = esi + 0x14` and `"C_SiegeSAM_"` pushed on the stack.
 * 3. If the comparison returns non-zero (`test eax, eax; je`), loads `pEntity`'s vtable pointer, restores `ecx = esi` and `esi`, and performs an indirect tail-call `jmp DWORD PTR [eax+0x20]`.
 * 4. Otherwise restores `esi` and returns.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with sibling tail-call optimization on the virtual dispatch (`pop esi; jmp DWORD PTR [eax+0x20]`), avoiding an extra call/ret pair.
 */

class CResRefHelper {
public:
    char m_resRef[16];
    int MatchesPrefix(const char* pszPrefix);
};

class CSiegeMinigameEntity {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void OnSiegeSAMTriggered();

    unsigned char m_pad04[0x10];
    CResRefHelper m_resRef;
};

void DispatchSiegeSAMCallback(void* pContext, void* pUnused, CSiegeMinigameEntity* pEntity) {
    if (pEntity->m_resRef.MatchesPrefix("C_SiegeSAM_")) {
        pEntity->OnSiegeSAMTriggered();
    }
}
