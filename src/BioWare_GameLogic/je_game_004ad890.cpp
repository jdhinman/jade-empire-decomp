// Function: je_game_004ad890
// Address:  0x004ad890 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:04:49.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad890
/*
 * Notes:
 * CScriptedObject::RunHeartbeatScript (VA 0x004ad890, BioWare_GameLogic.cpp) executes the NWScript event script attached at offset +0xfc of an object data block (+0x1c).
 * 
 * Null and validity checks: asserts m_pData1C (+0x1c) is non-null (logging at line 0x13d through g_pErrorSystem->m_pLogger), reads CResRef* pScriptRef from m_pData1C->m_pScriptFC (+0xfc), and returns immediately if null or pScriptRef->IsValid() is false.
 * 
 * Script dispatch: default-constructs a local CExoString under SEH state 0, records a profiling/telemetry notification via NotifyScriptEvent("heartbeat", 0, 20, 1.0f), assigns pScriptRef->GetCStr() into sScript, and executes the script through g_pGameApp->GetVM()->RunScript(&sScript, GetId(), 1) using the object ID at +0x08.
 * 
 * Modding relevance: documents the +0x1c -> +0xfc script ResRef slot and confirms the exact VM dispatch arguments (valid flag = 1) for periodic object script execution.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
};

class CResRef {
public:
    int32_t IsValid() const;
    const char* GetCStr() const;
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

class CVirtualMachine {
public:
    void RunScript(CExoString* pScriptName, uint32_t nObjId, int32_t bValid);
};

class CGameApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;

    CVirtualMachine* GetVM() { return m_pVM; }
};

class CObjectData {
public:
    uint8_t m_pad00[0xfc];
    CResRef* m_pScriptFC;
};

void __cdecl NotifyScriptEvent(const char* szTag, int32_t nFlag, int32_t nParam, float fWeight);

extern CErrorSystem* g_pErrorSystem;
extern CGameApp* g_pGameApp;

class CScriptedObject {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_nObjId08;      // 0x08
    uint8_t m_pad0C[0x10];
    CObjectData* m_pData1C;   // 0x1c

    uint32_t GetId() const { return m_nObjId08; }
    void RunHeartbeatScript();
};

void CScriptedObject::RunHeartbeatScript() {
    if (m_pData1C == 0) {
        g_pErrorSystem->m_pLogger->Log(0x13d, "BioWare_GameLogic.cpp", "m_pData1C != NULL");
    }

    CResRef* pScriptRef = m_pData1C->m_pScriptFC;
    if (pScriptRef != 0 && pScriptRef->IsValid()) {
        CExoString sScript;
        NotifyScriptEvent("heartbeat", 0, 20, 1.0f);
        sScript = pScriptRef->GetCStr();
        g_pGameApp->GetVM()->RunScript(&sScript, GetId(), 1);
    }
}
