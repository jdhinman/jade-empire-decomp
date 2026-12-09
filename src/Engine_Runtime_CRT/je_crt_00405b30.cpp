// Function: je_crt_00405b30
// Address:  0x00405b30 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:34:34.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405b30
/*
 * Notes:
 * CChannelDispatcher::DispatchToChannels (0x00405b30, 169 bytes, __thiscall, 5 stack args, ret 0x14) formats a command packet via a caller-provided formatter and submits it to primary channel 0xFF, mirroring the formatted submission to secondary channel 0xFE whenever the primary submission succeeds and channel 0xFE is registered.
 * 
 * Parameters & object layout:
 * - pFormatter (CCommandFormatter*, [esp+4]): receiver for FormatCommand(nArg1, nArg2, nArg3, nArg4, 0) (0x00653f10).
 * - nArg1..nArg4 (int, [esp+8..0x14]): four arguments forwarded into FormatCommand along with trailing flag 0.
 * - CChannelDispatcher: m_pHost (CEngineHost*) at +0x00.
 * - CEngineHost: vtable slot 51 (+0xCC) GetChannelManager().
 * - CChannelManager: vtable slot 3 (+0x0C) GetChannel(int nChannelID).
 * - COutputChannel: vtable slot 6 (+0x18) Submit(int nMessage).
 * 
 * Algorithm & side effects:
 * 1. Fetches channel 0xFF via m_pHost->GetChannelManager()->GetChannel(0xFF) and calls Submit(pFormatter->FormatCommand(nArg1, nArg2, nArg3, nArg4, 0)), storing the integer result.
 * 2. If the primary Submit returns non-zero and channel 0xFE exists (GetChannel(0xFE) != NULL), re-fetches channel 0xFE and calls Submit on a second FormatCommand call with the same arguments.
 * 3. Returns the primary Submit result in EAX.
 * 
 * Compiler codegen:
 * - Holding the primary and mirror channel pointers in local variables causes MSVC 7.1 to load the channel vtable pointer into EBP before invoking FormatCommand, and caches nArg4 in EBX across both FormatCommand invocations.
 */

#include "je_common.h"

struct CCommandFormatter {
    int FormatCommand(int nArg1, int nArg2, int nArg3, int nArg4, int nFlags);
};

struct COutputChannel {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual int Submit(int nMessage); // +0x18 (slot 6)
};

struct CChannelManager {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual COutputChannel* GetChannel(int nChannelID); // +0x0C (slot 3)
};

struct CEngineHost {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual CChannelManager* GetChannelManager(); // +0xCC (slot 51)
};

struct CChannelDispatcher {
    CEngineHost* m_pHost; // +0x00

    int DispatchToChannels(CCommandFormatter* pFormatter, int nArg1, int nArg2, int nArg3, int nArg4);
};

int CChannelDispatcher::DispatchToChannels(CCommandFormatter* pFormatter, int nArg1, int nArg2, int nArg3, int nArg4) {
    COutputChannel* pPrimary = m_pHost->GetChannelManager()->GetChannel(0xFF);
    int nResult = pPrimary->Submit(pFormatter->FormatCommand(nArg1, nArg2, nArg3, nArg4, 0));
    if (nResult != 0 && m_pHost->GetChannelManager()->GetChannel(0xFE) != 0) {
        COutputChannel* pMirror = m_pHost->GetChannelManager()->GetChannel(0xFE);
        pMirror->Submit(pFormatter->FormatCommand(nArg1, nArg2, nArg3, nArg4, 0));
    }
    return nResult;
}
