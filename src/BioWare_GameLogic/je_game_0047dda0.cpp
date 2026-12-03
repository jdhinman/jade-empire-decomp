// Function: je_game_0047dda0
// Address:  0x0047dda0 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:25:26.226Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047dda0
/*
 * Notes:
 * Shared NWScript built-in command handler servicing two adjacent string-getter opcodes (command IDs 0x1f and 0x20, such as first/last or primary/secondary object string attributes). It pops a 32-bit object ID from the virtual machine stack (g_pEngine->m_pVM at +0x9c via je_crt_00694ca0), returning -100 (0xffffff9c) on underflow. Otherwise, it wraps the ID in a CId value and queries g_pEngine->m_pSubA0 (+0xa0)->je_game_004610b0. If the status byte matches success and virtual downcast slot +0x3c returns a non-null subtype pointer, it switches on nCmdId: 0x1f calls je_anim_004a9010(1) on the subtype, 0x20 calls je_anim_004a9010(0), and any other ID assigns a fallback literal via je_crt_006537b0. The resulting CExoString is copied via je_crt_00653700 and pushed onto the VM stack via je_crt_00694b40, returning 0 on success or -99 (0xffffff9d) on push failure. If the object lookup or +0x3c check fails, it returns 0 without pushing a value, which modders should keep in mind when calling these opcodes on non-matching object types.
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
    CExoString& operator=(const CExoString& rhs);
    CExoString& operator=(const char* sz);
};

struct CId {
    uint32_t m_nVal;
    CId(uint32_t n) : m_nVal(n) {}
};

struct CSubObj {
    const CExoString& GetStr(int32_t nFlag);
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
    int32_t ExecuteCommandGetSubName(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandGetSubName(int32_t nCmdId, int32_t nNumParams) {
    CExoString sOut;
    uint32_t nObjId;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    int32_t nRet;
    if (pVM->StackPopObject(&nObjId)) {
        CGameObj* pObj;
        CId idObj(nObjId);
        CSubA0* pSubA0 = g_pEngine->m_pSubA0;
        if (pSubA0->GetGameObject(idObj, &pObj) == g_nStatusOk && pObj->V3C() != 0) {
            switch (nCmdId) {
                case 0x1f:
                    sOut = pObj->V3C()->GetStr(1);
                    break;
                case 0x20:
                    sOut = pObj->V3C()->GetStr(0);
                    break;
                default:
                    sOut = "";
                    break;
            }
            nRet = pVM->StackPushString(sOut) ? 0 : -99;
        } else {
            nRet = 0;
        }
    } else {
        nRet = -100;
    }
    return nRet;
}
