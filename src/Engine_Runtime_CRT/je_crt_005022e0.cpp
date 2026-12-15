// Function: je_crt_005022e0
// Address:  0x005022e0 (329 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:25:18.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005022e0
/*
 * Notes:
 * CCrustEffectManager::CreateCrustEffect (0x005022e0, 329 bytes) in Engine_Runtime_CRT.cpp.
 * 
 * Role & Subsystem:
 * Allocates and initializes a 0xbc-byte CCrustEffect visual overlay instance from a model CResRef and optional crust 2DA row index. Creates the underlying Aurora model of type "CrustEffect", optionally resolves and applies a texture/material name from 2DA table 0x26, and stores the crust ID and ResRef on the effect object.
 * 
 * Parameters & Key Offsets:
 * - pResRef (const CExoResRef*): 16-byte model ResRef passed via GetResRefStr() to CreateAuroraModel and copied to m_resRef (+0x30)
 * - nCrustId (int): 2DA row index (>= 0) looked up in column 1 of 2DA table 0x26; stored at m_nCrustId (+0x1c)
 * - CCrustEffect (size 0xbc): m_pModel (CAuroraModel*) at +0x00, m_nCrustId at +0x1c, m_resRef at +0x30
 * - g_p2DAManager->m_p2DAs: bounds-checked array (m_nCount at +0x04, m_pElements at +0x0c; asserts exobase.h line 1835 if <= 0x26); C2DA+0x1c holds C2DATable (vtable+0x0c = GetCExoStringEntry)
 * 
 * Algorithm & Codegen:
 * Allocates CCrustEffect via operator new(0xbc) under SEH state 0, calls __cdecl CreateAuroraModel(resRefStr, "CrustEffect", 0, 0, 0), and deletes/returns NULL on failure (MSVC omits the null check in delete since pEffect was dereferenced). Otherwise fetches 2DA[0x26], constructs a local CExoString12 (SEH state 1) when nCrustId >= 0 and p2DA != NULL, applies SetCrustTexture (vtable+0x1f4) if the lookup succeeds, records nCrustId and m_resRef via CExoResRef::operator= (16-byte sret temp), and returns pEffect.
 */

#include "je_common.h"

struct CExoString12 {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString12();
    ~CExoString12();
    const char* CStr();
};

struct CExoResRef {
    char m_resRef[16];

    const char* GetResRefStr() const;
    CExoResRef operator=(const CExoResRef& rhs);
};

struct CExoDebug {
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DATable {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString12* pOut);
};

struct C2DA {
    unsigned char m_pad00[0x1c];
    C2DATable m_table;
};

struct C2DAArray {
    unsigned char m_pad00[0x04];
    int m_nCount;
    unsigned char m_pad08[0x04];
    C2DA** m_pElements;

