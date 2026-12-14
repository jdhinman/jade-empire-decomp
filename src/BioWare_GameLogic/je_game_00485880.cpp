// Function: je_game_00485880
// Address:  0x00485880 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:24.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485880
/*
 * Notes:
 * Subsystem: NWScript Virtual Machine / AI Follow Target Command (`CNWVirtualMachineCommands::ExecuteCommandSetFollowTarget`).
 * 
 * Role:
 * Implements an NWScript virtual machine command that pops a target object ID and a follow-actor object ID from the VM stack, resolves the target `CGameObject`, clears any active action timeout to `1000.0f` on the creature when the follow-actor ID is `OBJECT_INVALID` (`0xffffffff`), and forwards the follow-actor ID to the target's `CAIController` if present.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, unused).
 * - `int nCommandId`, `int nParameters` (`ret 0x8`): standard NWScript command handler arguments.
 * - Global `g_pClientExoApp` (`0x76c924`):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` `0x694ca0`).
 *   - `+0xa0`: `CClientExoAppInternal* m_pInternal` (`GetGameObject` `0x461950`).
 * - `CGameObject` vtable: `+0x18` (slot 6) = `AsCreature()`, `+0x7c` (slot 31) = `GetAIController()`.
 * - `CCreature::SetActionTimeout(-1, 1000.0f, 0)` (`0x4b7820`); `CAIController::SetFollowTarget(unsigned int)` (`0x4d95c0`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `hTarget` and `hActor` via `m_pVirtualMachine->StackPopObject`; returns `-100` (`0xffffff9c`) if either pop fails.
 * 2. Resolves `pObj = m_pInternal->GetGameObject(hLookup)`.
 * 3. If `hActor.m_nId == 0xffffffff`, calls `pObj->AsCreature()->SetActionTimeout(-1, 1000.0f, 0)`.
 * 4. Hoists `nActorId = hActor.m_nId`; if `pObj->GetAIController() != 0`, invokes `pObj->GetAIController()->SetFollowTarget(nActorId)` and returns `0`.
 * 
 * Edge Cases & Codegen:
 * - Combining both `StackPopObject` checks with `||` places the `-100` return at the function tail, caching `pInternal` aligns the `ecx`/`edx` scratch phase, and hoisting `nActorId` keeps it in `EDI` across the virtual `GetAIController()` call.
 */

struct ObjectId {
    unsigned int m_nId;
};

class CCreature {
public:
    void SetActionTimeout(int nMode, float fTimeout, int nFlag);
};

class CAIController {
public:
    void SetFollowTarget(unsigned int nTargetId);
};

class CGameObject {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05();
    virtual CCreature* AsCreature();
    virtual void Pad07(); virtual void Pad08(); virtual void Pad09(); virtual void Pad0a();
    virtual void Pad0b(); virtual void Pad0c(); virtual void Pad0d(); virtual void Pad0e();
    virtual void Pad0f(); virtual void Pad10(); virtual void Pad11(); virtual void Pad12();
    virtual void Pad13(); virtual void Pad14(); virtual void Pad15(); virtual void Pad16();
    virtual void Pad17(); virtual void Pad18(); virtual void Pad19(); virtual void Pad1a();
    virtual void Pad1b(); virtual void Pad1c(); virtual void Pad1d(); virtual void Pad1e();
    virtual CAIController* GetAIController();
};

class CVirtualMachine {
public:
    int StackPopObject(ObjectId* pOutId);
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
    int ExecuteCommandSetFollowTarget(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetFollowTarget(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    ObjectId hActor;
    ObjectId hTarget;
    if (!pVM->StackPopObject(&hTarget) || !pVM->StackPopObject(&hActor)) {
        return -100;
    }

    ObjectId hLookup = hTarget;
    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    CGameObject* pObj = pInternal->GetGameObject(hLookup);
    if (hActor.m_nId == 0xffffffff) {
        pObj->AsCreature()->SetActionTimeout(-1, 1000.0f, 0);
    }
    unsigned int nActorId = hActor.m_nId;
    if (pObj->GetAIController() != 0) {
        pObj->GetAIController()->SetFollowTarget(nActorId);
    }
    return 0;
}
