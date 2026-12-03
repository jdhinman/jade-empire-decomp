// Function: je_game_004855c0
// Address:  0x004855c0 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:58:12.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004855c0
/*
 * Notes:
 * NWScript virtual machine command handler implementing GetLocation(object oObject). It constructs a default 28-byte CLocation on the stack, pops the target object ID from the VM stack (returning error -100 on stack underflow), and resolves the object through the global engine object manager (+0xA0). If the lookup returns the valid-object status byte, the object pointer is non-null, and virtual method +0x5C confirms the object supports spatial location (e.g., an area/placeable/creature object), it invokes GetLocation() (0x004D8410) and copies the returned 7-dword CLocation into the local result. Finally it pushes the CLocation as VM engine structure type 2 (returning -99 on push failure) and returns 0 on success. Script modders and engine extenders can reference engine structure type 2 for CLocation and error codes -100/-99 for VM stack pop/push failures.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CLocation {
    int32_t m_data[7];

    CLocation();
    ~CLocation();
};

struct CGameObject {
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
    virtual int32_t AsObject();

    CLocation GetLocation();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pId);
    int32_t StackPushEngineStructure(int32_t nType, void* pStruct);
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
    int32_t ExecuteCommandGetLocation(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandGetLocation(int32_t nCommandId, int32_t nParameters) {
    CLocation loc;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    uint32_t oTarget;
    if (!pVM->StackPopObject(&oTarget)) {
        return -100;
    }
    CGameObject* pObj;
    uint32_t oId = oTarget;
    CObjectMgr* pObjMgr = g_pEngine->m_pObjMgr;
    if (pObjMgr->GetGameObject(oId, &pObj) == g_nObjValid) {
        if (pObj != 0 && pObj->AsObject() != 0) {
            loc = pObj->GetLocation();
        }
    }
    if (!pVM->StackPushEngineStructure(2, &loc)) {
        return -99;
    }
    return 0;
}
