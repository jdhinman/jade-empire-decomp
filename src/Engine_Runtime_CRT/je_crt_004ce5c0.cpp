// Function: je_crt_004ce5c0
// Address:  0x004ce5c0 (1344 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:26:31.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ce5c0
/*
 * Notes:
 * CCreature::AdjustAttribute (0x004ce5c0) applies an integer delta to one of four core creature resource/attribute pools (Health, Chi, Focus, or Experience/Attribute 3), optionally broadcasts a stat-modified notification, and refreshes HUD/character panel 0x27 if currently open.
 * 
 * Parameters & Key Offsets:
 * - this (CCreature*, ecx -> esi): Target creature instance.
 * - nStatType (int, [esp+0x8] -> ebx): Pool selector (0..3); values > 3 skip the switch body.
 * - nDelta (int, [esp+0x14] / [esp+0x10]): Signed integer adjustment applied to the selected stat.
 * - bNotify (BOOL, [esp+0x14]): If non-zero and nStatType != 2, invokes NotifyStatModified(nStatType, (float)nDelta) (0x4cbbe0).
 * - CCreature vtable slots: +0xe0 GetHealth(), +0xe4 GetChi(), +0xec GetExperience(), +0xf0 SetHealth(int), +0xf4 SetChi(int), +0xfc SetExperience(int).
 * - CCreature +0x484: Embedded CFloatStat m_focusStat object with virtual SetValue(float) at vtable +0x00 and float m_fValue at +0x04 (creature +0x488).
 * - CAppManager +0xb4: CGuiManager* m_pGuiManager; GetPanel(0x27) (0x55d9f0) returns CGuiPanel*, refreshed via Refresh() (0x57d780).
 * 
 * Algorithm & Side Effects:
 * 1. Switches on nStatType via a 4-entry dense jump table (0x4ce690): cases 0, 1, and 3 read the current integer value via their virtual getter, add nDelta, and store back via the matching virtual setter; case 2 converts nDelta to float (fild), adds m_focusStat.m_fValue (fadd), and calls m_focusStat.SetValue virtually.
 * 2. When bNotify is non-zero and nStatType != 2, converts nDelta to float and invokes NotifyStatModified.
 * 3. Queries CGuiManager::GetPanel(0x27); if non-null, re-queries GetPanel(0x27) and invokes Refresh().
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 shrink-wraps push edi/pop edi strictly around the 4-case jump table where the vtable pointer is cached in edi, emits virtual dispatch on m_focusStat using lea ecx, [esi+0x484], and releases esi/ebx before the final panel-null branch.
 */

typedef int BOOL;

class CGuiPanel {
public:
    void Refresh();
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelID);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager; // +0xb4
};

extern CAppManager* g_pAppManager;

class CFloatStat {
public:
    virtual void SetValue(float fValue);
    float m_fValue; // +0x04
};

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
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual int GetHealth();      // +0xe0
    virtual int GetChi();         // +0xe4
    virtual int GetFocus();       // +0xe8
    virtual int GetExperience();  // +0xec
    virtual void SetHealth(int nVal);     // +0xf0
    virtual void SetChi(int nVal);        // +0xf4
    virtual void SetFocus(int nVal);      // +0xf8
    virtual void SetExperience(int nVal); // +0xfc

    unsigned char m_pad04[0x480];
    CFloatStat m_focusStat; // +0x484

    void NotifyStatModified(int nStatType, float fDelta);
    void AdjustAttribute(int nStatType, int nDelta, BOOL bNotify);
};

void CCreature::AdjustAttribute(int nStatType, int nDelta, BOOL bNotify)
{
    switch (nStatType) {
    case 0:
        SetHealth(GetHealth() + nDelta);
        break;
    case 1:
        SetChi(GetChi() + nDelta);
        break;
    case 2:
        m_focusStat.SetValue((float)nDelta + m_focusStat.m_fValue);
        break;
    case 3:
        SetExperience(GetExperience() + nDelta);
        break;
    }

    if (bNotify && nStatType != 2) {
        NotifyStatModified(nStatType, (float)nDelta);
    }

    if (g_pAppManager->m_pGuiManager->GetPanel(0x27) != 0) {
        g_pAppManager->m_pGuiManager->GetPanel(0x27)->Refresh();
    }
}
