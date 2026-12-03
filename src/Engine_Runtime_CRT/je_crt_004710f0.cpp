// Function: je_crt_004710f0
// Address:  0x004710f0 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:50:32.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004710f0
/*
 * Notes:
 * Dispatches a timed UI or HUD notification message (with a hardcoded 5.0f float parameter at 0x40a00000) through the global engine manager. It first resolves the active manager via g_pEngine->m_pSubA0 (+0xa0)->je_game_00424700() to read an integer identifier at offset +0x8, then queries virtual slot +0xc4 on the manager to retrieve a single-byte state flag. Next, it builds a 20-byte stack payload containing a CExoString initialized via je_crt_00653480 and assigned a static string via je_crt_006537b0, stores the caller-supplied nArg (e.g. a string reference or message ID) at +0xc, and clears the trailing flag at +0x10 to 0 after initial construction to 1. It also constructs a second CExoString via je_crt_006534b0, then calls je_game_0044d030 on the manager with 11 stack arguments including the payload, identifier, byte flag, secondary string, pointer to the 5.0f float, and boolean display flags (1, 0, 1, 1, 0), before destroying both strings via je_render_005a1a50. Modders tweaking HUD message display duration or flags can target the 5.0f literal or the trailing boolean arguments.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const char* szText);
};

struct CStrStruct {
    CExoString m_sText;
    int32_t m_nField0C;
    int32_t m_nField10;

    CStrStruct() : m_nField10(1) {}
};

struct CMgr {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual uint8_t VC4();

    int32_t m_nField04;
    int32_t m_nField08;

    void Dispatch(const CStrStruct& s1, int32_t nId, uint8_t bFlag, const CExoString& s2,
                  int32_t a5, const float* pVal, int32_t a7, int32_t a8, int32_t a9, int32_t a10, int32_t a11);
};

struct CSubA0 {
    CMgr* GetMgr();
};

struct CEngine {
    char m_pad0[0xa0];
    CSubA0* m_pSubA0;
};

extern CEngine* g_pEngine;

void __stdcall SendNotification(int32_t nArg) {
    int32_t nId = g_pEngine->m_pSubA0->GetMgr()->m_nField08;
    uint8_t bFlag = g_pEngine->m_pSubA0->GetMgr()->VC4();
    float fVal = 5.0f;
    CStrStruct s1;
    s1.m_nField0C = nArg;
    s1.m_sText = "text1";
    s1.m_nField10 = 0;
    CExoString s2("text2");
    CSubA0* pSubA0 = g_pEngine->m_pSubA0;
    pSubA0->GetMgr()->Dispatch(s1, nId, bFlag, s2, 0, &fVal, 1, 0, 1, 1, 0);
}
