// Function: je_game_00484c40
// Address:  0x00484c40 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:38:00.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484c40
/*
 * Notes:
 * Subsystem: NWScript Virtual Machine / Creature Stat Query (`CNWVirtualMachineCommands::ExecuteCommandGetCreatureFloatStat`).
 * 
 * Role:
 * Implements an NWScript virtual machine command that pops a target object ID from the VM stack, resolves the corresponding `CGameObject`, checks whether it is a creature via virtual `AsCreature()`, retrieves its floating-point stat value (`0x4b83a0`) or defaults to `0.0f` for invalid/non-creature objects, and pushes the resulting `float` back onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, unused in body).
 * - `int nCommandId`, `int nParameters` (`ret 0x8`): standard NWScript command handler arguments.
 * - Global `g_pClientExoApp` (`0x76c924`):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` `0x694ca0`, `StackPushFloat` `0x6949c0`).
 *   - `+0xa0`: `CClientExoAppInternal* m_pInternal` (`GetGameObject` `0x461950`).
 * - `CGameObject` vtable `+0x18` (slot 6): `CCreature* AsCreature()`.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `pVM = g_pClientExoApp->m_pVirtualMachine` in `EDI`, initializes `fResult = 0.0f`, and calls `pVM->StackPopObject(&hObj)`; returns `-100` (`0xffffff9c`) if the pop fails.
 * 2. Resolves `pObj = g_pClientExoApp->m_pInternal->GetGameObject(hLookup)`.
 * 3. If `pObj` is non-null and `pObj->AsCreature()` is non-null, calls `pObj->AsCreature()->GetFloatStat()` and stores the x87 `ST(0)` result into `fResult`; otherwise leaves/resets `fResult = 0.0f`.
 * 4. Pushes `fResult` via `pVM->StackPushFloat(fResult)` and returns `0` on success or `-99` (`0xffffff9d`) on stack push failure.
 * 
 * Edge Cases & Codegen:
 * - Safely returns `0.0f` to the script when the object ID does not resolve or refers to a non-creature object.
 * - Caching `pInternal` aligns MSVC 7.1's scratch-register phase (`eax`/`edx`), and `return pVM->StackPushFloat(fResult) ? 0 : -99` compiles branchlessly to `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

struct ObjectId {
    unsigned int m_nId;
};

class CCreature {
public:
    float GetFloatStat();
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual CCreature* AsCreature();
};

class CVirtualMachine {
public:
    int StackPopObject(ObjectId* pOutId);
    int StackPushFloat(float fValue);
};

class CClientExoAppInternal {
public:
    CGameObject* GetGameObject(const ObjectId& rId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pInternal;
};

extern CClientExoApp* g_pClientExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetCreatureFloatStat(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCreatureFloatStat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    float fResult = 0.0f;
    ObjectId hObj;
    if (!pVM->StackPopObject(&hObj)) {
        return -100;
    }

    ObjectId hLookup = hObj;
    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    CGameObject* pObj = pInternal->GetGameObject(hLookup);
    if (pObj != 0) {
        if (pObj->AsCreature() != 0) {
            fResult = pObj->AsCreature()->GetFloatStat();
        } else {
            fResult = 0.0f;
        }
    }

    if (!pVM->StackPushFloat(fResult)) {
        return -99;
    }
    return 0;
}
