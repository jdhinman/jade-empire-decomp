// Function: je_game_004549f0
// Address:  0x004549f0 (2635 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:14:10.267Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004549f0
/*
 * Notes:
 * CAnimateFloat::SetValue at 0x004549f0 writes one environmental ocean float selected by m_wFloatID at this+0x18. The method is __thiscall with one float stack argument and ret 4. It resolves g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean() on every case. Case 0 calls PrepareRender then SetOceanSurfaceParam. Cases 1 and 2 read UV dir and write back one component. Case 3 sets fresnel; case 4 sets height. Cases 5-8, 9-12, 13-16, 17-20, and 21-24 read a four-float wave vector (height, offset, frequency, X, Y) and write it back with one component replaced by fValue. Case 25 prepares render, reads four ocean color floats, prepares again, and writes the alpha/fourth component. Invalid ids above 25 warn through g_pExoBase->m_pDebug at line 0x1be of cengineanimation.cpp only when the id is greater than 4, then return. Modders adding ocean animation tracks must extend both this setter and GetValue at 0x004543b0, keep the 16-bit id dense through 25, and preserve the ocean vtable slots used here.
 */

typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" void __cdecl SetOceanSurfaceParam(float fValue);
extern "C" void __cdecl GetOceanColorParams(float* p0, float* p1, float* p2, float* p3);
extern "C" void __cdecl SetOceanColorParams(float f0, float f1, float f2, float f3);

class COceanObject {
public:
    virtual void VFunc00() {}
    virtual void PrepareRender();
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void GetUVDir(float* pX, float* pY);
    virtual void SetUVDir(float fX, float fY);
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void GetWaveHeight(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveOffset(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveFreq(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveX(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveY(float* p0, float* p1, float* p2, float* p3);
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void SetWaveHeight(float f0, float f1, float f2, float f3);
    virtual void SetWaveOffset(float f0, float f1, float f2, float f3);
    virtual void SetWaveFreq(float f0, float f1, float f2, float f3);
    virtual void SetWaveX(float f0, float f1, float f2, float f3);
    virtual void SetWaveY(float f0, float f1, float f2, float f3);
    virtual void VFunc53() {}
    virtual void SetHeight(float fHeight);
    virtual void SetFresnel(float fFresnel);
};

struct CArea {
    uint8_t m_pad000[0x1c8];
    COceanObject* m_pOcean;
    COceanObject* GetOcean() { return m_pOcean; }
};

struct CModuleManager {
    CArea* GetActiveArea();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CModuleManager* m_pModuleMgr;
};

extern CAppManager* g_pAppManager;

struct CExoDebug {
    void Warning(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CAnimateFloat {
public:
    void SetValue(float fValue);

    uint8_t m_pad00[0x18];
    uint16_t m_wFloatID;
};

void CAnimateFloat::SetValue(float fValue) {
    float f2, f3, f0, f1;

    switch (m_wFloatID) {
    case 0:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->PrepareRender();
        SetOceanSurfaceParam(fValue);
        return;
    case 1:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetUVDir(&f0, &f1);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetUVDir(fValue, f1);
        return;
    case 2:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetUVDir(&f0, &f1);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetUVDir(f0, fValue);
        return;
    case 3:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetFresnel(fValue);
        return;
    case 4:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetHeight(fValue);
        return;
    case 5:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveHeight(fValue, f1, f2, f3);
        return;
    case 6:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveHeight(f0, fValue, f2, f3);
        return;
    case 7:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveHeight(f0, f1, fValue, f3);
        return;
    case 8:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveHeight(f0, f1, f2, fValue);
        return;
    case 9:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveOffset(fValue, f1, f2, f3);
        return;
    case 10:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveOffset(f0, fValue, f2, f3);
        return;
    case 11:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveOffset(f0, f1, fValue, f3);
        return;
    case 12:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveOffset(f0, f1, f2, fValue);
        return;
    case 13:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveFreq(fValue, f1, f2, f3);
        return;
    case 14:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveFreq(f0, fValue, f2, f3);
        return;
    case 15:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveFreq(f0, f1, fValue, f3);
        return;
    case 16:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveFreq(f0, f1, f2, fValue);
        return;
    case 17:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveX(fValue, f1, f2, f3);
        return;
    case 18:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveX(f0, fValue, f2, f3);
        return;
    case 19:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveX(f0, f1, fValue, f3);
        return;
    case 20:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveX(f0, f1, f2, fValue);
        return;
    case 21:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveY(fValue, f1, f2, f3);
        return;
    case 22:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveY(f0, fValue, f2, f3);
        return;
    case 23:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveY(f0, f1, fValue, f3);
        return;
    case 24:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->SetWaveY(f0, f1, f2, fValue);
        return;
    case 25:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->PrepareRender();
        GetOceanColorParams(&f0, &f1, &f2, &f3);
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->PrepareRender();
        SetOceanColorParams(f0, f1, f2, fValue);
        return;
    default:
        if (m_wFloatID > 4) {
            g_pExoBase->m_pDebug->Warning(0x1be, ".\\cengineanimation.cpp", "Possible invalid Float Identifier in CAnimateFloat!");
        }
        return;
    }
}
