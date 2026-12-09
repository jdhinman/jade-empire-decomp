// Function: je_ai_004df450
// Address:  0x004df450 (1988 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:26:17.554Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004df450
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject_AI::RunActions (0x004df450, .\cgameobject_ai.cpp) is the main AI action-queue execution loop for all game objects in the Jade Empire BioWare Aurora Engine. Each tick, it extracts the owning object's type tag from its CObjectID, clears creature movement state, pops and dispatches queued CAIAction entries across a 32-entry action switch until an action stays active, the 1000-unit tick budget expires, a single-tick action runs, or the queue empties, and then trims severely overgrown action queues (> 500 and > 1000 items).
 * 
 * Parameters & Key Struct Offsets:
 * - this (CGameObject_AI*, ecx/edi): m_pOwner (CGameObject*) at +0x00, m_pCurrentAction (CAIAction*) at +0x10, m_ActionQueue (CExoActionList: m_pHead +0x14, m_pTail +0x18, m_uCount +0x1c), m_uActionStartDay (+0x24), m_uActionStartTime (+0x28), m_oidOrientationLock (CObjectID, +0x54).
 * - uCurrentDay (uint32_t, stack +4), uCurrentTime (uint32_t, stack +8), uStartTick (uint64_t, stack +12).
 * - CGameObject: virtual AsCreature() (+0x18) returning CCreature* (m_bMoving at +0x45c), virtual AsPlayer() (+0x28) returning CPlayerCreature* (m_nDriveState at +0x848), m_oidObject at +0x08.
 * - CAIAction: m_nActionID at +0x00, m_bActive at +0x68, non-virtual destructor at 0x4da410.
 * - Globals: g_uObjectTypeMask (0xf8000000), g_uObjectTypeShift (0x1b), g_oidInvalid (0xffffffff), g_pExoBase (m_pTimer +0x04, m_pDebug +0x08), g_pAppManager->m_pActionTracker (+0xa8, m_nLastActionID at +0x60).
 * 
 * Algorithm & Dispatch Cases:
 * 1. Decodes object type via (m_pOwner->m_oidObject.m_uID & g_uObjectTypeMask) >> g_uObjectTypeShift and clears AsCreature()->m_bMoving if owner is a creature.
 * 2. Enters a do-while loop popping actions from m_ActionQueue: records initial start day/time when both are zero, sets m_pCurrentAction and resets pAction->m_bActive = 0, then switches on m_nActionID (1..32, dense 32-entry jump table at 0x4dfb94).
 *    - Creature-only actions (types 2/5): CastSpellObject (29), SetFacing (9), ChangeFacingPoint (27), CheckMoveAwayFromLocation (24), CheckMoveAwayFromObject (3), CheckMoveToObjectRadius (8), JumpToObject (26), JumpToPoint (1), MoveToPoint (5, sets m_bActive and m_bMoving), MoveToPointDirect (32, silent type guard, sets m_bActive and m_bMoving), RandomWalk (25, sets m_bActive), FollowCreature (30), and CheckFollowCreature (31); non-creatures emit debug warnings via 0x5a3290.
 *    - Player-only ActionDrive (28, type 5): sets m_bActive = 1, m_nDriveState = 1, clears orientation lock if set, returns 1.
 *    - Generic AI actions (6, 10..23) dispatch directly on CGameObject_AI (with cases 6 and 14 setting m_bActive = 1); case 2 returns 3 (complete); unrecognised actions (including 4, 7) assert via 0x6531f0.
 * 3. Clears m_pCurrentAction and records m_nLastActionID. If result == 1 (in progress), pushes pAction back to queue front; otherwise logs and clears any active orientation lock, deletes pAction, and zeroes m_uActionStartDay/Time.
 * 4. Stops looping when result == 1, elapsed timer > 1000, or action ID is in {1, 5, 26, 28}; when queue empties, resets player m_nDriveState from 2 to 0.
 * 5. Overflow safeguard: when m_uCount > 75 and > 500, discards leading actions where CanDiscardAction(pAct, 1) == 1; if m_uCount still exceeds 1000, drains and deletes the entire queue.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 (0x1c stack frame, zero SEH). Using __forceinline GetOrientationLock() with CObjectID::operator= self-check reproduces all three cmp/je copy guards without adding copy-ctor overhead to SetOrientationLock(CObjectID), matching all 558 instructions exactly.
 */

