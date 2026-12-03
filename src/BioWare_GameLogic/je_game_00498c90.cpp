// Function: je_game_00498c90
// Address:  0x00498c90 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:37:08.163Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498c90
/*
 * Notes:
 * CScriptCmds::ExecuteCommand (0x00498c90, 241 bytes) is an NWScript command handler (ret 0x8) that pops a string and a 3D vector from g_pEngine->m_pVM (+0x9c). It default-constructs a 12-byte CExoString sArg (EH state 0) and zero-initializes a 12-byte CVector3 vPos, popping them via StackPopString (0x00694af0) and StackPopVector (0x006949f0); if either pop fails, it destroys sArg and returns -100 (0xffffff9c). On success it checks whether g_pEngine->m_pSubA0 (+0xa0)->m_nCount1EC (+0x1ec, unsigned) is greater than 0, and if so calls pSub->AddPoint(sArg, vPos) (0x00425970) passing sArg by const reference and vPos by value. Finally it destroys sArg and returns 0. Modders invoking this command should ensure the target subsystem at +0xa0 is active (m_nCount1EC > 0) or the call silently becomes a no-op.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
};

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CSubA0 {
    char m_pad0[0x1ec];
    uint32_t m_nCount1EC;

    void AddPoint(const CExoString& sName, CVector3 vPos);
};

struct CVirtualMachine {
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPopVector(CVector3* pOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CExoString sArg;
    CVector3 vPos;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    if (!pVM->StackPopString(&sArg) || !pVM->StackPopVector(&vPos)) {
        return -100;
    }
    CSubA0* pSub = g_pEngine->m_pSubA0;
    if (pSub->m_nCount1EC > 0) {
        pSub->AddPoint(sArg, vPos);
    }
    return 0;
}
