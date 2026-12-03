// Function: je_game_0047dbc0
// Address:  0x0047dbc0 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:01:16.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047dbc0
/*
 * Notes:
 * NWScript built-in command handler returning a string property (such as a name or tag) for a game object. It pops a 32-bit object ID from the virtual machine stack (g_pEngine->m_pVM at +0x9c via je_crt_00694ca0), returning error code -100 (0xffffff9c) on stack underflow. Otherwise, it wraps the ID in a CId value and queries the game object array at g_pEngine->m_pSubA0 (+0xa0) via je_game_004610b0. When the lookup matches the success status byte and virtual slot +0x3c on the resolved object returns a non-null subtype pointer, it calls je_crt_004a9090 on that subtype to fetch the CExoString and pushes it via je_crt_00694b40, returning 0 on success or -99 (0xffffff9d) on push failure. If the object is invalid or fails the +0x3c subtype check, it pushes a default-constructed empty CExoString (je_crt_00653480 / je_render_005a1a50) instead. Modders writing NWScript scripts can rely on this command safely returning an empty string rather than failing when passed OBJECT_INVALID or an unsupported object type.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

struct CId {
    uint32_t m_nVal;
    CId(uint32_t n) : m_nVal(n) {}
};

struct CSubObj {
    const CExoString& GetName();
};

struct CGameObj {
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
    virtual CSubObj* V3C();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pId);
    int32_t StackPushString(const CExoString& sVal);
};

struct CSubA0 {
    uint8_t GetGameObject(const CId& id, CGameObj** ppObj);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;
extern uint8_t g_nStatusOk;

struct CScriptCmds {
    int32_t ExecuteCommandGetName(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandGetName(int32_t nCmdId, int32_t nNumParams) {
    CExoString sUnused;
    uint32_t nObjId;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    int32_t nRet = 0;
    if (pVM->StackPopObject(&nObjId)) {
        CGameObj* pObj;
        CId idObj(nObjId);
        CSubA0* pSubA0 = g_pEngine->m_pSubA0;
        if (pSubA0->GetGameObject(idObj, &pObj) == g_nStatusOk && pObj->V3C() != 0) {
            nRet = pVM->StackPushString(pObj->V3C()->GetName()) ? 0 : -99;
        } else {
            if (!pVM->StackPushString(CExoString())) {
                nRet = -99;
            }
        }
    } else {
        nRet = -100;
    }
    return nRet;
}