typedef int BOOL;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

extern const uint32_t g_uObjectTypeMask;
extern const uint32_t g_uObjectTypeShift;

struct CObjectID {
    uint32_t m_uID;

    CObjectID& operator=(const CObjectID& rhs) {
        if (this != &rhs) {
            m_uID = rhs.m_uID;
        }
        return *this;
    }
    bool operator!=(const CObjectID& rhs) const { return m_uID != rhs.m_uID; }
};

extern const CObjectID g_oidInvalid;

struct CAIAction {
    int m_nActionID;
    uint8_t m_pad04[0x64];
    int m_bActive;

    ~CAIAction();
};

struct CExoActionList {
    void* m_pHead;
    void* m_pTail;
    uint32_t m_uCount;

    CAIAction* PopHead();
    void PushFront(CAIAction* pAction);
};

struct CExoTimer {
    uint64_t GetCurrentTime();
};

struct CExoDebug {
    void Warning(int nLine, const char* szFile, const char* szMsg);
    void Assert(int nLine, const char* szFile, const char* szMsg);
    void __cdecl WriteLog(const char* szFmt, ...);
};

struct CExoBase {
    uint8_t m_pad00[0x04];
    CExoTimer* m_pTimer;
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CActionTracker {
    uint8_t m_pad00[0x60];
    int m_nLastActionID;
};

struct CAppManager {
    uint8_t m_pad00[0xa8];
    CActionTracker* m_pActionTracker;
};

extern CAppManager* g_pAppManager;

struct CCreature {
    uint8_t m_pad000[0x45c];
    int m_bMoving;

    int ActionCastSpellObject(CAIAction* pAction);
    int ActionSetFacing(CAIAction* pAction);
    int ActionChangeFacingPoint(CAIAction* pAction);
    int ActionCheckMoveAwayFromLocation(CAIAction* pAction);
    int ActionCheckMoveAwayFromObject(CAIAction* pAction);
    int ActionCheckMoveToObjectRadius(CAIAction* pAction);
    int ActionJumpToObject(CAIAction* pAction);
    int ActionJumpToPoint(CAIAction* pAction);
    int ActionMoveToPoint(CAIAction* pAction);
    int ActionMoveToPointDirect(CAIAction* pAction);
    int ActionRandomWalk(CAIAction* pAction);
    int ActionFollowCreature(CAIAction* pAction);
    int ActionCheckFollowCreature(CAIAction* pAction);
};

struct CPlayerCreature {
    uint8_t m_pad000[0x848];
    uint8_t m_nDriveState;
};

class CGameObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual CCreature* AsCreature();
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual CPlayerCreature* AsPlayer();

    uint8_t m_pad04[0x04];
    CObjectID m_oidObject;
};

class CGameObject_AI {
public:
    void RunActions(uint32_t uCurrentDay, uint32_t uCurrentTime, uint64_t uStartTick);

    void SetOrientationLock(CObjectID oidTarget);
    int CanDiscardAction(CAIAction* pAction, int nMode);

    int ActionType11(CAIAction* pAction);
    int ActionType20(CAIAction* pAction);
    int ActionType18(CAIAction* pAction);
    int ActionType23(CAIAction* pAction);
    int ActionType22(CAIAction* pAction);
    int ActionType10(CAIAction* pAction);
    int ActionType21(CAIAction* pAction);
    int ActionType15(CAIAction* pAction);
    int ActionType06(CAIAction* pAction);
    int ActionType12(CAIAction* pAction);
    int ActionType16(CAIAction* pAction);
    int ActionType17(CAIAction* pAction);
    int ActionType13(CAIAction* pAction);
    int ActionType19(CAIAction* pAction);
    int ActionType14(CAIAction* pAction);

