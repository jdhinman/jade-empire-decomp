// Function: je_game_00494630
// Address:  0x00494630 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:36:33.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494630
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetObjectStateValue (VA 0x00494630, 144 bytes, BioWare_GameLogic.cpp) is a BioWare NWScript VM command handler that pops an object ID and an integer value from the VM stack, resolves the game object, casts it via virtual slot 12 (+0x30), verifies its internal state pointer at +0x54 is non-null, and writes the integer to field +0x58.
 * 
 * Globals, interfaces, and offsets:
 * - g_pClientExoApp (0x0076c924): pointer to CClientExoApp; +0x9C holds CVirtualMachine* m_pVirtualMachine and +0xA0 holds CGameObjectManager* m_pObjectManager.
 * - CVirtualMachine::StackPopObject (0x00694ca0) and CVirtualMachine::StackPopInteger (0x006948f0): pop the two script arguments from the VM stack; if either returns 0, the command returns -100 (0xFFFFFF9C, VM stack underflow error).
 * - CGameObjectManager::GetGameObject (0x00461950): takes const CObjectId& (implicit 4-byte wrapper constructed on the stack from oidTarget) and returns CGameObject*.
 * - CGameObject vtable slot 12 (+0x30): AsSubObject() dynamic cast returning CGameSubObject*.
 * - CGameSubObject +0x54 (m_pStateData, void*): must be non-null before updating +0x58 (m_nStateValue, int32_t).
 * 
 * Compiler codegen notes:
 * Separating the two StackPop checks keeps the -100 early-return epilogue inline, calling the inline CClientExoApp::GetObjectManager() getter aligns the ECX/EDX register allocation for GetGameObject, and calling the inline CGameSubObject::SetStateValue(nValue) setter causes MSVC 7.1 (/O2) to load nValue into EDI before the third AsSubObject() virtual call, matching all 51 instructions with zero stack delta.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

class CGameSubObject {
public:
    uint8_t m_pad00[0x54];
    void* m_pStateData;
    int32_t m_nStateValue;

    inline void SetStateValue(int32_t nVal) {
        m_nStateValue = nVal;
    }
};

class CGameObject {
public:
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Reserved8() = 0;
    virtual void Reserved9() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual CGameSubObject* AsSubObject() = 0;
};

class CGameObjectManager {
public:
    CGameObject* GetGameObject(const CObjectId& oidObject);
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pnValue);
    int32_t StackPopObject(uint32_t* poidValue);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjectManager;

    inline CGameObjectManager* GetObjectManager() {
        return m_pObjectManager;
    }
};

extern CClientExoApp* g_pClientExoApp;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetObjectStateValue(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandSetObjectStateValue(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget;
    int32_t nValue;

    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameObject* pObject = g_pClientExoApp->GetObjectManager()->GetGameObject(oidTarget);
    if (pObject != 0 &&
        pObject->AsSubObject() != 0 &&
        pObject->AsSubObject()->m_pStateData != 0) {
        pObject->AsSubObject()->SetStateValue(nValue);
    }

    return 0;
}
