// Function: je_game_004828b0
// Address:  0x004828b0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:19:39.092Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004828b0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's NWScript command implementer (`CVirtualMachineCmdImplementer::ExecuteCommandGetAssociatedObject` in `BioWare_GameLogic.cpp`). Resolves a creature's linked parent/owner object ID (or falls back to its secondary ID or `OBJECT_SELF`) and pushes the resulting object ID onto the NWScript virtual machine stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CVirtualMachineCmdImplementer*` in `ecx` (preserved in `ebx`); `(int nCommandId, int nParameters)` on stack (`ret 0x8`).
 * - `+0x08` (`m_nObjectSelfId`, `unsigned int`): `OBJECT_SELF` identifier for the currently running script.
 * - `g_pAppManager` (`0x76c924`): `+0x9c` = `m_pVirtualMachine` (`StackPushObject` at `0x694cf0`), `+0xa0` = `m_pClientExoApp` (`GetGameObject(unsigned int*)` at `0x461950`).
 * - `CGameObject` virtual slot `+0x7c`: `AsCreature()` returning `CCreatureObject*`, which holds `m_pParentInfo` at `+0x74` (`m_nLinkedObjectId` at `+0x64`) and `m_nFallbackObjectId` at `+0x98`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResultId = 0xFFFFFFFF` (`OBJECT_INVALID`) and fetches `pObj = GetGameObject(&nSelfId)`.
 * 2. If `pObj != 0`: if `pObj->AsCreature() != 0`, selects `m_pParentInfo->m_nLinkedObjectId` when `m_pParentInfo != 0` or `m_nFallbackObjectId` otherwise, substituting `m_nObjectSelfId` if still `0xFFFFFFFF`; if `AsCreature() == 0`, sets `nResultId = m_nObjectSelfId`.
 * 3. Pushes `nResultId` via `pVM->StackPushObject(nResultId)` and returns `0` on success or `-99` (`0xffffff9d`) on push failure.
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 folds `if (!StackPushObject(...)) return -99; return 0;` branchlessly into `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` (`-99`).
 */

class CParentObjectInfo {
public:
    unsigned char m_pad00[0x64];
    unsigned int m_nLinkedObjectId;
};

class CCreatureObject {
public:
    unsigned char m_pad00[0x74];
    CParentObjectInfo* m_pParentInfo;
    unsigned char m_pad78[0x20];
    unsigned int m_nFallbackObjectId;
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual CCreatureObject* AsCreature();
};

class CClientExoAppInternal {
public:
    CGameObject* GetGameObject(unsigned int* pnObjectId);
};

class CVirtualMachine {
public:
    int StackPushObject(unsigned int nObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    unsigned char m_pad00[8];
    unsigned int m_nObjectSelfId;

    int ExecuteCommandGetAssociatedObject(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetAssociatedObject(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nSelfId = m_nObjectSelfId;
    CClientExoAppInternal* pApp = g_pAppManager->m_pClientExoApp;
    unsigned int nResultId = 0xFFFFFFFF;
    CGameObject* pObj = pApp->GetGameObject(&nSelfId);
    if (pObj != 0) {
        if (pObj->AsCreature() != 0) {
            CCreatureObject* pCreature = pObj->AsCreature();
            if (pCreature->m_pParentInfo != 0) {
                nResultId = pCreature->m_pParentInfo->m_nLinkedObjectId;
            } else {
                nResultId = pCreature->m_nFallbackObjectId;
            }
            if (nResultId == 0xFFFFFFFF) {
                nResultId = m_nObjectSelfId;
            }
        } else {
            nResultId = m_nObjectSelfId;
        }
    }
    if (!pVM->StackPushObject(nResultId)) {
        return -99;
    }
    return 0;
}
