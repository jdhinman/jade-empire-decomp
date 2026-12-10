// Function: je_game_0048ad80
// Address:  0x0048ad80 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:58:40.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ad80
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetAreaFogRange implements an NWScript virtual machine command handler that pops two floating-point parameters from the script stack and forwards them to the active area's weather/fog controller. Parameters: implicit this pointer in ecx, script command ID nCmdId, and parameter count nNumParams (__thiscall, ret 0x8). It obtains the global CVirtualMachine from g_pAppManager->m_pVirtualMachine (+0x9c) and pops fStart and fEnd via StackPopFloat (0x694970); if either pop fails, it returns VM error code -100 (0xffffff9c). On success, it queries g_pAppManager->m_pServerExoApp (+0xa0)->GetActiveArea() (0x4246d0), dereferences the weather controller at +0x1c8, invokes virtual slot +0xd4 passing (fStart, fEnd), and returns 0.
 */

struct CWeatherController {
    virtual void VFunc00() = 0; virtual void VFunc04() = 0; virtual void VFunc08() = 0; virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0; virtual void VFunc14() = 0; virtual void VFunc18() = 0; virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0; virtual void VFunc24() = 0; virtual void VFunc28() = 0; virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0; virtual void VFunc34() = 0; virtual void VFunc38() = 0; virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0; virtual void VFunc44() = 0; virtual void VFunc48() = 0; virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0; virtual void VFunc54() = 0; virtual void VFunc58() = 0; virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0; virtual void VFunc64() = 0; virtual void VFunc68() = 0; virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0; virtual void VFunc74() = 0; virtual void VFunc78() = 0; virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0; virtual void VFunc84() = 0; virtual void VFunc88() = 0; virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0; virtual void VFunc94() = 0; virtual void VFunc98() = 0; virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0; virtual void VFuncA4() = 0; virtual void VFuncA8() = 0; virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0; virtual void VFuncB4() = 0; virtual void VFuncB8() = 0; virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0; virtual void VFuncC4() = 0; virtual void VFuncC8() = 0; virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void SetFogParameters(float fStart, float fEnd) = 0;
};

struct CServerArea {
    unsigned int m_pad00[114];
    CWeatherController* m_pWeather;

    inline CWeatherController* GetWeather() { return m_pWeather; }
};

struct CServerExoApp {
    CServerArea* GetActiveArea();
};

struct CVirtualMachine {
    int StackPopFloat(float* pOutVal);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetAreaFogRange(int nCmdId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetAreaFogRange(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fStart;
    float fEnd;
    if (!pVM->StackPopFloat(&fStart)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fEnd)) {
        return -100;
    }
    CWeatherController* pWeather = g_pAppManager->m_pServerExoApp->GetActiveArea()->GetWeather();
    pWeather->SetFogParameters(fStart, fEnd);
    return 0;
}
