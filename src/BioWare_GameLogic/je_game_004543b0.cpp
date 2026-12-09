// Function: je_game_004543b0
// Address:  0x004543b0 (2457 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:29:03.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004543b0
/*
 * Notes:
 * Role & Subsystem:
 * CAnimateFloat::GetValue (0x004543b0, .\cengineanimation.cpp) reads the current floating-point property targeted by an engine animation track in Jade Empire's environmental animation subsystem. Based on its 16-bit property identifier (m_wFloatID), it queries the active area's COceanObject (or ocean renderer global helpers) across a 26-entry jump table and returns the selected scalar float.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CAnimateFloat*, ecx): m_wFloatID (uint16_t) at +0x18.
 * - Globals: g_pAppManager->m_pModuleMgr (+0xa0) -> GetActiveArea() (0x4246d0) -> CArea::GetOcean() (m_pOcean at +0x1c8); g_pExoBase->m_pDebug (+0x08) for warning reporting (0x5a3290).
 * - COceanObject virtual getters: +0x04 (PrepareRender), +0x38 (GetUVDir), +0x98 (GetWaveHeight), +0x9c (GetWaveOffset), +0xa0 (GetWaveFreq), +0xa4 (GetWaveX), +0xa8 (GetWaveY), +0xb0 (GetHeight), +0xb4 (GetFresnel).
 * - Free helpers: GetOceanSurfaceParam (0x5d4c00) and GetOceanColorParams (0x5d4c20, __cdecl taking four float*).
 * 
 * Algorithm & Dispatch Cases (0..25):
 * - Case 0: calls PrepareRender() and returns GetOceanSurfaceParam().
 * - Cases 1..2: calls GetUVDir(&f0, &f1) and returns f0 or f1.
 * - Case 3: returns GetFresnel(); Case 4: returns GetHeight().
 * - Cases 5..8: calls GetWaveHeight(&f0, &f1, &f2, &f3) and returns component 0..3.
 * - Cases 9..12: calls GetWaveOffset(&f0, &f1, &f2, &f3) and returns component 0..3.
 * - Cases 13..16: calls GetWaveFreq(&f0, &f1, &f2, &f3) and returns component 0..3.
 * - Cases 17..20: calls GetWaveX(&f0, &f1, &f2, &f3) and returns component 0..3.
 * - Cases 21..24: calls GetWaveY(&f0, &f1, &f2, &f3) and returns component 0..3.
 * - Case 25: calls PrepareRender(), fills 4 color floats via GetOceanColorParams(&f0, &f1, &f2, &f3), and returns f3 (alpha/fourth component).
 * - Default (m_wFloatID > 25): emits warning at .\cengineanimation.cpp line 0x127 ("Possible invalid Float Identifier in CAnimateFloat!") and returns 0.0f.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 (0x10 stack frame, zero SEH, 26-entry dense jump table at 0x454988). Declaring float f2, f3, f0, f1 matches all four local stack offsets ([esp+0xc/0x8/0x4/0x0]), and routing m_pOcean through inline CArea::GetOcean() loads the ocean pointer directly into ecx across all 26 cases, matching all 424 instructions with zero diffs.
 */

typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" float __cdecl GetOceanSurfaceParam();
extern "C" void __cdecl GetOceanColorParams(float* p0, float* p1, float* p2, float* p3);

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
    virtual void VFunc15() {}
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
    virtual float GetHeight();
    virtual float GetFresnel();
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
    float GetValue();

    uint8_t m_pad00[0x18];
    uint16_t m_wFloatID;
};

float CAnimateFloat::GetValue() {
    float f2, f3, f0, f1;

    switch (m_wFloatID) {
    case 0:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->PrepareRender();
        return GetOceanSurfaceParam();
    case 1:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetUVDir(&f0, &f1);
        return f0;
    case 2:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetUVDir(&f0, &f1);
        return f1;
    case 3:
        return g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetFresnel();
    case 4:
        return g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetHeight();
    case 5:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        return f0;
    case 6:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        return f1;
    case 7:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        return f2;
    case 8:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveHeight(&f0, &f1, &f2, &f3);
        return f3;
    case 9:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        return f0;
    case 10:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        return f1;
    case 11:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        return f2;
    case 12:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveOffset(&f0, &f1, &f2, &f3);
        return f3;
    case 13:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        return f0;
    case 14:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        return f1;
    case 15:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        return f2;
    case 16:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveFreq(&f0, &f1, &f2, &f3);
        return f3;
    case 17:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        return f0;
    case 18:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        return f1;
    case 19:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        return f2;
    case 20:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveX(&f0, &f1, &f2, &f3);
        return f3;
    case 21:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        return f0;
    case 22:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        return f1;
    case 23:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        return f2;
    case 24:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->GetWaveY(&f0, &f1, &f2, &f3);
        return f3;
    case 25:
        g_pAppManager->m_pModuleMgr->GetActiveArea()->GetOcean()->PrepareRender();
        GetOceanColorParams(&f0, &f1, &f2, &f3);
        return f3;
    default:
        g_pExoBase->m_pDebug->Warning(0x127, ".\\cengineanimation.cpp", "Possible invalid Float Identifier in CAnimateFloat!");
        return 0.0f;
    }
}
