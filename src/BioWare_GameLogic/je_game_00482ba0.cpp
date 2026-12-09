// Function: je_game_00482ba0
// Address:  0x00482ba0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:44:07.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482ba0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCurrentAction implements the NWScript VM command that pops an object handle and pushes the action ID of the last consecutive action in the front group of that object's action queue (or 0 if none).
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, unused `nCmdId`/`nNumParams`): `CNWVirtualMachineCommands*`.
 * - `g_pGameApp` (`0x76c924`): provides `CVirtualMachine* m_pVirtualMachine` (+0x9C, cached in `ebp`) and `CGameObjectManager* m_pObjMgr` (+0xA0).
 * - `CGameObject`: exposes virtual `GetActionQueue()` at slot 31 (`+0x7C`), returning a `CActionQueue*` containing `CActionLinkedList m_listActions` at `+0x14`.
 * - `CActionNode`: holds `int m_nActionId` at `+0x0` and `unsigned short m_nGroupId` at `+0x64`.
 * 
 * Algorithm and Side Effects:
 * 1. Pops `nObjId` via `pVM->StackPopObject(&nObjId)` (`0x694ca0`), returning `-100` (`0xffffff9c`) on underflow.
 * 2. Resolves `pObj = g_pGameApp->GetObjMgr()->GetGameObject(CObjectID(nObjId))` (`0x461950`).
 * 3. If `pObj` and `pObj->GetActionQueue()` are non-null, reads `pAction = pList->GetHead()` and `pPos = pList->GetHeadPos()`. If `pAction` is non-null, records `nGroup = pAction->m_nGroupId` and walks forward with `pList->GetNext(pPos)` (`0x654bc0`) while `pAction->m_nGroupId == nGroup`, updating `nResult = pAction->m_nActionId`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)` (`0x694940`), returning `0` on success or `-99` (`0xffffff9d`) on stack overflow.
 * 
 * Edge Cases and Compiler Details:
 * - Passing temporary `CObjectID(nObjId)` allows `pPos` to share the 4-byte stack slot (keeping an 8-byte frame), and calling `GetHead()` before `GetHeadPos()` reproduces the exact `test ecx, ecx; jne; xor eax, eax; jmp; mov eax, [ecx+0x8]; test eax, eax; mov [esp+0x10], ecx` sequence.
 */

struct CObjectID {
    unsigned int m_id;
    CObjectID(unsigned int id) : m_id(id) {}
};

struct CActionNode {
    int m_nActionId;
    unsigned char m_pad04[0x60];
    unsigned short m_nGroupId;
};

struct CActionListNode {
    CActionListNode* m_pNext;
    CActionListNode* m_pPrev;
    CActionNode* m_pAction;
};

struct CActionLinkedList {
    CActionListNode* m_pHead;

    CActionListNode* GetHeadPos() { return m_pHead; }
    CActionNode* GetHead() {
        if (!m_pHead) {
            return 0;
        }
        return m_pHead->m_pAction;
    }
    CActionNode* GetNext(CActionListNode*& pPos);
};

struct CActionQueue {
    unsigned char m_pad00[0x14];
    CActionLinkedList m_listActions;
};

struct CGameObject {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CActionQueue* GetActionQueue(); // +0x7C (slot 31)
};

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOutId);
    int StackPushInteger(int nVal);
};

struct CGameObjectManager {
    CGameObject* GetGameObject(const CObjectID& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjMgr;
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetCurrentAction(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCurrentAction(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    unsigned int nObjId;
    int nResult = 0;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetObjMgr()->GetGameObject(CObjectID(nObjId));
    if (pObj && pObj->GetActionQueue()) {
        CActionLinkedList* pList = &pObj->GetActionQueue()->m_listActions;
        if (pList) {
            CActionNode* pAction = pList->GetHead();
            CActionListNode* pPos = pList->GetHeadPos();
            if (pAction) {
                unsigned short nGroup = pAction->m_nGroupId;
                while (pAction) {
                    if (pAction->m_nGroupId != nGroup) {
                        break;
                    }
                    nResult = pAction->m_nActionId;
                    pAction = pList->GetNext(pPos);
                }
            }
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