    C2DA* GetAt(int nIndex) {
        if (m_nCount <= nIndex) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct C2DAManager {
    C2DAArray* m_p2DAs;
};

extern C2DAManager* g_p2DAManager;

struct CAuroraModel {
    virtual void VFunc000(); virtual void VFunc004(); virtual void VFunc008(); virtual void VFunc00c();
    virtual void VFunc010(); virtual void VFunc014(); virtual void VFunc018(); virtual void VFunc01c();
    virtual void VFunc020(); virtual void VFunc024(); virtual void VFunc028(); virtual void VFunc02c();
    virtual void VFunc030(); virtual void VFunc034(); virtual void VFunc038(); virtual void VFunc03c();
    virtual void VFunc040(); virtual void VFunc044(); virtual void VFunc048(); virtual void VFunc04c();
    virtual void VFunc050(); virtual void VFunc054(); virtual void VFunc058(); virtual void VFunc05c();
    virtual void VFunc060(); virtual void VFunc064(); virtual void VFunc068(); virtual void VFunc06c();
    virtual void VFunc070(); virtual void VFunc074(); virtual void VFunc078(); virtual void VFunc07c();
    virtual void VFunc080(); virtual void VFunc084(); virtual void VFunc088(); virtual void VFunc08c();
    virtual void VFunc090(); virtual void VFunc094(); virtual void VFunc098(); virtual void VFunc09c();
    virtual void VFunc0a0(); virtual void VFunc0a4(); virtual void VFunc0a8(); virtual void VFunc0ac();
    virtual void VFunc0b0(); virtual void VFunc0b4(); virtual void VFunc0b8(); virtual void VFunc0bc();
    virtual void VFunc0c0(); virtual void VFunc0c4(); virtual void VFunc0c8(); virtual void VFunc0cc();
    virtual void VFunc0d0(); virtual void VFunc0d4(); virtual void VFunc0d8(); virtual void VFunc0dc();
    virtual void VFunc0e0(); virtual void VFunc0e4(); virtual void VFunc0e8(); virtual void VFunc0ec();
    virtual void VFunc0f0(); virtual void VFunc0f4(); virtual void VFunc0f8(); virtual void VFunc0fc();
    virtual void VFunc100(); virtual void VFunc104(); virtual void VFunc108(); virtual void VFunc10c();
    virtual void VFunc110(); virtual void VFunc114(); virtual void VFunc118(); virtual void VFunc11c();
    virtual void VFunc120(); virtual void VFunc124(); virtual void VFunc128(); virtual void VFunc12c();
    virtual void VFunc130(); virtual void VFunc134(); virtual void VFunc138(); virtual void VFunc13c();
    virtual void VFunc140(); virtual void VFunc144(); virtual void VFunc148(); virtual void VFunc14c();
    virtual void VFunc150(); virtual void VFunc154(); virtual void VFunc158(); virtual void VFunc15c();
    virtual void VFunc160(); virtual void VFunc164(); virtual void VFunc168(); virtual void VFunc16c();
    virtual void VFunc170(); virtual void VFunc174(); virtual void VFunc178(); virtual void VFunc17c();
    virtual void VFunc180(); virtual void VFunc184(); virtual void VFunc188(); virtual void VFunc18c();
    virtual void VFunc190(); virtual void VFunc194(); virtual void VFunc198(); virtual void VFunc19c();
    virtual void VFunc1a0(); virtual void VFunc1a4(); virtual void VFunc1a8(); virtual void VFunc1ac();
    virtual void VFunc1b0(); virtual void VFunc1b4(); virtual void VFunc1b8(); virtual void VFunc1bc();
    virtual void VFunc1c0(); virtual void VFunc1c4(); virtual void VFunc1c8(); virtual void VFunc1cc();
    virtual void VFunc1d0(); virtual void VFunc1d4(); virtual void VFunc1d8(); virtual void VFunc1dc();
    virtual void VFunc1e0(); virtual void VFunc1e4(); virtual void VFunc1e8(); virtual void VFunc1ec();
    virtual void VFunc1f0();
    virtual void SetCrustTexture(const char* sName);
};

extern "C" CAuroraModel* CreateAuroraModel(const char* sName, const char* sType, int a, int b, int c);

struct CCrustEffect {
    CAuroraModel* m_pModel;        // +0x00
    unsigned char m_pad04[0x18];
    int m_nCrustId;                // +0x1c
    unsigned char m_pad20[0x10];
    CExoResRef m_resRef;           // +0x30..+0x3f
    unsigned char m_pad40[0x7c];   // total size = 0xbc

    CCrustEffect();
    ~CCrustEffect();
};

class CCrustEffectManager {
public:
    CCrustEffect* CreateCrustEffect(const CExoResRef* pResRef, int nCrustId);
};

CCrustEffect* CCrustEffectManager::CreateCrustEffect(const CExoResRef* pResRef, int nCrustId) {
    CCrustEffect* pEffect = new CCrustEffect();
    pEffect->m_pModel = CreateAuroraModel(pResRef->GetResRefStr(), "CrustEffect", 0, 0, 0);
    if (pEffect->m_pModel == 0) {
        delete pEffect;
        return 0;
    }

    C2DA* p2DA = g_p2DAManager->m_p2DAs->GetAt(0x26);
    if (nCrustId >= 0 && p2DA != 0) {
        CExoString12 sAnimName;
        if (p2DA->m_table.GetCExoStringEntry(nCrustId, 1, &sAnimName)) {
            pEffect->m_pModel->SetCrustTexture(sAnimName.CStr());
        }
    }

    pEffect->m_nCrustId = nCrustId;
    pEffect->m_resRef = *pResRef;
    return pEffect;
}
