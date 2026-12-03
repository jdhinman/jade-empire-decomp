// Function: je_game_004817e0
// Address:  0x004817e0 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:04:30.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004817e0
/*
 * Notes:
 * NWScript virtual machine command handler implementing GetArea(object oTarget). It initializes the result object ID to OBJECT_INVALID (0xFFFFFFFF), pops the target object ID from the VM stack (returning error -100 on underflow), and resolves the CGameObject through g_pEngine->m_pObjMgr (+0xA0). If the object is valid and non-null, it checks vtable+0xA8 (IsAreaObject): when equal to 1 it calls GetArea() (0x004D8180) and reads the area object ID at +0x08; otherwise it checks vtable+0x2C (IsArea) and returns the object own ID at +0x08 if it is already an area. Finally it pushes the resulting object ID onto the VM stack (returning -99 on push failure) and returns 0. Script modders can note that passing an area object to GetArea returns the area itself.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    ~CExoString();
};

struct CGameObject {
    int32_t m_n04;
    uint32_t m_oId;

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual int32_t IsArea();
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
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual int32_t IsAreaObject();

    CGameObject* GetArea();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pId);
    int32_t StackPushObject(uint32_t oId);
};

struct CObjectMgr {
    uint8_t GetGameObject(const uint32_t& rId, CGameObject** ppObj);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CObjectMgr* m_pObjMgr;
};

extern CEngine* g_pEngine;
extern uint8_t g_nObjValid;

struct CScriptCommands {
    int32_t ExecuteCommandGetArea(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandGetArea(int32_t nCommandId, int32_t nParameters) {
    CExoString sUnused;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    uint32_t oTarget;
    uint32_t oArea = 0xffffffff;
    if (!pVM->StackPopObject(&oTarget)) {
        return -100;
    }
    CGameObject* pObj;
    uint32_t oId = oTarget;
    CObjectMgr* pObjMgr = g_pEngine->m_pObjMgr;
    if (pObjMgr->GetGameObject(oId, &pObj) == g_nObjValid && pObj != 0) {
        if (pObj->IsAreaObject() == 1) {
            CGameObject* pArea = pObj->GetArea();
            if (pArea != 0) {
                oArea = pArea->m_oId;
            }
        } else if (pObj->IsArea() != 0) {
            oArea = pObj->m_oId;
        }
    }
    if (!pVM->StackPushObject(oArea)) {
        return -99;
    }
    return 0;
}
