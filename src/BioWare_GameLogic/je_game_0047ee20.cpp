// Function: je_game_0047ee20
// Address:  0x0047ee20 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:13.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ee20
/*
 * Notes:
 * This NWScript command writes a pair of values, an object id and an integer, into one of five adjacent setters on the subobject embedded at offset +0x10c of the global object manager. The command id selects the setter: 0x109 through 0x10d map onto the five consecutive cases, and any other id is ignored. The handler always returns 0 after a successful pop, even if the manager pointer is null, so scripts cannot distinguish a missing manager from a successful write. Stack underflow returns -100. An unused 12-byte CExoString is constructed and destroyed around the whole body, which is why the function carries an SEH frame despite never popping a string. Modders hooking world-clock or calendar writes should treat the five setters as independent slots rather than a single packed field.
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nAlloc;
    CExoString();
    ~CExoString();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPopInteger(int* pValue);
};

class CWorldClock {
public:
    unsigned char m_pad00[0x10c];
    void SetField109(unsigned int oidTarget, int nValue);
    void SetField10A(unsigned int oidTarget, int nValue);
    void SetField10B(unsigned int oidTarget, int nValue);
    void SetField10C(unsigned int oidTarget, int nValue);
    void SetField10D(unsigned int oidTarget, int nValue);
};

class CObjectManager {
public:
    unsigned char m_pad00[0x10c];
    CWorldClock m_clock;
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    int ExecuteCommandSetWorldClock(int nCommandId, int nParameters);
};

int CScriptCommands::ExecuteCommandSetWorldClock(int nCommandId, int nParameters) {
    CExoString sUnused;
    CAppManager* pApp = g_pAppManager;
    CObjectManager* pMgr = pApp->m_pObjectManager;
    CVirtualMachine* pVM = pApp->m_pVirtualMachine;
    CWorldClock* pClock = (CWorldClock*)((char*)pMgr + 0x10c);
    unsigned int oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    int nValue;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    switch (nCommandId) {
    case 0x109:
        if (pClock != 0) {
            pClock->SetField109(oidTarget, nValue);
        }
        break;
    case 0x10a:
        if (pClock != 0) {
            pClock->SetField10A(oidTarget, nValue);
        }
        break;
    case 0x10b:
        if (pClock != 0) {
            pClock->SetField10B(oidTarget, nValue);
        }
        break;
    case 0x10c:
        if (pClock != 0) {
            pClock->SetField10C(oidTarget, nValue);
        }
        break;
    case 0x10d:
        if (pClock != 0) {
            pClock->SetField10D(oidTarget, nValue);
        }
        break;
    }
    return 0;
}
