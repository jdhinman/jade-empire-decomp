// Function: je_res_00697360
// Address:  0x00697360 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:35:54.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697360
/*
 * Notes:
 * This is the core NWScript virtual machine bytecode execution driver (CVirtualMachine::ExecuteCode). It snapshots the call-stack depth m_nStackPtr1A8 (+0x1a8) and data-stack height m_stack190.m_nCount (+0x190), resets execution counters at +0x00/+0x04, writes a -1 return-address sentinel into m_aReturn1AC[nSavedSP], increments m_nStackPtr1A8, and runs ExecuteLoop over the active script frame m_aFrames20[m_nRecursion0C] (base +0x20, stride 0x28). If ExecuteLoop returns a negative VM error code or exits with an unbalanced call-stack pointer, it constructs a CExoString from the script name, invokes m_pCmds3B8->ReportError(&sName, -nRes) (vtable +0x10), unwinds the data stack back to nSavedStack via PopTo or direct count reset, and restores m_nStackPtr1A8.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szStr);
    ~CExoString();
    const char* CStr() const;
};

struct CScriptFrame {
    void* m_pCode;
    int32_t m_nSize;
    CExoString m_sName;
    char m_pad14[0x28 - 0x14];
};

struct CVMStack {
    int32_t m_nCount;
    char m_pad4[0x14];

    void PopTo(int32_t nCount);
};

struct CCmdHandler {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void ReportError(CExoString* pScriptName, int32_t nErrCode);
};

struct CVirtualMachine {
    int32_t m_nField00;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nRecursion0C;
    char m_pad10[0x10];
    CScriptFrame m_aFrames20[8];
    char m_pad160[0x190 - 0x160];
    CVMStack m_stack190;
    int32_t m_nStackPtr1A8;
    int32_t m_aReturn1AC[0x80];
    char m_pad3AC[0x3b8 - 0x3ac];
    CCmdHandler* m_pCmds3B8;

    int32_t ExecuteLoop(int32_t* pIP, void* pCode, int32_t nSize, int32_t nFlag);
    int32_t ExecuteCode(int32_t nIP);
};

int32_t CVirtualMachine::ExecuteCode(int32_t nIP) {
    int32_t nSavedSP = m_nStackPtr1A8;
    int32_t nSavedStack = m_stack190.m_nCount;
    m_nField00 = 0;
    m_nField04 = 0;
    m_aReturn1AC[nSavedSP] = -1;
    int32_t nLocalIP = nIP;
    ++m_nStackPtr1A8;
    int32_t nRes = ExecuteLoop(&nLocalIP, m_aFrames20[m_nRecursion0C].m_pCode, m_aFrames20[m_nRecursion0C].m_nSize, 0);
    if (nRes < 0 || nSavedSP != m_nStackPtr1A8) {
        CExoString sName(m_aFrames20[m_nRecursion0C].m_sName.CStr());
        m_pCmds3B8->ReportError(&sName, -nRes);
        if (m_stack190.m_nCount > nSavedStack) {
            m_stack190.PopTo(nSavedStack);
        } else {
            m_stack190.m_nCount = nSavedStack;
        }
        m_nStackPtr1A8 = nSavedSP;
    }
    return nRes;
}
