// Function: je_game_00491dd0
// Address:  0x00491dd0 (355 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:14:53.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491dd0
/*
 * Notes:
 * This NWScript command builds a temporary game effect from a numeric type and a resource-reference string, then pushes that effect onto the VM as engine structure type 0. If the caller supplies more than two parameters, a third integer selects whether CGameEffect+0xec is set to 1, which is the same expose/flag field used by other EffectCreate handlers. A failed factory create logs two diagnostics (0x51bd and 0x51be) and still continues into the expose write, so a null factory result is unsafe if the optional flag is set. The temporary effect is destroyed and freed after the push, so scripts receive a VM-owned copy rather than the heap object created here. Stack underflow returns -100 and a failed structure push returns -99 via the branchless neg/sbb sequence.
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nAlloc;
    CExoString();
    ~CExoString();
    const char* CStr();
};

struct CLogger {
    void Log(int nCode, const char* sFile, const char* sMsg);
};

struct CGameEffect {
    unsigned char m_pad00[0xec];
    int m_nExpose;
    ~CGameEffect();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopString(CExoString* pOut);
    int StackPushEngineStructure(int nType, void* pStruct);
};

class CEffectFactory {
public:
    CGameEffect* CreateEffect(int nType, const char* szResRef);
};

class CAppManager {
public:
    unsigned char m_pad00[0x08];
    CLogger* m_pLogger;
    unsigned char m_pad0c[0x90];
    CVirtualMachine* m_pVirtualMachine;
    CEffectFactory* m_pEffectFactory;
    CEffectFactory* GetEffectFactory() { return m_pEffectFactory; }
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    int ExecuteCommandCreateEffectFromResRef(int nCommandId, int nParameters);
};

int CScriptCommands::ExecuteCommandCreateEffectFromResRef(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nExpose = 0;
    int nType = 0;
    if (!pVM->StackPopInteger(&nType)) {
        return -100;
    }
    CExoString sResRef;
    if (!pVM->StackPopString(&sResRef)) {
        return -100;
    }
    if (nParameters > 2) {
        if (!pVM->StackPopInteger(&nExpose)) {
            return -100;
        }
    }
    CEffectFactory* pFactory = g_pAppManager->GetEffectFactory();
    CGameEffect* pEffect = pFactory->CreateEffect(nType, sResRef.CStr());
    if (pEffect == 0) {
        g_pAppManager->m_pLogger->Log(0x51bd, "file.cpp", "msg");
        g_pAppManager->m_pLogger->Log(0x51be, "file.cpp", 0);
    }
    if (nExpose != 0) {
        pEffect->m_nExpose = 1;
    }
    int nResult = pVM->StackPushEngineStructure(0, pEffect) ? 0 : -99;
    delete pEffect;
    return nResult;
}
