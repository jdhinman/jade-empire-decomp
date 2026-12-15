// Function: je_game_00490df0
// Address:  0x00490df0 (497 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:42:38.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490df0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandRemoveEffect(int nCommandId, int nParameters) (BioWare Aurora NWScript VM command handler, BioWare_GameLogic.cpp).
 * 
 * Role & Parameters:
 * Implements the NWScript RemoveEffect action handler (__thiscall, 2 stack args: nCommandId, nParameters). Pops the target object ID via CVirtualMachine::StackPopObject and an effect engine structure (type 0) via StackPopEngineStructure from g_pApp->m_pVirtualMachine (+0x9c). If nParameters > 2, also pops an optional 2DA row index (nEffectRow, default -1) and tag string (CExoString sTag). Any failed stack pop returns -100 (0xffffff9c).
 * 
 * Algorithm & Side Effects:
 * Resolves oidTarget via g_pApp->GetObjectArray()->GetGameObject(CObjectID(oidTarget)) (+0xa0) and verifies the object is non-NULL and passes vtable+0x68 (IsValidTarget). If nEffectRow > 0, fetches 2DA index 6 from g_pRules->Get2DArrays()->GetTwoDimArray(6), reads integer columns "EffectID" and "Row" (reusing nParameters as the output int), selects nRow if positive or sTag.AsINT() otherwise, and locates the matching effect via pObject->GetEffectList()->FindEffect(nEffectId, nSubRow) (vtable+0x80). Removes the found or popped effect via CEffectList::RemoveEffect and returns 0.
 * 
 * Codegen:
 * Inline GetObjectArray() and Get2DArrays() accessors plus implicit CExoString conversion for 2DA column names reproduce exact MSVC 7.1 scratch register phase and ESI/EDI coloring.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* sSource);
    ~CExoString();
    int AsINT() const;
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

class CTwoDimArrays {
public:
    C2DA* GetTwoDimArray(int nIndex);
};

class CNWRules {
public:
    CTwoDimArrays* m_p2DArrays;
    CTwoDimArrays* Get2DArrays() { return m_p2DArrays; }
};

class CGameEffect;

class CEffectList {
public:
    CGameEffect* FindEffect(int nEffectId, int nRow);
    void RemoveEffect(CGameEffect* pEffect);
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
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual int IsValidTarget();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual CEffectList* GetEffectList();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPopEngineStructure(int nStructType, void** ppData);
    int StackPopInteger(int* pValue);
    int StackPopString(CExoString* pString);
};

struct CObjectID {
    unsigned int m_id;
    CObjectID(unsigned int id) : m_id(id) {}
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectID& oidObject);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() {
        return m_pObjectArray;
    }
};

extern CServerExoApp* g_pApp;
extern CNWRules* g_pRules;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandRemoveEffect(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandRemoveEffect(int nCommandId, int nParameters) {
    unsigned int oidTarget;
    void* pEffect = 0;
    int nEffectRow = -1;
    CExoString sTag;

    CVirtualMachine* pVM = g_pApp->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopEngineStructure(0, &pEffect)) {
        return -100;
    }
    if (nParameters > 2) {
        if (!pVM->StackPopInteger(&nEffectRow)) {
            return -100;
        }
        if (!pVM->StackPopString(&sTag)) {
            return -100;
        }
    }

    CGameObject* pObject = g_pApp->GetObjectArray()->GetGameObject(CObjectID(oidTarget));
    if (pObject != 0 && pObject->IsValidTarget()) {
        if (nEffectRow > 0) {
            int nEffectId = -1;
            C2DA* p2DA = g_pRules->Get2DArrays()->GetTwoDimArray(6);
            p2DA->GetINTEntry(nEffectRow, "EffectID", &nEffectId);
            nParameters = 0;
            p2DA->GetINTEntry(nEffectRow, "Row", &nParameters);
            int nSubRow = sTag.AsINT();
            if (nParameters > 0) {
                nSubRow = nParameters;
            }
            pEffect = pObject->GetEffectList()->FindEffect(nEffectId, nSubRow);
            if (pEffect != 0) {
                pObject->GetEffectList()->RemoveEffect((CGameEffect*)pEffect);
            }
        } else {
            if (pEffect != 0) {
                pObject->GetEffectList()->RemoveEffect((CGameEffect*)pEffect);
            }
        }
    }

    return 0;
}
