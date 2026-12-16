// Function: je_game_0048ee50
// Address:  0x0048ee50 (497 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:35:48.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ee50
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandLockCombatTarget (VA 0x0048ee50, 497 bytes, BioWare_GameLogic.cpp) implements the NWScript virtual machine command LockCombatTarget(object oCaller, object oTarget), locking a creature's or game object's combat target and notifying the combat camera subsystem.
 * 
 * Calling Convention & Stack Frame:
 * - __thiscall with `this` (CVirtualMachineCommands*) in ECX (unused), two stack arguments (int nCommandId at [esp+4], int nNumParams at [esp+8]), returning int status in EAX via `ret 0x8`.
 * - Local frame is 0x14 bytes (sub esp, 0x14) plus 4 callee-saved registers (ebx, ebp, esi, edi); `ebp` holds CVirtualMachine* (g_pGameApp->m_pVM at +0x9c), `esi` holds CGameObject* pCaller, and `edi` holds nResult (initialized to 0 before the first pop and temporarily reused for pTarget/pPlaceable).
 * 
 * Struct Layouts, Offsets & Callees:
 * - g_pGameApp: +0x9c CVirtualMachine* m_pVM, +0xa0 CAreaManager* m_pAreaManager.
 * - CVirtualMachine: StackPopObject(unsigned int*) (0x00694ca0), StackPushInteger(int) (0x00694940).
 * - CAreaManager: GetObjectById(const CObjectId&) (0x004611b0), GetPlaceableById(const CObjectId&) (0x00461950).
 * - CGameObject: vtable +0x28 AsCreature() -> CCreature*; +0x58c CTargetComponent m_TargetComp (SetTarget at 0x0046f4d0); methods GetCurrentTarget() (0x00408b00), CanTargetObject(CGameObject*) (0x004bc760), SetTarget(CObjectId, int) (0x00433690).
 * - CCreature: +0x117c CCombatAI* m_pCombatAI; CCombatAI: +0x10 CCameraCombat* m_pCameraCombat (CCameraCombat::SetTargets(const CObjectId&, const CObjectId&, int) at 0x004162f0).
 * - CPlaceable: vtable +0x3c GetTargetInfo() -> CTargetInfo* (+0x04 unsigned char m_nFlags, bit 0x2 = untargetable).
 * 
 * Edge Cases & Invariants:
 * - Pops oidCaller then oidTarget; either failure returns VM stack underflow (-100 / 0xffffff9c).
 * - If pCaller is null, nResult stays 0. If pCaller is a creature, locks onto pTarget when non-null, distinct from current target, and targetable; otherwise falls back to locking onto a targetable placeable ((m_nFlags & 2) == 0), notifying CCameraCombat::SetTargets(oidCaller, oidTarget, 1) when non-null. Non-creature callers delegate to m_TargetComp.SetTarget(oidTarget). Pushes nResult and returns 0 on success or -99 (0xffffff9d) on push failure.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Notes:
 * - Defining CObjectId with an explicit copy constructor and operator!= forces by-value return via hidden stack pointer and explicit stack temporaries for GetObjectById/SetTargets.
 * - Crucially, writing the final return as `if (!pVM->StackPushInteger(nResult)) { return -99; } return 0;` (rather than a ternary expression) alters the CFG return-block numbering so MSVC 7.1 still folds the final branch into branchless `neg/sbb/and 0x63/add -99` while placing the tail-merged `return -100` epilogue immediately after the first StackPopObject check, achieving a 100% byte-exact match.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(unsigned int n) : m_nId(n) {}
    CObjectId(const CObjectId& rhs) : m_nId(rhs.m_nId) {}
    bool operator!=(const CObjectId& rhs) const { return m_nId != rhs.m_nId; }
};

struct CCameraCombat {
    void SetTargets(const CObjectId& oidCaller, const CObjectId& oidTarget, int bFlag);
};

struct CCombatAI {
    unsigned char m_pad00[0x10];
    CCameraCombat* m_pCameraCombat;
    CCameraCombat* GetCameraCombat() { return m_pCameraCombat; }
};

struct CCreature {
    unsigned char m_pad00[0x117c];
    CCombatAI* m_pCombatAI;
    CCombatAI* GetCombatAI() { return m_pCombatAI; }
};

struct CTargetInfo {
    unsigned char m_pad00[0x4];
    unsigned char m_nFlags;
};

struct CPlaceable {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38();
    virtual CTargetInfo* GetTargetInfo(); // +0x3c
};

struct CTargetComponent {
    int SetTarget(CObjectId oidTarget);
};

struct CGameObject {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24();
    virtual CCreature* AsCreature(); // +0x28

    unsigned char m_pad04[0x588];
    CTargetComponent m_TargetComp; // +0x58c

    CObjectId GetCurrentTarget();
    int CanTargetObject(CGameObject* pTarget);
    void SetTarget(CObjectId oidTarget, int bFlag);
};

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOutId);
    int StackPushInteger(int nVal);
};

struct CAreaManager {
    CGameObject* GetObjectById(const CObjectId& oid);
    CPlaceable* GetPlaceableById(const CObjectId& oid);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;         // +0x9c
    CAreaManager* m_pAreaManager;   // +0xa0
    CAreaManager* GetAreaManager() { return m_pAreaManager; }
};

extern CGameApp* g_pGameApp;

struct CVirtualMachineCommands {
    int ExecuteCommandLockCombatTarget(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandLockCombatTarget(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    int nResult = 0;
    unsigned int oidTarget;
    unsigned int oidCaller;

    if (!pVM->StackPopObject(&oidCaller)) {
        return -100;
    }
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pCaller = g_pGameApp->GetAreaManager()->GetObjectById(CObjectId(oidCaller));
    if (pCaller != 0) {
        if (pCaller->AsCreature() != 0) {
            CGameObject* pTarget = g_pGameApp->GetAreaManager()->GetObjectById(CObjectId(oidTarget));
            if (pTarget != 0 && pCaller->GetCurrentTarget() != CObjectId(oidTarget) && pCaller->CanTargetObject(pTarget) != 0) {
                pCaller->SetTarget(CObjectId(oidTarget), 1);
                if (pCaller->AsCreature()->GetCombatAI()->GetCameraCombat() != 0) {
                    pCaller->AsCreature()->GetCombatAI()->GetCameraCombat()->SetTargets(CObjectId(oidCaller), CObjectId(oidTarget), 1);
                }
                nResult = 1;
            } else {
                CPlaceable* pPlaceable = g_pGameApp->GetAreaManager()->GetPlaceableById(CObjectId(oidTarget));
                if (pPlaceable != 0 && pPlaceable->GetTargetInfo() != 0 && (pPlaceable->GetTargetInfo()->m_nFlags & 2) == 0) {
                    pCaller->SetTarget(CObjectId(oidTarget), 1);
                    if (pCaller->AsCreature()->GetCombatAI()->GetCameraCombat() != 0) {
                        pCaller->AsCreature()->GetCombatAI()->GetCameraCombat()->SetTargets(CObjectId(oidCaller), CObjectId(oidTarget), 1);
                    }
                    nResult = 1;
                } else {
                    nResult = 0;
                }
            }
        } else {
            nResult = pCaller->m_TargetComp.SetTarget(CObjectId(oidTarget));
        }
    }

    if (!pVM->StackPushInteger(nResult)) { return -99; } return 0;
}
