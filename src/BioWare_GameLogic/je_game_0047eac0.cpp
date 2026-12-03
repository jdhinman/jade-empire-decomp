// Function: je_game_0047eac0
// Address:  0x0047eac0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:18:19.699Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047eac0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSpawnAtLocation implements a two-argument NWScript virtual machine command taking an integer parameter and a Location engine structure (type 2). It fetches CVirtualMachine from g_pApp->m_pVM (+0x9c) and sequentially pops nVal via StackPopInteger and pLoc via StackPopEngineStructure(2, ...), returning -100 (0xffffff9c, stack underflow error) if either pop fails. It then heap-allocates a 0x88-byte CRecord88 under EH state 0, configures it via Init(nVal, 1, pLoc, &pLoc->m_pos0C, 0, -1), runs Execute(), destroys and frees the popped CLocation via delete pLoc, and returns 0. Modders hooking location-based scripted triggers or spawns can intercept Init or Execute here.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CLocation {
public:
    uint32_t m_pad00[3];
    uint32_t m_pos0C;
    ~CLocation();
};

class CRecord88 {
public:
    uint8_t m_pad[0x88];
    CRecord88();
    void Init(int32_t nVal, int32_t a, CLocation* pLoc, uint32_t* pPos, int32_t b, int32_t c);
    void Execute();
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pVal);
    int32_t StackPopEngineStructure(int32_t nType, void** ppOut);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CApp* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSpawnAtLocation(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSpawnAtLocation(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pApp->m_pVM;
    int32_t nVal;
    CLocation* pLoc;
    if (!pVM->StackPopInteger(&nVal)) {
        return -100;
    }
    if (!pVM->StackPopEngineStructure(2, (void**)&pLoc)) {
        return -100;
    }
    CRecord88* pRec = new CRecord88();
    pRec->Init(nVal, 1, pLoc, &pLoc->m_pos0C, 0, -1);
    pRec->Execute();
    delete pLoc;
    return 0;
}
