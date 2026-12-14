// Function: je_game_00481650
// Address:  0x00481650 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:51:24.723Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481650
/*
 * Notes:
 * BioWare Aurora Engine NWScript virtual machine command handler `CScriptCommandHandler::ExecuteGetObjectAttributeCmd(int nCommandId, int nNumParams)` (165 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Handles an NWScript query command that pops a target object ID from the VM stack, resolves the `CGameObject*` via `CServerExoApp`, extracts an integer attribute depending on whether the object is a creature (vtable `+0x18`) or a secondary object type such as a placeable/trigger (vtable `+0x3C`), and pushes the resulting integer (or `-1` on miss) back onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `nCommandId`, `nNumParams`: Standard NWScript command dispatch arguments.
 * - `g_pAppManager` (`0x0076C924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` at `0x00694CA0`, `StackPushInteger` at `0x00694940`).
 *   - `+0xA0`: `CServerExoApp* m_pServerExoApp` (`GetGameObject` at `0x00461950`).
 * - `CGameObject`:
 *   - vtable `+0x18` (slot 6): `AsCreature()`, followed by `GetAttributeValue()` (`0x00408AC0`).
 *   - vtable `+0x3C` (slot 15): `AsPlaceable()`, whose `+0x1C` sub-stats pointer holds the integer attribute at `+0xA0`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = -1` and pops `nObjectId` from the VM stack; returns `-100` (`0xFFFFFF9C`) if stack pop fails.
 * 2. Copies `nObjectId` to a stack lookup variable and calls `CServerExoApp::GetGameObject(&nLookupId)`.
 * 3. If non-null, checks `pObj->AsCreature()` first (calling `GetAttributeValue()`); otherwise checks `pObj->AsPlaceable()` and reads `m_pSubStats->m_nAttributeValue`.
 * 4. Pushes `nResult` onto the VM integer stack, returning `0` on success or `-99` (`0xFFFFFF9D`) on push failure.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` caches `m_pVirtualMachine` in `ebx`, `nResult` in `edi`, and `pObj` in `esi`, and compiles the ternary return `StackPushInteger(nResult) ? 0 : -99` branchlessly via `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`.
 */

class CVirtualMachine
{
public:
    int StackPopObject(unsigned int* pOutObjectId);
    int StackPushInteger(int nValue);
};

class CGameCreature
{
public:
    int GetAttributeValue();
};

class CObjectSubStats
{
public:
    unsigned char m_pad00[0xA0];
    int m_nAttributeValue;
};

class CGamePlaceable
{
public:
    unsigned char m_pad00[0x1C];
    CObjectSubStats* m_pSubStats;
};

class CGameObject
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CGameCreature* AsCreature();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual CGamePlaceable* AsPlaceable();
};

class CServerExoApp
{
public:
    CGameObject* GetGameObject(unsigned int* pObjectId);
};

class CAppManager
{
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CScriptCommandHandler
{
public:
    int ExecuteGetObjectAttributeCmd(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteGetObjectAttributeCmd(int nCommandId, int nNumParams)
{
    unsigned int nLookupId;
    unsigned int nObjectId;
    int nResult = -1;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&nObjectId))
    {
        return -100;
    }

    nLookupId = nObjectId;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pServer->GetGameObject(&nLookupId);
    if (pObj != 0)
    {
        if (pObj->AsCreature() != 0)
        {
            nResult = pObj->AsCreature()->GetAttributeValue();
        }
        else if (pObj->AsPlaceable() != 0)
        {
            nResult = pObj->AsPlaceable()->m_pSubStats->m_nAttributeValue;
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