    __forceinline CObjectID GetOrientationLock() {
        CObjectID oid;
        oid = m_oidOrientationLock;
        return oid;
    }

    CGameObject* m_pOwner;
    uint8_t m_pad04[0x0c];
    CAIAction* m_pCurrentAction;
    CExoActionList m_ActionQueue;
    uint8_t m_pad20[0x04];
    uint32_t m_uActionStartDay;
    uint32_t m_uActionStartTime;
    uint8_t m_pad2c[0x28];
    CObjectID m_oidOrientationLock;
};

void CGameObject_AI::RunActions(uint32_t uCurrentDay, uint32_t uCurrentTime, uint64_t uStartTick) {
    BOOL bStop = 0;
    int nResult = 3;
    int nActionID = 0;
    uint32_t uObjType = (m_pOwner->m_oidObject.m_uID & g_uObjectTypeMask) >> g_uObjectTypeShift;

    if (m_pOwner->AsCreature() != 0) {
        m_pOwner->AsCreature()->m_bMoving = 0;
    }

    do {
        if (m_ActionQueue.m_pHead != 0) {
            CAIAction* pAction = m_ActionQueue.PopHead();
            if (m_uActionStartDay == 0 && m_uActionStartTime == 0) {
                m_uActionStartDay = uCurrentDay;
                m_uActionStartTime = uCurrentTime;
            }
            m_pCurrentAction = pAction;
            nActionID = pAction->m_nActionID;
            nResult = 3;
            pAction->m_bActive = 0;

            switch (nActionID) {
            case 29:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionCastSpellObject(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x374, ".\\cgameobject_ai.cpp", "Only creatures can run ActionCastSpellObject");
                }
                break;

            case 9:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionSetFacing(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x37e, ".\\cgameobject_ai.cpp", "Only creatures can run ActionSetFacing");
                }
                break;

            case 27:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionChangeFacingPoint(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x389, ".\\cgameobject_ai.cpp", "Only creatures can run ActionChangeFacingPoint");
                }
                break;

            case 24:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionCheckMoveAwayFromLocation(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x394, ".\\cgameobject_ai.cpp", "Only creatures can run ActionCheckMoveAwayFromLocation");
                }
                break;

            case 3:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionCheckMoveAwayFromObject(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x39f, ".\\cgameobject_ai.cpp", "Only creatures can run ActionCheckMoveAwayFromObject");
                }
                break;

            case 8:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionCheckMoveToObjectRadius(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x3aa, ".\\cgameobject_ai.cpp", "Only creatures can run ActionCheckMoveToObjectRadius");
                }
                break;

            case 11:
                nResult = ActionType11(pAction);
                break;

            case 20:
                nResult = ActionType20(pAction);
                break;

            case 28:
                if (uObjType == 5) {
                    pAction->m_bActive = 1;
                    m_pOwner->AsPlayer()->m_nDriveState = 1;
                    if (GetOrientationLock() != g_oidInvalid) {
                        SetOrientationLock(g_oidInvalid);
                    }
                    nResult = 1;
                } else {
                    g_pExoBase->m_pDebug->Warning(0x3c3, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Only player creatures can run ActionDrive");
                }
                break;

            case 18:
                nResult = ActionType18(pAction);
                break;

            case 23:
                nResult = ActionType23(pAction);
                break;

            case 26:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionJumpToObject(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x3d6, ".\\cgameobject_ai.cpp", "Only creatures can run ActionJumpToObject");
                }
                break;

            case 1:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionJumpToPoint(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x3e1, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Only creatures can run ActionJumpToPoint");
                }
                break;

            case 22:
                nResult = ActionType22(pAction);
                break;

            case 5:
                if (uObjType == 2 || uObjType == 5) {
                    pAction->m_bActive = 1;
                    nResult = m_pOwner->AsCreature()->ActionMoveToPoint(pAction);
                    m_pOwner->AsCreature()->m_bMoving = 1;
                } else {
                    g_pExoBase->m_pDebug->Warning(0x3f2, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Only creatures can run ActionMoveToPoint");
                }
                break;

            case 32:
                if (uObjType == 2 || uObjType == 5) {
                    pAction->m_bActive = 1;
                    nResult = m_pOwner->AsCreature()->ActionMoveToPointDirect(pAction);
                    m_pOwner->AsCreature()->m_bMoving = 1;
                }
                break;

            case 10:
                nResult = ActionType10(pAction);
                break;

            case 21:
                nResult = ActionType21(pAction);
                break;

            case 15:
                nResult = ActionType15(pAction);
                break;

            case 6:
                pAction->m_bActive = 1;
                nResult = ActionType06(pAction);
                break;

            case 2:
                nResult = 3;
                break;

            case 12:
                nResult = ActionType12(pAction);
                break;

            case 25:
                if (uObjType == 2 || uObjType == 5) {
                    pAction->m_bActive = 1;
                    nResult = m_pOwner->AsCreature()->ActionRandomWalk(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x420, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Only creatures can run ActionRandomWalk");
                }
                break;

            case 16:
                nResult = ActionType16(pAction);
                break;

            case 17:
                nResult = ActionType17(pAction);
                break;

            case 13:
                nResult = ActionType13(pAction);
                break;

            case 19:
                nResult = ActionType19(pAction);
                break;

            case 14:
                pAction->m_bActive = 1;
                nResult = ActionType14(pAction);
                break;

            case 30:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionFollowCreature(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x440, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Only creatures can run ActionFollowCreature");
                }
                break;

            case 31:
                if (uObjType == 2 || uObjType == 5) {
                    nResult = m_pOwner->AsCreature()->ActionCheckFollowCreature(pAction);
                } else {
                    g_pExoBase->m_pDebug->Warning(0x44b, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Only creatures can run ActionCheckFollowCreature");
                }
                break;

            default:
                g_pExoBase->m_pDebug->Assert(0x450, ".\\cgameobject_ai.cpp", "CGameObject_AI::RunActions: Unrecognised AI Action");
                break;
            }

            m_pCurrentAction = 0;
            g_pAppManager->m_pActionTracker->m_nLastActionID = nActionID;

            if (nResult == 1) {
                m_ActionQueue.PushFront(pAction);
            } else {
                if (GetOrientationLock() != g_oidInvalid) {
                    g_pExoBase->m_pDebug->WriteLog("ORIENTATION LOCK: RunActions unlock %x (was %x)\n",
                        m_pOwner->m_oidObject.m_uID, GetOrientationLock().m_uID);
                    SetOrientationLock(g_oidInvalid);
                }
                delete pAction;
                m_uActionStartDay = 0;
                m_uActionStartTime = 0;
            }
        }

        if (nResult == 1 ||
            (g_pExoBase->m_pTimer->GetCurrentTime() - uStartTick) > 1000 ||
            nActionID == 1 || nActionID == 26 || nActionID == 5 || nActionID == 28) {
            bStop = 1;
        }

        if (m_ActionQueue.m_pHead == 0) {
            if (m_pOwner->AsPlayer() != 0 && m_pOwner->AsPlayer()->m_nDriveState == 2) {
                m_pOwner->AsPlayer()->m_nDriveState = 0;
            }
            break;
        }
    } while (!bStop);

    if (m_ActionQueue.m_uCount > 0x4b) {
        if (m_ActionQueue.m_uCount > 0x1f4) {
            int bKeepCleaning = 1;
            while (m_ActionQueue.m_pHead != 0 && bKeepCleaning == 1) {
                CAIAction* pAct = m_ActionQueue.PopHead();
                if (CanDiscardAction(pAct, 1) == 1) {
                    delete pAct;
                } else {
                    bKeepCleaning = 0;
                    m_ActionQueue.PushFront(pAct);
                }
            }
            if (m_ActionQueue.m_uCount > 0x3e8) {
                while (m_ActionQueue.m_pHead != 0) {
                    CAIAction* pAct = m_ActionQueue.PopHead();
                    delete pAct;
                }
            }
        }
    }
}
