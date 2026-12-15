// Function: je_ai_00425780
// Address:  0x00425780 (417 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:24:58.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425780
/*
 * Notes:
 * CCampaign::RunCommandScript(const char* pszCommand) parses a `script_<name>` console/command string and executes `<name>` on the player creature via the Aurora script virtual machine, asserting in `.\ccampaign.cpp` if execution fails.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CCampaign* with player object ID m_oidPlayer (uint32_t) at +0x11c and unsigned active flag/count m_nActiveCount (uint32_t) at +0x1ec.
 * - pszCommand ([esp+0x40]): null-terminated command string.
 * - Global g_pClientExoApp provides CVirtualMachine* m_pVirtualMachine at +0x9c; g_pExoDebug (+0x8 -> CExoDebugInternal*) provides Assert.
 * - CGameObject::AsCreature() is at vtable +0x2c; CClientCreature::m_oidSelf is at +0x8.
 * 
 * Algorithm & Side Effects:
 * - Wraps pszCommand in a 12-byte CExoString sScript.
 * - Returns early if m_nActiveCount <= 0 or sScript.Find("script_") == -1 (using short-circuit `||`, which tracks conditional destruction of the implicit `"script_"` temporary via a stack bitmask).
 * - Strips the prefix up through the first `'_'`: `sScript = sScript.SubString(sScript.Find('_') + 1, -1)`.
 * - Resolves the player creature inline via GetObject(&m_oidPlayer, &pObj) -> pObj == 0 ? 0 : pObj->AsCreature(), then executes `pVM->RunScript(sScript, GetPlayerCreature()->GetId(), 1)`.
 * - If RunScript returns 0, calls `g_pExoDebug->GetInternal()->Assert(0x168c, ".\ccampaign.cpp", (CExoString("Bad script ") + sScript).CStr())`.
 * 
 * Codegen Details:
 * - 0x28 stack frame holds the 4-byte short-circuit destruction mask plus three 12-byte CExoString slots under C++ EH (fs:0x0); storing `int32_t bOk = pVM->RunScript(...)` keeps ebx = 0 live across the entire function, matching all 117/117 instructions.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* pszText);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    int32_t Find(const CExoString& sSubStr) const;
    int32_t Find(char cChar) const;
    CExoString SubString(int32_t nStart, int32_t nCount = -1) const;
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;
};

class CExoDebugInternal {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoDebug {
public:
    uint8_t m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
    CExoDebugInternal* GetInternal() { return m_pInternal; }
};

extern CExoDebug* g_pExoDebug;

class CClientCreature {
public:
    uint8_t m_pad00[0x8];
    uint32_t m_oidSelf;
    uint32_t GetId() const { return m_oidSelf; }
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual CClientCreature* AsCreature();
};

class CVirtualMachine {
public:
    int32_t RunScript(const CExoString& sScriptName, uint32_t oidTarget, int32_t bValid);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CClientExoApp* g_pClientExoApp;

class CCampaign {
public:
    uint8_t m_pad00[0x11c];
    uint32_t m_oidPlayer;
    uint8_t m_pad120[0xcc];
    uint32_t m_nActiveCount;

    void GetObject(const uint32_t* pOid, CGameObject** ppOutObj);

    CClientCreature* GetPlayerCreature() {
        CGameObject* pObj = 0;
        GetObject(&m_oidPlayer, &pObj);
        return pObj == 0 ? 0 : pObj->AsCreature();
    }

    void RunCommandScript(const char* pszCommand);
};

void CCampaign::RunCommandScript(const char* pszCommand) {
    CExoString sScript(pszCommand);

    if (m_nActiveCount <= 0 || sScript.Find("script_") == -1) {
        return;
    }

    sScript = sScript.SubString(sScript.Find('_') + 1, -1);

    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    int32_t bOk = pVM->RunScript(sScript, GetPlayerCreature()->GetId(), 1);
    if (bOk == 0) {
        g_pExoDebug->GetInternal()->Assert(0x168c, ".\\ccampaign.cpp", (CExoString("Bad script ") + sScript).CStr());
    }
}
