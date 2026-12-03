// Function: je_game_0048b230
// Address:  0x0048b230 (1671 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T01:25:09.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b230
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetDisplayValue (sub_0048b230, 1671 bytes including jump-table/section tail) implements an NWScript VM command in Jade Empire that queries four float display/camera/render-device parameters from the active CRenderDevice (virtual slot 40 at vtable+0xa0 on CGraphicsHost::m_pDevice at offset +0x1c8). It pops an integer selector index (0..3) from the NWScript VM stack (returning -100 on underflow), queries all four float values via GetDisplayValues(&nVal0, &nVal1, &nVal2, &nVal3), selects the requested component via a 4-way jump-table switch, logs an assertion at line 0x3e69 (15977) via g_pAssertSystem->m_pLogger if the index is >= 4 while defaulting to 0.0f, and pushes the selected float back onto the VM stack via StackPushFloat (returning -99 on push failure or 0 on success).
 */

#include "je_common.h"

struct CAssertLogger {
    void Report(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertSystem {
    uint32_t m_pad00[2];
    CAssertLogger* m_pLogger;
};

struct CRenderDevice {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void GetDisplayValues(float* pVal0, float* pVal1, float* pVal2, float* pVal3);
};

struct CGraphicsHost {
    uint8_t m_pad00[0x1c8];
    CRenderDevice* m_pDevice;
    CRenderDevice* GetDevice() { return m_pDevice; }
};

struct CClientExoApp {
    CGraphicsHost* GetGraphicsHost();
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPushFloat(float fVal);
};

struct CGlobalApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CClientExoApp* m_pClient;
};

extern CGlobalApp* g_pApp;
extern CAssertSystem* g_pAssertSystem;
extern const char g_szSourceFile[];
extern const char g_szAssertMsg[];

struct CVirtualMachineCmdImplementer {
    int32_t sub_0048b230(int32_t nCommandId, int32_t nNumParams);
};

int32_t CVirtualMachineCmdImplementer::sub_0048b230(int32_t nCommandId, int32_t nNumParams) {
    float nVal3;
    float nVal2;
    float nVal1;
    float nVal0;
    int32_t nIndex;
    float nResult;

    CVirtualMachine* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopInteger(&nIndex)) {
        return -100;
    }

    g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetDisplayValues(&nVal0, &nVal1, &nVal2, &nVal3);

    switch (nIndex) {
        case 0:
            nResult = nVal0;
            break;
        case 1:
            nResult = nVal1;
            break;
        case 2:
            nResult = nVal2;
            break;
        case 3:
            nResult = nVal3;
            break;
        default:
            if (nIndex >= 4) {
                g_pAssertSystem->m_pLogger->Report(0x3e69, g_szSourceFile, g_szAssertMsg);
            }
            nResult = 0.0f;
            break;
    }

    if (!pVM->StackPushFloat(nResult)) {
        return -99;
    }
    return 0;
}
