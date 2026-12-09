// Function: je_crt_0049fd20
// Address:  0x0049fd20 (526 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:39:23.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049fd20
/*
 * Notes:
 * CNWScriptCommands::ExecuteCommandSignalEvent (0x0049fd20, 526 B) is an NWScript virtual machine command handler that dispatches a categorized game event message from the calling script object (__thiscall, 2 integer stack args nCommandId and nParameters, ret 0x8).
 * 
 * Parameters & Key Offsets:
 * - `this` (CNWScriptCommands): m_oidObjectSelf (+0x08), passed as const CGameObjectId& sender to DispatchEvent.
 * - Pops nEventType (int) and nEventData (int) from g_pAppManager->m_pVirtualMachine (+0x9c); if nParameters > 2, also pops an optional 12-byte CExoString sTag via StackPopString.
 * - Constructs a 0x5c-byte (92-byte) CGameEventMessage on the stack (constructor 0x470f60, destructor 0x6766e0) alongside the 12-byte CExoString (constructor 0x653480, destructor 0x5a1a50), creating two nested SEH unwind states (0 and 1).
 * 
 * Algorithm & Side Effects:
 * - If any StackPop fails, destroys sTag (SEH state -1) and returns -100.
 * - Constructs CGameEventMessage msg and maps nEventType (0..18) via a 19-entry direct switch jump table to 32-bit event category flags: 0->0x02000000 .. 5->0x07000000, 6->0x09000000 .. 10->0x0d000000, 11->0x0f000000, 12->0x0e000000, 13->0x10000000, 14->0x12000000 .. 18->0x16000000, default->0x01000000.
 * - Calls msg.DispatchEvent(dwCategory, nEventData, &sTag, CGameObjectId(m_oidObjectSelf)), destroys msg and sTag in reverse order, and returns 0.
 * 
 * Compiler Codegen Notes:
 * - Modeling CExoString as 12 bytes (char*, unsigned long, int) and CGameEventMessage as 23 ints (0x5c bytes, no char array so /GS stays inactive) produces the exact 0x74-byte SEH frame and slot offsets.
 * - Using three separate early-return `if` checks with a nested `if (nParameters > 2)` places the -100 unwind block inline immediately after StackPopString instead of at the function tail.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    ~CExoString();
};

struct CGameObjectId {
    unsigned long m_nId;
    CGameObjectId() {}
    CGameObjectId(unsigned long nId) : m_nId(nId) {}
};

struct CGameEventMessage {
    int m_nData[23]; // 0x5c bytes (92 bytes)

    CGameEventMessage();
    ~CGameEventMessage();

    void DispatchEvent(unsigned long dwCategory, int nEventData, const CExoString* pTag, const CGameObjectId& rSender);
};

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPopString(CExoString* pValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
};

extern CAppManager* g_pAppManager;

struct CNWScriptCommands {
    unsigned char m_pad00[0x08];
    unsigned long m_oidObjectSelf; // +0x08

    int ExecuteCommandSignalEvent(int nCommandId, int nParameters);
};

int CNWScriptCommands::ExecuteCommandSignalEvent(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nEventType;
    int nEventData;
    CExoString sTag;

    if (!pVM->StackPopInteger(&nEventType)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nEventData)) {
        return -100;
    }
    if (nParameters > 2) {
        if (!pVM->StackPopString(&sTag)) {
            return -100;
        }
    }

    CGameEventMessage msg;
    unsigned long dwCategory;
    switch (nEventType) {
    case 0:  dwCategory = 0x02000000; break;
    case 1:  dwCategory = 0x03000000; break;
    case 2:  dwCategory = 0x04000000; break;
    case 3:  dwCategory = 0x05000000; break;
    case 4:  dwCategory = 0x06000000; break;
    case 5:  dwCategory = 0x07000000; break;
    case 6:  dwCategory = 0x09000000; break;
    case 7:  dwCategory = 0x0a000000; break;
    case 8:  dwCategory = 0x0b000000; break;
    case 9:  dwCategory = 0x0c000000; break;
    case 10: dwCategory = 0x0d000000; break;
    case 11: dwCategory = 0x0f000000; break;
    case 12: dwCategory = 0x0e000000; break;
    case 13: dwCategory = 0x10000000; break;
    case 14: dwCategory = 0x12000000; break;
    case 15: dwCategory = 0x13000000; break;
    case 16: dwCategory = 0x14000000; break;
    case 17: dwCategory = 0x15000000; break;
    case 18: dwCategory = 0x16000000; break;
    default: dwCategory = 0x01000000; break;
    }

    msg.DispatchEvent(dwCategory, nEventData, &sTag, CGameObjectId(m_oidObjectSelf));
    return 0;
}
