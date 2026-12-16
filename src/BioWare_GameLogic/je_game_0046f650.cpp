// Function: je_game_0046f650
// Address:  0x0046f650 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:36:18.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f650
/*
 * Notes:
 * CCombatAI::ClearAllCombatTargets (VA 0x0046f650, 317 bytes, BioWare_GameLogic.cpp, called by je_crt_0046ff70) iterates over every creature (object type 2) in the active area and clears non-player combat target locks, auxiliary combat flags, and tracked combat state across the encounter.
 * 
 * Calling Convention & Registers: Standard x86 __thiscall (this in ECX, 0 stack arguments, 0x8-byte local frame, plain ret, void return). Preserves EBX (loop index nIndex), EBP (cached CGameWorld* pWorld), ESI (current CCreature* pCreature), and EDI (cached g_InvalidObjectId inside the loop); spills `this` to [esp+0xC]/[esp+0x14] and `nAreaIdx` to [esp+0x18]/[esp+0x10].
 * 
 * Struct Layouts, Globals & Callees:
 * - `CAppManager` (`g_pAppManager`): `+0xA0` `CGameWorld* m_pWorld`.
 * - `CGameWorld`: `GetCurrentArea()` (0x004246d0) returning `CArea*` (`+0x08` `CObjectId m_ObjectId`), and `GetAreaObject(uint32_t nAreaIdx, int32_t nType, int32_t nIndex)` returning `CCreature*`.
 * - `CCombatAI`: `+0x28` `CCreature* m_pOwner` (skipped when clearing `m_bFlag598`).
 * - `CCreature` -> embedded `CCombatSub58C m_Combat` at `+0x58C`: `+0x58C` `CObjectId m_TargetId`, `+0x590` `uint16_t m_nState`, `+0x598` `int32_t m_bFlag598`, `+0x59C` `int32_t m_bInCombat`, `+0x5A8` `int32_t m_bFlag5A8`, `+0x5B4` `CCombatTarget* m_pTarget` (vtable `+0x28` `IsPlayerControlled()`, `+0x620` -> `+0x80` `CFocusNotifier::OnFocusTargetChanged()` at 0x00439080).
 * - Callee `CCombatSub58C::ResetCombatState(1)` at 0x0046f5b0 (same TU, 160 bytes earlier).
 * 
 * Algorithm & Edge Cases:
 * 1. Decodes the current area's object-table index via `CObjectId::GetIndex()` using the global bitmask/shift globals (`g_nObjectIdFlagMask`, large/small masks and shifts).
 * 2. Loops `nIndex = 0, 1, ...` over all type-2 creatures in the area until `GetAreaObject` returns NULL.
 * 3. For each creature with `m_bInCombat != 0`, if `m_pTarget != NULL` and `!m_pTarget->IsPlayerControlled()`, executes the inlined `SetCombatTarget(g_InvalidObjectId)` logic clearing `m_bInCombat = 0`, `m_TargetId = g_InvalidObjectId`, and `m_nState = 0`.
 * 4. Clears `m_bFlag598` on any creature other than `m_pOwner`, and invokes `m_Combat.ResetCombatState(1)` whenever `m_bFlag5A8 != 0`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * Writing `CObjectId::GetIndex()` as a single ternary expression `((m_nValue & g_nObjectIdFlagMask) ? ((m_nValue & g_nObjectIdLargeMask) >> g_nObjectIdLargeShift) : ((m_nValue & g_nObjectIdSmallMask) >> g_nObjectIdSmallShift))` shortens the IR live-range span between `pWorld` and `nAreaIdx` while still unifying the `shr eax, cl`. This raises `pWorld`'s register-allocation priority density above `nAreaIdx`, causing MSVC 7.1 to assign `pWorld` to `ebp` and naturally spill `nAreaIdx` to `[esp+0x18]` with `mov ecx, eax; push ecx; mov ecx, ebp; mov DWORD PTR [esp+0x18], eax` — matching all 89/89 instructions and 317/317 bytes at 100%.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef int int32_t;

struct CObjectId {
    uint32_t m_nValue;
    uint32_t GetIndex() const;
};

extern uint32_t g_nObjectIdFlagMask;
extern uint32_t g_nObjectIdLargeMask;
extern uint32_t g_nObjectIdLargeShift;
extern uint32_t g_nObjectIdSmallMask;
extern uint32_t g_nObjectIdSmallShift;
extern CObjectId g_InvalidObjectId;

inline uint32_t CObjectId::GetIndex() const {
    return (m_nValue & g_nObjectIdFlagMask)
        ? ((m_nValue & g_nObjectIdLargeMask) >> g_nObjectIdLargeShift)
        : ((m_nValue & g_nObjectIdSmallMask) >> g_nObjectIdSmallShift);
}

class CArea {
public:
    unsigned char m_pad00[0x08];
    CObjectId m_ObjectId;
};

class CFocusNotifier {
public:
    void OnFocusTargetChanged();
};

class CCreatureSub620 {
public:
    unsigned char m_pad00[0x80];
    CFocusNotifier* m_pFocusNotifier;
};

class CCombatTarget {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual int32_t IsPlayerControlled();

    unsigned char m_pad04[0x61C];
    CCreatureSub620* m_pSub620;
};

class CCombatSub58C {
public:
    CObjectId m_TargetId;
    uint16_t m_nState;
    unsigned char m_pad06[0x06];
    int32_t m_bFlag598;
    int32_t m_bInCombat;
    unsigned char m_pad14[0x08];
    int32_t m_bFlag5A8;
    unsigned char m_pad20[0x08];
    CCombatTarget* m_pTarget;

    void ResetCombatState(int32_t bClear);
};

class CCreature {
public:
    unsigned char m_pad00[0x58C];
    CCombatSub58C m_Combat;
};

class CGameWorld {
public:
    CArea* GetCurrentArea();
    CCreature* GetAreaObject(uint32_t nAreaIdx, int32_t nObjectType, int32_t nIndex);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CGameWorld* m_pWorld;
};

extern CAppManager* g_pAppManager;

class CCombatAI {
public:
    unsigned char m_pad00[0x28];
    CCreature* m_pOwner;

    void ClearAllCombatTargets();
};

void CCombatAI::ClearAllCombatTargets() {
    CGameWorld* pWorld = g_pAppManager->m_pWorld;
    uint32_t nAreaIdx = pWorld->GetCurrentArea()->m_ObjectId.GetIndex();
    int32_t nIndex = 0;
    CCreature* pCreature = pWorld->GetAreaObject(nAreaIdx, 2, nIndex);
    while (pCreature != 0) {
        if (pCreature->m_Combat.m_bInCombat != 0) {
            CObjectId invId = g_InvalidObjectId;
            if (pCreature->m_Combat.m_pTarget != 0 && !pCreature->m_Combat.m_pTarget->IsPlayerControlled()) {
                if (pCreature->m_Combat.m_bInCombat == 0 && invId.m_nValue != g_InvalidObjectId.m_nValue) {
                    pCreature->m_Combat.m_bInCombat = 1;
                    pCreature->m_Combat.m_nState = 1;
                    pCreature->m_Combat.m_TargetId = invId;
                    pCreature->m_Combat.m_pTarget->m_pSub620->m_pFocusNotifier->OnFocusTargetChanged();
                } else if (pCreature->m_Combat.m_bInCombat != 0) {
                    pCreature->m_Combat.m_bInCombat = 0;
                    pCreature->m_Combat.m_TargetId = g_InvalidObjectId;
                    pCreature->m_Combat.m_nState = 0;
                }
            }
        }
        if (pCreature != m_pOwner && pCreature->m_Combat.m_bFlag598 != 0) {
            pCreature->m_Combat.m_bFlag598 = 0;
        }
        if (pCreature->m_Combat.m_bFlag5A8 != 0) {
            pCreature->m_Combat.ResetCombatState(1);
        }
        nIndex++;
        pCreature = pWorld->GetAreaObject(nAreaIdx, 2, nIndex);
    }
}
