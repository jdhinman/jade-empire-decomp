// Function: je_game_0047deb0
// Address:  0x0047deb0 (418 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:23:43.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047deb0
/*
 * Notes:
 * Implements CNWVirtualMachineCommands::ExecuteCommandCheckCreatureCondition, an NWScript built-in command handler that evaluates a named script condition on a creature object with an optional target object ID.
 * 
 * Parameters & Layout:
 * - __thiscall on CNWVirtualMachineCommands taking (int nCommandId, int nParameters) with callee stack cleanup (ret 0x8); nParameters is checked against 3 to decide whether to pop the optional target object ID.
 * - Accesses CVirtualMachine* from g_pExoBase at +0x9C and CGameObjectArray* via g_pExoBase->GetObjectArray() at +0xA0.
 * - Uses a 12-byte CExoStringEx local sName (EH-guarded, sub esp, 0x1C) and calls virtual CGameObject::AsCreature() at vtable +0x3C.
 * 
 * Algorithm & Side Effects:
 * - Pops oidObject via StackPopObject; returns -100 (stack underflow) on failure.
 * - Looks up oidObject in CGameObjectArray::GetGameObject and checks the return code against g_nObjectArraySuccess and that pObj->AsCreature() is non-null.
 * - Valid creature path: pops sName via StackPopString (returning -100 on failure), initializes oidTarget to g_oidInvalid (0xFFFFFFFF), optionally pops oidTarget when nParameters >= 3, calls pObj->AsCreature()->EvaluateScriptCondition(sName.CStr(), oidTarget, 0), and pushes (nResult == 1 ? 1 : 0) via StackPushInteger (returning 0 on success or -99 on stack overflow).
 * - Invalid/non-creature path: consumes sName and oidTarget from the VM stack (returning -100 if either fails), pushes 0 (returning -99 on failure), and returns 0.
 * 
 * Compiler Notes:
 * - Positive if/else nesting with local nRet reproduces the exact placement of the inline -99/-100 epilogues and the final shared mov esi,-100 / return nRet tail.
 */

#include "je_common.h"

class CExoStringEx : public CExoString {
public:
    int m_nMemoryPool;

    CExoStringEx();
    ~CExoStringEx();
    char* CStr();
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* poidValue);
    int StackPopString(CExoStringEx* psValue);
    int StackPushInteger(int nValue);
};

class CGameCreature {
public:
    int EvaluateScriptCondition(const char* sName, uint32_t oidTarget, int nFlags);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CGameCreature* AsCreature();
};

class CGameObjectArray {
public:
    unsigned char GetGameObject(uint32_t* poidObject, CGameObject** ppObject);
};

struct CExoBase {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CExoBase* g_pExoBase;
extern unsigned char g_nObjectArraySuccess;
extern uint32_t g_oidInvalid;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandCheckCreatureCondition(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandCheckCreatureCondition(int nCommandId, int nParameters) {
    CExoStringEx sName;
    CVirtualMachine* pVM = g_pExoBase->m_pVirtualMachine;

    int nRet;
    uint32_t oidObject;
    uint32_t oidTarget;
    if (pVM->StackPopObject(&oidObject)) {
        uint32_t oidLookup = oidObject;
        CGameObject* pObj;
        if (g_pExoBase->GetObjectArray()->GetGameObject(&oidLookup, &pObj) == g_nObjectArraySuccess
            && pObj->AsCreature() != 0)
        {
            if (pVM->StackPopString(&sName)) {
                oidTarget = g_oidInvalid;
                if (nParameters >= 3) {
                    pVM->StackPopObject(&oidTarget);
                }
                int nResult = pObj->AsCreature()->EvaluateScriptCondition(sName.CStr(), oidTarget, 0);
                nRet = pVM->StackPushInteger(nResult == 1 ? 1 : 0) ? 0 : -99;
            } else {
                nRet = -100;
            }
        } else {
            if (!pVM->StackPopString(&sName) || !pVM->StackPopObject(&oidTarget)) {
                return -100;
            }
            if (!pVM->StackPushInteger(0)) {
                return -99;
            }
            nRet = 0;
        }
    } else {
        nRet = -100;
    }
    return nRet;
}
