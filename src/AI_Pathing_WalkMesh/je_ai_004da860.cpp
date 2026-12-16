// Function: je_ai_004da860
// Address:  0x004da860 (412 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:08:39.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da860
/*
 * Notes:
 * CNWSActionQueue::ClearAction (VA 0x004da860, Aurora_AI_Pathfinding.cpp) is a __thiscall (2 stack args, ret 0x8) action cleanup handler that tears down active action-specific state (doors, dialogs, animations, facing), releases any orientation lock with diagnostic logging, and optionally clears queue state fields.
 * 
 * Parameters & Return Value:
 * - pAction (esp+0x4): CActionNode* (m_nActionId at +0x00, m_bActive at +0x68). Returns 0 immediately if m_bActive == 0.
 * - bClearFlags (esp+0x8): if equal to 1, resets m_nField24 (+0x24) and m_nField28 (+0x28) to 0.
 * - Returns 1 on successful cleanup.
 * 
 * Switch Dispatch (indirect byte-index table at 0x004daa10 -> 5-entry jump table at 0x004da9fc, cases 5..28):
 * - case 28: if m_pOwner->AsDoor() (+0x28) is non-null, sets door state (+0x848) to 2.
 * - case 5: if m_pOwner->AsCreature() (+0x18) is non-null, stops the active dialog and clears its owner via g_pAppManager->m_pServer->m_pDialogMgr (0x0076c924 -> +0xa0 -> +0x1e0), then calls SetAnimation(8, 1.0f, 0, 0, 0).
 * - case 6: if AsCreature() is non-null, calls SetAnimation(0x139, 1.0f, 0, 0, 0).
 * - case 9: if AsCreature() is non-null, calls FacePoint(pCreature->m_vPosition, 1, 0, 360.0f) (VA 0x004bf770).
 * 
 * Orientation Lock Cleanup:
 * Copies m_oidOrientationLock (+0x54) via CObjectId::operator= (which includes a self-assignment guard this != &rhs), logs "ORIENTATION LOCK: ClearAction unlock %x (was %x)" via LogMessage (VA 0x00654070) if != g_oidInvalid (0x006e832c), and calls SetOrientationLock(g_oidInvalid) (VA 0x004d95c0).
 * 
 * Codegen Notes:
 * Matches 134/134 instructions (stack_delta=0) under MSVC 7.1 (/O2 /Ob2), including the exact 24-byte indirect switch table and the two CObjectId::operator= self-assignment checks.
 */

struct CVector {
    float x;
    float y;
    float z;
};

struct CObjectId {
    unsigned int m_id;

    inline CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
        return *this;
    }
};

extern const unsigned int g_oidInvalid;

struct CDialogManager {
    void StopDialog();
    void ClearDialogOwner(void* pDialogData);
};

struct CServerExoApp {
    unsigned char m_pad00[0x1e0];
    CDialogManager* m_pDialogMgr;
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServer;
};

struct CLogSystem {
    unsigned char m_pad00[0x08];
    void* m_pLogChannel;
};

extern CAppManager* g_pAppManager;
extern CLogSystem* g_pLogSystem;
extern void LogMessage(void* pChannel, const char* szFmt, ...);

struct CNWSDoor {
    unsigned char m_pad00[0x848];
    unsigned char m_nDoorState;
};

struct CNWSCreature {
    unsigned char m_pad00[0x50];
    CVector m_vPosition;
    unsigned char m_pad5c[0x3a4];
    unsigned char m_cDialogData[4];

    void SetAnimation(int nAnim, float fSpeed, int a3, int a4, int a5);
    void FacePoint(CVector vTarget, int bFlag, int a3, float fTurnSpeed);
};

struct CNWSObject {
    unsigned char m_pad04[0x04];
    unsigned int m_oidSelf;

    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual CNWSCreature* AsCreature() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual CNWSDoor* AsDoor() = 0;
};

struct CActionNode {
    int m_nActionId;
    unsigned char m_pad04[0x64];
    int m_bActive;
};

class CNWSActionQueue {
public:
    CNWSObject* m_pOwner;
    unsigned char m_pad04[0x20];
    int m_nField24;
    int m_nField28;
    unsigned char m_pad2c[0x28];
    CObjectId m_oidOrientationLock;

    void SetOrientationLock(unsigned int oid);
    int ClearAction(CActionNode* pAction, int bClearFlags);
};

int CNWSActionQueue::ClearAction(CActionNode* pAction, int bClearFlags) {
    if (pAction->m_bActive == 0) {
        return 0;
    }

    switch (pAction->m_nActionId) {
    case 28:
        if (m_pOwner->AsDoor() != 0) {
            m_pOwner->AsDoor()->m_nDoorState = 2;
        }
        break;
    case 5:
        if (m_pOwner->AsCreature() != 0) {
            g_pAppManager->m_pServer->m_pDialogMgr->StopDialog();
            g_pAppManager->m_pServer->m_pDialogMgr->ClearDialogOwner(&m_pOwner->AsCreature()->m_cDialogData);
            m_pOwner->AsCreature()->SetAnimation(8, 1.0f, 0, 0, 0);
        }
        break;
    case 6:
        if (m_pOwner->AsCreature() != 0) {
            m_pOwner->AsCreature()->SetAnimation(0x139, 1.0f, 0, 0, 0);
        }
        break;
    case 9:
        if (m_pOwner->AsCreature() != 0) {
            CNWSObject* pOwner = m_pOwner;
            CNWSCreature* pCreature = pOwner->AsCreature();
            pOwner->AsCreature()->FacePoint(pCreature->m_vPosition, 1, 0, 360.0f);
        }
        break;
    }

    CObjectId oidLock;
    oidLock = m_oidOrientationLock;
    if (oidLock.m_id != g_oidInvalid) {
        CObjectId oidPrev;
        oidPrev = m_oidOrientationLock;
        LogMessage(g_pLogSystem->m_pLogChannel, "ORIENTATION LOCK: ClearAction unlock %x (was %x)", m_pOwner->m_oidSelf, oidPrev.m_id);
        SetOrientationLock(g_oidInvalid);
    }

    if (bClearFlags == 1) {
        m_nField24 = 0;
        m_nField28 = 0;
    }

    return 1;
}
