// Function: je_game_0048f0a0
// Address:  0x0048f0a0 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:20.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f0a0
/*
 * Notes:
 * BioWare Aurora Engine NWScript virtual machine command handler `CScriptCommandHandler::ExecuteAssignQuickSlotCmd(int nCommandId, int nNumParams)` (162 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Handles the NWScript command that assigns a combat style or quick-slot entry ID to one of the active player character's 10 quick-access slots and triggers a HUD refresh when the client quick-slot panel is active.
 * 
 * Parameters & Key Struct Offsets:
 * - `nCommandId`, `nNumParams`: Standard NWScript command dispatch arguments (unused by the body).
 * - `g_pAppManager` (`0x0076C924`): Global application manager singleton.
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPopInteger` at `0x006948F0`).
 *   - `+0xA0`: `CServerExoApp* m_pServerExoApp` (`GetActivePlayer` at `0x00424700`).
 *   - `+0xB4`: `CClientExoApp* m_pClientExoApp` (`+0x6C` HUD panel pointer; vtable slot 0 returns the HUD wrapper whose `+0x6C` holds the `CGuiQuickSlotPanel*`, with vtable slot 26 / `+0x68` refreshing the quick-slot UI).
 * - `CCreatureStats`:
 *   - `IsValidQuickSlotEntry(int)` (`0x004BD2C0`) validates the entry ID against the player's known styles/abilities.
 *   - `+0x810`: `int m_aQuickSlotIds[10]` array storing the 10 quick-slot assignments.
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nEntryId` and `nSlotIndex` from the VM integer stack; if either pop fails, returns `-100` (`0xFFFFFF9C`, VM stack underflow error).
 * 2. Validates `0 <= nSlotIndex < 10`; out-of-range indices are silently ignored and return `0`.
 * 3. Fetches the active player creature and checks `IsValidQuickSlotEntry(nEntryId)`. If valid, writes `m_aQuickSlotIds[nSlotIndex] = nEntryId`.
 * 4. If the client's HUD panel at `m_pClientExoApp+0x6C` is non-null, calls vtable slot 0 on the client app to obtain the HUD wrapper and invokes virtual method `+0x68` (`RefreshQuickSlots(1)`).
 * 5. Returns `0` (`VM_SUCCESS`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` allocates `nSlotIndex` at `[esp+0x8]` and `nEntryId` at `[esp+0x4]` (after saving `esi`), caches `m_pVirtualMachine` in `esi`, reuses `esi` for the active player pointer, and emits the two-stage range check `cmp eax, 0xa; jge; test eax, eax; jl` matching `nSlotIndex < 10 && nSlotIndex >= 0`.
 */

class CVirtualMachine
{
public:
    int StackPopInteger(int* pOutValue);
};

class CCreatureStats
{
public:
    unsigned char m_pad00[0x810];
    int m_aQuickSlotIds[10];

    int IsValidQuickSlotEntry(int nEntryId);
};

class CServerExoApp
{
public:
    CCreatureStats* GetActivePlayer();
};

class CGuiQuickSlotPanel
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void RefreshQuickSlots(int bForceUpdate);
};

class CClientHudWrapper
{
public:
    unsigned char m_pad00[0x6C];
    CGuiQuickSlotPanel* m_pQuickSlotPanel;
};

class CClientExoApp
{
public:
    unsigned char m_pad04[0x68];
    CGuiQuickSlotPanel* m_pQuickSlotPanel;

    virtual CClientHudWrapper* GetHudWrapper();
};

class CAppManager
{
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
    unsigned char m_padA4[0x10];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CScriptCommandHandler
{
public:
    int ExecuteAssignQuickSlotCmd(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteAssignQuickSlotCmd(int nCommandId, int nNumParams)
{
    int nSlotIndex;
    int nEntryId;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nEntryId))
    {
        return -100;
    }
    if (!pVM->StackPopInteger(&nSlotIndex))
    {
        return -100;
    }

    if (nSlotIndex < 10 && nSlotIndex >= 0)
    {
        CCreatureStats* pPlayer = g_pAppManager->m_pServerExoApp->GetActivePlayer();
        if (pPlayer->IsValidQuickSlotEntry(nEntryId))
        {
            pPlayer->m_aQuickSlotIds[nSlotIndex] = nEntryId;

            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            if (pClient->m_pQuickSlotPanel != 0)
            {
                CClientHudWrapper* pHud = pClient->GetHudWrapper();
                pHud->m_pQuickSlotPanel->RefreshQuickSlots(1);
            }
        }
    }

    return 0;
}
