// Function: je_game_00487540
// Address:  0x00487540 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:46:44.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487540
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetPosition (0x00487540, 197 bytes) is an NWScript virtual machine command handler in BioWare's Aurora Engine scripting subsystem that looks up a game object by ID, queries its world position vector if available, and pushes the resulting 3D Vector onto the script stack.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nParameters), unused because arguments are retrieved from the VM stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) and g_pGameApp->m_pObjectManager (+0xa0).
 * - Resolves the popped 32-bit object ID via CObjectManager::GetGameObject(const CObjectID&, CGameObject**) (0x004610b0), comparing the returned status byte against global g_nObjectLookupSuccess (0x006e8470).
 * - Checks virtual slot 23 (+0x5c, HasPosition()) on CGameObject before calling CGameObject::GetPosition() (0x004123d0), which returns const Vector&.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a local 12-byte Vector vPosition initialized to (0.0f, 0.0f, 0.0f) and pops target object ID oidTarget via CVirtualMachine::StackPopObject (0x00694ca0); returns -100 if the pop fails.
 * 2. Resolves oidTarget into pObject; if lookup succeeds, pObject is non-null, and pObject->HasPosition() is non-zero, assigns vPosition = pObject->GetPosition(). Otherwise keeps the zero vector.
 * 3. Pushes vPosition by value via CVirtualMachine::StackPushVector (0x00694a70) and returns 0 on success or -99 on push failure.
 * 
 * Codegen Notes:
 * MSVC 7.1 eliminates the stack write for vPosition in the true branch, passing the three components directly in edx/ecx/eax across the branch merge into the 12-byte by-value parameter slot of StackPushVector, while reloading the zero-initialized local stack slots only on the fallback path.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual int HasPosition(); // +0x5c (slot 23)

    const Vector& GetPosition();
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
    int StackPushVector(Vector vValue);
};

struct CObjectManager {
    uint8_t GetGameObject(const CObjectID& oidObject, CGameObject** ppObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CObjectManager* m_pObjectManager;   // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;
extern uint8_t g_nObjectLookupSuccess;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetPosition(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetPosition(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    Vector vPosition;
    uint32_t oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObject;
    if (g_pGameApp->GetObjectManager()->GetGameObject(CObjectID(oidTarget), &pObject) == g_nObjectLookupSuccess &&
        pObject != 0 &&
        pObject->HasPosition()) {
        vPosition = pObject->GetPosition();
    }

    if (!pVM->StackPushVector(vPosition)) {
        return -99;
    }
    return 0;
}
