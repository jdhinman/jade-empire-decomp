// Function: je_crt_0053fc60
// Address:  0x0053fc60 (630 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:56.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053fc60
/*
 * Notes:
 * Virtual destructor of the 0x4560-byte GUI panel sub_0053fc60 (Engine_Runtime_CRT.cpp, UI layer). Layout: 0xd4-byte base CGuiPanelBase (vptr at +0, IContext* m_pContext at +0x28, 42 dwords of trailing padding), then 32 embedded child controls declared in ascending-offset order: eighteen CGuiControlA (0x1f0 each) at +0xd4, one CGuiControlB (0x54c) at +0x23b4, four CGuiControlA, three CGuiControlC (0x22c), three CGuiControlD (0x2c4) and three CGuiControlA, ending at +0x4560. Because member destructors run in reverse declaration order, cl emits the descending chain +0x4370, +0x4180, ... +0xd4 and those offsets are the only way to recover the control sizes. Behaviour: the panel deregisters itself from the engine event channel - m_pContext->GetServiceProvider() (virtual slot 0), then GetChannel(0x5f) twice (a null-test the first time, the real fetch the second), then Unregister(this). /EHsc forces the SEH frame (push -1, handler, fs:0 install) with the unwind state living at [esp+0x10]: 0x20 before the first virtual call, then 0x1f..0x00 before every implicit member destructor, and -1 before the base-class destructor call. Calling convention is __thiscall with no stack arguments (arg 0x5f is callee-popped), so c2 may batch the two pushes of the second call site; keeping the provider in a statement-local and writing GetChannel(0x5f)->Unregister(this) as one nested expression is what makes c2 place the push of `this` ahead of the id push, which was the single remaining instruction of the relayed 99.24% candidate.
 */

#include "je_common.h"

class CGuiPanelBase;

class IEventChannel {
public:
    void Unregister(CGuiPanelBase* listener);
};

class IServiceProvider {
public:
    IEventChannel* GetChannel(int channelId);
};

class IContext {
public:
    virtual IServiceProvider* GetServiceProvider();
};

class CGuiControlA {
public:
    uint32_t m_data[0x1f0 / 4];
    ~CGuiControlA();
};

class CGuiControlB {
public:
    uint32_t m_data[0x54c / 4];
    ~CGuiControlB();
};

class CGuiControlC {
public:
    uint32_t m_data[0x22c / 4];
    ~CGuiControlC();
};

class CGuiControlD {
public:
    uint32_t m_data[0x2c4 / 4];
    ~CGuiControlD();
};

class CGuiPanelBase {
public:
    uint32_t m_pad0[9];
    IContext* m_pContext;
    uint32_t m_pad1[42];
    virtual ~CGuiPanelBase();
};

class sub_0053fc60 : public CGuiPanelBase {
public:
    CGuiControlA m_ctrl01;
    CGuiControlA m_ctrl02;
    CGuiControlA m_ctrl03;
    CGuiControlA m_ctrl04;
    CGuiControlA m_ctrl05;
    CGuiControlA m_ctrl06;
    CGuiControlA m_ctrl07;
    CGuiControlA m_ctrl08;
    CGuiControlA m_ctrl09;
    CGuiControlA m_ctrl10;
    CGuiControlA m_ctrl11;
    CGuiControlA m_ctrl12;
    CGuiControlA m_ctrl13;
    CGuiControlA m_ctrl14;
    CGuiControlA m_ctrl15;
    CGuiControlA m_ctrl16;
    CGuiControlA m_ctrl17;
    CGuiControlA m_ctrl18;
    CGuiControlB m_ctrl19;
    CGuiControlA m_ctrl20;
    CGuiControlA m_ctrl21;
    CGuiControlA m_ctrl22;
    CGuiControlA m_ctrl23;
    CGuiControlC m_ctrl24;
    CGuiControlC m_ctrl25;
    CGuiControlC m_ctrl26;
    CGuiControlD m_ctrl27;
    CGuiControlD m_ctrl28;
    CGuiControlD m_ctrl29;
    CGuiControlA m_ctrl30;
    CGuiControlA m_ctrl31;
    CGuiControlA m_ctrl32;

    virtual ~sub_0053fc60();
};

sub_0053fc60::~sub_0053fc60() {
    IServiceProvider* pSvc = m_pContext->GetServiceProvider();
    IEventChannel* pCh = pSvc->GetChannel(0x5f);
    if (pCh != 0) {
        IServiceProvider* pSvc2 = m_pContext->GetServiceProvider();
        pSvc2->GetChannel(0x5f)->Unregister(this);
    }
}
