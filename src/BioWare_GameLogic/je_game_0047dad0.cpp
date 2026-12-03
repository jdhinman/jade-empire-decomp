// Function: je_game_0047dad0
// Address:  0x0047dad0 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:27:25.542Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047dad0
/*
 * Notes:
 * This NWScript command handler queries a named integer attribute or state value on a creature object. It pops a 32-bit object ID via CVirtualMachine::StackPopObject, looks up the CGameObj* via g_pEngine->GetSubA0()->GetGameObj (checking the return byte against g_bObjOk), and casts to a creature via virtual slot +0x3c (AsCreature). If valid, it pops a CExoString key via StackPopString, calls pCreature->QueryInt(sStr.CStr()), and pushes the integer result onto the VM stack via StackPushInt (returning 0 on success or -99 on stack push failure). Missing or non-creature targets return 0; stack pop failures return -100.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
    const char* CStr() const;
};

struct CCreature {
    int32_t QueryInt(const char* szName);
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
    virtual CCreature* AsCreature();
};

extern uint8_t g_bObjOk;

struct CSubA0 {
    uint8_t GetGameObj(const uint32_t& id, CGameObj** ppOut);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPushInt(int32_t nVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CVirtualMachine* GetVM() { return m_pVM; }
    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CExoString sStr;
    uint32_t oid;
    CGameObj* pObj;
    int32_t nRet;
    CVirtualMachine* pVM = g_pEngine->GetVM();
    if (pVM->StackPopObject(&oid)) {
        uint32_t oidCopy = oid;
        if (g_pEngine->GetSubA0()->GetGameObj(oidCopy, &pObj) == g_bObjOk && pObj->AsCreature() != 0) {
            if (pVM->StackPopString(&sStr)) {
                int32_t nRes = pObj->AsCreature()->QueryInt(sStr.CStr());
                nRet = pVM->StackPushInt(nRes) ? 0 : -99;
            } else {
                nRet = -100;
            }
        } else {
            nRet = 0;
        }
    } else {
        nRet = -100;
    }
    return nRet;
}
