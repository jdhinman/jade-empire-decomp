// Function: je_game_00487f50
// Address:  0x00487f50 (379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:35:07.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487f50
/*
 * Notes:
 * Role & Subsystem:
 * CNWVirtualMachineCommands::ExecuteCommandGetLocation(int nCommandId, int nParameters) implements the NWScript virtual machine command GetLocation() in BioWare_GameLogic.cpp. It constructs a CScriptLocation (position, orientation, area object ID) for the currently executing script object and pushes it onto the VM stack as engine structure type 2.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CNWVirtualMachineCommands* with m_bValidObjectRunScript (+0x04) and m_oidObjectRunScript (+0x08).
 * - nCommandId, nParameters ([esp+4], [esp+8], ret 0x8): Standard NWScript VM command dispatcher signature.
 * - CScriptLocation (28 bytes): Vector3 m_vPosition (+0x00), Vector3 m_vOrientation (+0x0c), uint32_t m_oidArea (+0x18), with constructor/destructor protected by SEH state 0.
 * - CAppManager: m_pVirtualMachine (+0x9c), m_pObjectManager (+0xa0).
 * - CGameObject vtable: AsGameObject (+0x18), GetItemHolder (+0x7c, m_oidOwner at +0x4c); methods GetArea (m_oidSelf at +0x08), GetPosition (by-value Vector3), GetOrientation (const Vector3&).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs CScriptLocation loc and initializes oidParent = OBJECT_INVALID.
 * 2. When m_bValidObjectRunScript == 1, looks up m_oidObjectRunScript via CObjectManager::GetObjectById and verifies AsGameObject() is non-NULL.
 * 3. Resolves owner ID via inline GetOwnerId() (falling back to OBJECT_INVALID if GetItemHolder() is NULL) and looks up pOwner. Uses pOwner->GetArea()->m_oidSelf if pOwner and its area exist, otherwise pObj->GetArea()->m_oidSelf.
 * 4. Copies pObj->GetPosition() and pObj->GetOrientation() into loc.
 * 5. Calls CVirtualMachine::StackPushEngineStructure(2, &loc); returns 0 on success or -99 (0xffffff9d) on stack push failure.
 * 
 * Compiler Notes:
 * MSVC 7.1 /O2 /EHsc allocates a 48-byte local frame for oidParent, oidTarget, the 12-byte GetPosition() return temporary, and the 28-byte CScriptLocation. Inlining GetOwnerId() and GetObjectManager() reproduces the exact single-store join and ecx/edx scheduling across all 112 instructions.
 */

#include "je_common.h"

struct CScriptLocation {
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
    uint32_t m_oidArea;

    CScriptLocation();
    ~CScriptLocation();
};

struct CAreaObject {
    unsigned char m_pad00[0x8];
    uint32_t m_oidSelf;
};

struct CItemHolder {
    unsigned char m_pad00[0x4c];
    uint32_t m_oidOwner;
};

extern uint32_t g_oidInvalid;
extern const uint32_t g_oidInvalidConst;

class CGameObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CGameObject* AsGameObject();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual CItemHolder* GetItemHolder();

    uint32_t GetOwnerId() {
        if (GetItemHolder()) {
            return GetItemHolder()->m_oidOwner;
        }
        return g_oidInvalidConst;
    }

    CAreaObject* GetArea();
    Vector3 GetPosition();
    const Vector3& GetOrientation();
};

class CObjectManager {
public:
    CGameObject* GetObjectById(const uint32_t& oidObject);
};

class CVirtualMachine {
public:
    int StackPushEngineStructure(int nStructureId, void* pStructure);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    CObjectManager* GetObjectManager() const { return m_pObjectManager; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x4];
    int m_bValidObjectRunScript;
    uint32_t m_oidObjectRunScript;

    int ExecuteCommandGetLocation(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetLocation(int nCommandId, int nParameters) {
    CScriptLocation loc;
    uint32_t oidParent = g_oidInvalid;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (m_bValidObjectRunScript == 1) {
        uint32_t oidTarget = m_oidObjectRunScript;
        CGameObject* pObj = g_pAppManager->GetObjectManager()->GetObjectById(oidTarget);
        if (pObj && pObj->AsGameObject()) {
            oidParent = pObj->GetOwnerId();

            CGameObject* pOwner = g_pAppManager->GetObjectManager()->GetObjectById(oidParent);
            if (pOwner) {
                if (pOwner->GetArea()) {
                    loc.m_oidArea = pOwner->GetArea()->m_oidSelf;
                }
            } else {
                if (pObj->GetArea()) {
                    loc.m_oidArea = pObj->GetArea()->m_oidSelf;
                }
            }

            loc.m_vPosition = pObj->GetPosition();
            loc.m_vOrientation = pObj->GetOrientation();
        }
    }

    if (!pVM->StackPushEngineStructure(2, &loc)) {
        return -99;
    }
    return 0;
}
