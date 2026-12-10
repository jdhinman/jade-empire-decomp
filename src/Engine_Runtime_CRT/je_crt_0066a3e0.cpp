// Function: je_crt_0066a3e0
// Address:  0x0066a3e0 (958 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:41:50.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066a3e0
/*
 * Notes:
 * Role & Subsystem:
 * CSoundResourceLoader::LoadVoiceResource (0x0066a3e0, 958 bytes, Engine/Audio subsystem) resolves and loads a character voice-over or dialog audio resource in Jade Empire: Special Edition, supporting optional gender-specific ("f" suffix) voice variants and dual audio resource formats (resource types 0x0BD4 and 0x0BBC).
 * 
 * Parameters & Key Structs:
 * - pSoundName (const CExoStringLocal*): base dialog/voice ResRef string (12-byte Aurora CExoString).
 * - bIgnoreGender (int): non-zero skips the player gender lookup and loads pSoundName directly.
 * - ppOutB (CResAudioB**): output pointer receiving a heap-allocated 0x34-byte CResAudioB fallback instance if CResAudioA loading fails.
 * - ppOutA (CResAudioA**): output pointer receiving a heap-allocated 0x34-byte CResAudioA primary instance.
 * - Uses g_pClientExoApp (0x76c924)->m_pObjectManager (+0xa0)->GetPlayerCreature()->IsFemale() (vtable +0xc4) and g_pExoResMan (0x76ad7c)->Exists(const CResRefLocal&, unsigned short, int*).
 * 
 * Algorithm & Side Effects:
 * 1. Copies *pSoundName into a local CExoStringLocal sName.
 * 2. When bIgnoreGender == 0 and the player creature reports IsFemale(), checks whether (*pSoundName + "f") exists under resource type 0x0BD4 or 0x0BBC via CExoResMan::Exists. If found, updates sName = *pSoundName + "f"; otherwise falls back to verifying *pSoundName under 0x0BD4 or 0x0BBC (returning 0 if absent).
 * 3. When bIgnoreGender != 0 or the player is not female, checks sName.CStr() under 0x0BD4 or 0x0BBC and returns 0 if neither exists.
 * 4. Allocates *ppOutA = new CResAudioA() and invokes (*ppOutA)->Load(sName) (by value), returning 1 on success. On failure, contains an original engine quirk (`if (*ppOutA == 0) { delete *ppOutA; *ppOutA = 0; }`), which is a likely typo for `!= 0` and can leak a failed CResAudioA allocation.
 * 5. Falls back to allocating *ppOutB = new CResAudioB() and calling (*ppOutB)->Load(&sName), returning 1 on success or deleting and nulling *ppOutB before returning 0.
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /EHsc /GS) with a 0x60-byte stack frame and SEH states 0..8. Implicit C++ conversions from const char* to const CExoStringLocal& (for `*pSoundName + "f"`) and from CExoStringLocal / const char* to const CResRefLocal& (for CExoResMan::Exists) trigger full-expression temporary construction before pushing trailing arguments, producing the exact 4-bit conditional destructor bitmask (0x1/0x3/0x7/0xf) and two 16-byte CResRefLocal slots at esp+0x48 and esp+0x58.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    CExoStringLocal(const CExoStringLocal& rhs);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    CExoStringLocal operator+(const CExoStringLocal& rhs) const;
    const char* CStr() const;
};

class CResRefLocal {
public:
    int m_nData[4];

    CResRefLocal(const CExoStringLocal& sStr);
    CResRefLocal(const char* szStr);
};

class CExoResMan {
public:
    int Exists(const CResRefLocal& resRef, unsigned short nResType, int* pOut);
};

extern CExoResMan* g_pExoResMan;

class CCreature {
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
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual bool IsFemale();
};

class CClientObjectManager {
public:
    CCreature* GetPlayerCreature();
};

class CClientExoApp {
public:
    int m_nPad00[40];
    CClientObjectManager* m_pObjectManager;
};

extern CClientExoApp* g_pClientExoApp;

class CResAudioA {
public:
    int m_nPad04[12];

    CResAudioA();
    virtual ~CResAudioA();
    int Load(CExoStringLocal sName);
};

class CResAudioB {
public:
    int m_nPad04[12];

    CResAudioB();
    virtual ~CResAudioB();
    int Load(CExoStringLocal* pName);
};

class CSoundResourceLoader {
public:
    int LoadVoiceResource(const CExoStringLocal* pSoundName, int bIgnoreGender, CResAudioB** ppOutB, CResAudioA** ppOutA);
};

int CSoundResourceLoader::LoadVoiceResource(const CExoStringLocal* pSoundName, int bIgnoreGender, CResAudioB** ppOutB, CResAudioA** ppOutA) {
    CExoStringLocal sName(*pSoundName);

    if (bIgnoreGender == 0 && g_pClientExoApp->m_pObjectManager->GetPlayerCreature()->IsFemale()) {
        if (!g_pExoResMan->Exists(*pSoundName + "f", 0xbd4, 0) &&
            !g_pExoResMan->Exists(*pSoundName + "f", 0xbbc, 0)) {
            if (!g_pExoResMan->Exists(*pSoundName, 0xbd4, 0) &&
                !g_pExoResMan->Exists(*pSoundName, 0xbbc, 0)) {
                return 0;
            }
        } else {
            sName = *pSoundName + "f";
        }
    } else {
        if (!g_pExoResMan->Exists(sName.CStr(), 0xbd4, 0) &&
            !g_pExoResMan->Exists(sName.CStr(), 0xbbc, 0)) {
            return 0;
        }
    }

    *ppOutA = new CResAudioA();
    if (*ppOutA != 0) {
        if ((*ppOutA)->Load(sName) != 0) {
            return 1;
        }
    }

    if (*ppOutA == 0) {
        delete *ppOutA;
        *ppOutA = 0;
    }

    *ppOutB = new CResAudioB();
    if (*ppOutB != 0) {
        if ((*ppOutB)->Load(&sName) != 0) {
            return 1;
        }
        if (*ppOutB != 0) {
            delete *ppOutB;
            *ppOutB = 0;
        }
    }

    return 0;
}
