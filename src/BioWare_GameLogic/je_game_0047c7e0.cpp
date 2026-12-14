// Function: je_game_0047c7e0
// Address:  0x0047c7e0 (497 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:52:50.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c7e0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandPlayAnimation(int nCommandId, int nParameters) implements the NWScript ActionPlayAnimation / PlayAnimation VM command handler. It pops three mandatory parameters from g_pGameApp->m_pVirtualMachine (+0x9c): nAnimId (int), fSpeed (float), and fDuration (float), returning -100 (0xffffff9c) if any stack pop fails. When nCommandId equals 0x409, it pops an additional float fExtra (setting nExtraType = 2) and, if nParameters >= 5, an additional int nExtraInt (setting nExtraIntType = 1). If m_nObjectType (+0x04) is 1, it looks up the target CNWSObject via g_pGameApp->GetWorld()->GetObjectById(GetObjectId()) (+0xa0, m_ObjectId at +0x08), checks CanAcceptActions(), !IsDead() (vtable +0xa4), and !AsCreature()->IsIncapacitated() (vtable +0x18). For commands 0x12c or 0x409 it queues action 6 at the front via AddActionToFront; otherwise it appends via AddAction with group 0xffff, the popped arguments, and nFlag = 1, returning 0. Using inline GetWorld() and GetObjectId() matches MSVC 7.1's exact 0x20-byte frame and register allocation.
 */

struct CObjectId {
    unsigned int m_nBits;
};

class CNWSCreature {
public:
    int IsIncapacitated();
};

class CNWSObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05();
    virtual CNWSCreature* AsCreature();
    virtual void VFunc07(); virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10();
    virtual void VFunc11(); virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14();
    virtual void VFunc15(); virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18();
    virtual void VFunc19(); virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22();
    virtual void VFunc23(); virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26();
    virtual void VFunc27(); virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30();
    virtual void VFunc31(); virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34();
    virtual void VFunc35(); virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38();
    virtual void VFunc39(); virtual void VFunc40();
    virtual int IsDead();

    int CanAcceptActions();
    void AddAction(int nActionId, int nGroupId,
                   int t0, void* p0, int t1, void* p1, int t2, void* p2, int t3, void* p3,
                   int t4, void* p4, int t5, void* p5,
                   int t6, void* p6, int t7, void* p7, int t8, void* p8,
                   int t9, void* p9, int t10, void* p10, int t11, void* p11);
    void AddActionToFront(int nActionId, int nGroupId,
                          int t0, void* p0, int t1, void* p1, int t2, void* p2, int t3, void* p3,
                          int t4, void* p4, int t5, void* p5,
                          int t6, void* p6, int t7, void* p7, int t8, void* p8,
                          int t9, void* p9, int t10, void* p10, int t11, void* p11);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPopFloat(float* pOut);
};

class CWorldManager {
public:
    CNWSObject* GetObjectById(const CObjectId& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CWorldManager* m_pWorld;

    inline CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CNWSVirtualMachineCommands {
public:
    unsigned char m_pad00[0x04];
    int m_nObjectType;
    CObjectId m_ObjectId;

    inline CObjectId GetObjectId() const { return m_ObjectId; }
    int ExecuteCommandPlayAnimation(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandPlayAnimation(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nAnimId;
    float fSpeed;
    float fDuration;
    int nFlag;
    int nExtraType = 0;
    float* pExtraFloat = 0;
    float fExtra = 0.0f;
    int nExtraIntType = 0;
    int* pExtraInt = 0;
    int nExtraInt = 0;

    if (!pVM->StackPopInteger(&nAnimId)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fSpeed)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fDuration)) {
        return -100;
    }

    if (nCommandId == 0x409) {
        if (!pVM->StackPopFloat(&fExtra)) {
            return -100;
        }
        nExtraType = 2;
        pExtraFloat = &fExtra;
        if (nParameters >= 5) {
            if (!pVM->StackPopInteger(&nExtraInt)) {
                return -100;
            }
            nExtraIntType = 1;
            pExtraInt = &nExtraInt;
        }
    }

    if (m_nObjectType == 1) {
        CNWSObject* pObject = g_pGameApp->GetWorld()->GetObjectById(GetObjectId());
        if (pObject && pObject->CanAcceptActions() && !pObject->IsDead()) {
            if (!pObject->AsCreature() || !pObject->AsCreature()->IsIncapacitated()) {
                nFlag = 1;
                if (nCommandId == 0x12c || nCommandId == 0x409) {
                    pObject->AddActionToFront(6, 0xffff,
                        1, &nAnimId, 2, &fSpeed, 2, &fDuration, 1, &nFlag,
                        nExtraType, pExtraFloat, nExtraIntType, pExtraInt,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                } else {
                    pObject->AddAction(6, 0xffff,
                        1, &nAnimId, 2, &fSpeed, 2, &fDuration, 1, &nFlag,
                        nExtraType, pExtraFloat, nExtraIntType, pExtraInt,
                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                }
            }
        }
    }

    return 0;
}
