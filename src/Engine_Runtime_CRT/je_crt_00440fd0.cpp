// Function: je_crt_00440fd0
// Address:  0x00440fd0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:06:42.096Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440fd0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine creature/actor action queue controller (`CCreatureActionController::ClearAllActions` in `Engine_Runtime_CRT.cpp`). Resets an entity's pending action queue and unregisters its actions from the server action registry unless protected by active status effects `8` or `9`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CCreatureActionController*` in `ecx` (preserved in `esi`); `(int bForce, int bIgnoreStatus)` on stack (`ret 0x8`).
 * - `+0x00` (`m_pOwner`): owning `CGameObjectBase*`, storing `m_oObjectId` (`CObjectId`, 4 bytes) at `+0x08` and exposing `HasStatusEffect(int)` (`0x4b81f0`).
 * - `+0x14` (`m_oQueueState`): embedded action queue state cleared via `ClearQueue()` (`0x435d80`).
 * - `g_pGameRulesApp` (`0x76c924`) -> `+0xac` (`m_pServerManager`) -> `+0x10` (`m_pActionRegistry`): global registry notified via `RemoveOwnerActions(CObjectId)` (`0x445200`).
 * 
 * Algorithm & Side Effects:
 * 1. If `bIgnoreStatus == 0`, checks `m_pOwner->HasStatusEffect(9)` and `m_pOwner->HasStatusEffect(8)`; if either status is active and `bForce == 0`, aborts early without clearing actions.
 * 2. Calls `m_oQueueState.ClearQueue()`.
 * 3. Copies `m_pOwner->m_oObjectId` via `CObjectId`'s self-assignment-guarded copy constructor and passes it by value to `m_pActionRegistry->RemoveOwnerActions(oOwnerId)`.
 * 4. Invokes `FinishActionReset()` (`0x440b10`) to complete controller teardown.
 * 
 * Modding & Codegen Notes:
 * Status effects `8` and `9` prevent unforced action interrupts (e.g., stun/cutscene lockouts). Because `CObjectId`'s copy constructor delegates to `operator=` with an explicit `if (this != &rOther)` guard, MSVC 7.1 inlines two pointer-identity checks while reusing dead parameter slot `[esp+0x10]` for the temporary copy.
 */

struct CObjectId {
    unsigned int m_nValue;
    CObjectId& operator=(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nValue = rOther.m_nValue;
        }
        return *this;
    }
    CObjectId(const CObjectId& rOther) {
        *this = rOther;
    }
};

class CGameObjectBase {
public:
    unsigned char m_pad00[8];
    CObjectId m_oObjectId;

    int HasStatusEffect(int nEffectId);
};

class CActionQueueState {
public:
    void ClearQueue();
};

class CActionRegistry {
public:
    void RemoveOwnerActions(CObjectId oOwnerId);
};

class CServerManager {
public:
    unsigned char m_pad00[0x10];
    CActionRegistry* m_pActionRegistry;
};

class CGameRulesApp {
public:
    unsigned char m_pad00[0xAC];
    CServerManager* m_pServerManager;
};

extern CGameRulesApp* g_pGameRulesApp;

class CCreatureActionController {
public:
    CGameObjectBase* m_pOwner;
    unsigned char m_pad04[0x10];
    CActionQueueState m_oQueueState;

    void FinishActionReset();
    void ClearAllActions(int bForce, int bIgnoreStatus);
};

void CCreatureActionController::ClearAllActions(int bForce, int bIgnoreStatus) {
    if (!bIgnoreStatus) {
        CGameObjectBase* pOwner = m_pOwner;
        if (pOwner->HasStatusEffect(9) || pOwner->HasStatusEffect(8)) {
            if (!bForce) {
                return;
            }
        }
    }
    m_oQueueState.ClearQueue();
    CObjectId oOwnerId = m_pOwner->m_oObjectId;
    CServerManager* pMgr = g_pGameRulesApp->m_pServerManager;
    pMgr->m_pActionRegistry->RemoveOwnerActions(oOwnerId);
    FinishActionReset();
}
