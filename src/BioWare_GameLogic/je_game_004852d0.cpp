// Function: je_game_004852d0
// Address:  0x004852d0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:11:16.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004852d0
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Trigger & Object Target Queries (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandGetTriggerTarget(int nCommandId, int nNumParams) implements an NWScript command that resolves the calling script's owner object, casts it via virtual +0x3c (AsTrigger), retrieves its linked target object handle at +0x3c4, and pushes that object ID (or OBJECT_INVALID) onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CVirtualMachineCommands*; offset +0x08 holds CObjectHandle m_hCallerObject (OBJECT_SELF).
 * - g_pAppManager (0x76c924): +0x9c holds CVirtualMachine* (StackPushObject at 0x694cf0); +0xa0 holds CGameEngine* (GetGameObjectPtr at 0x461950).
 * - CGameObject: vtable +0x3c (index 15) returns CTriggerObject*; offset +0x3c4 stores CObjectHandle m_hTargetObject.
 * - nCommandId, nNumParams: standard NWScript command dispatch arguments (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResultId = 0xffffffff (OBJECT_INVALID) and looks up pObj = g_pAppManager->GetGameEngine()->GetGameObjectPtr(&hLookup).
 * 2. If pObj is non-NULL and pObj->AsTrigger() is non-NULL, copies pObj->AsTrigger()->m_hTargetObject into a scoped CObjectHandle hTarget via self-assignment-guarded operator= and extracts hTarget.m_nId into nResultId.
 * 3. Pushes nResultId via pVM->StackPushObject(nResultId) and returns 0 on success or -99 on stack push failure.
 * 
 * Edge Cases & Modding Notes:
 * - Returns OBJECT_INVALID cleanly if the calling object does not exist or is not a trigger/door object implementing virtual +0x3c.
 * - Compiler codegen: scoping hLookup before the `if` allows hTarget to reuse the single 4-byte `push ecx` stack slot, and because hTarget does not escape, MSVC 7.1 eliminates the write-back in `if (this != &rhs)` to emit `cmp ecx,eax; je; mov eax,[eax]; jmp; mov eax,[esp+0xc]; mov edi,eax` across all 45 instructions verbatim.
 */

struct CObjectHandle {
    unsigned long m_nId;

    CObjectHandle() {}
    CObjectHandle(unsigned long id) : m_nId(id) {}

    CObjectHandle& operator=(const CObjectHandle& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

struct CTriggerObject {
    unsigned char m_pad00[0x3c4];
    CObjectHandle m_hTargetObject;
};

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual CTriggerObject* AsTrigger() = 0;
};

class CVirtualMachine {
public:
    int StackPushObject(unsigned long nId);
};

class CGameEngine {
public:
    CGameObject* GetGameObjectPtr(const CObjectHandle* pHandle);
    CGameObject* GetGameObject(CObjectHandle hObj) {
        return GetGameObjectPtr(&hObj);
    }
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameEngine* m_pGameEngine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    CObjectHandle m_hCallerObject;

    int ExecuteCommandGetTriggerTarget(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandGetTriggerTarget(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    unsigned long nResultId = 0xffffffffu;

    CGameObject* pObj;
    {
        CObjectHandle hLookup = m_hCallerObject;
        pObj = g_pAppManager->GetGameEngine()->GetGameObjectPtr(&hLookup);
    }
    if (pObj != 0 && pObj->AsTrigger() != 0) {
        CObjectHandle hTarget;
        hTarget = pObj->AsTrigger()->m_hTargetObject;
        nResultId = hTarget.m_nId;
    }

    if (!pVM->StackPushObject(nResultId)) {
        return -99;
    }
    return 0;
}
