// Function: je_crt_00554c20
// Address:  0x00554c20 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:23.006Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554c20
/*
 * Notes:
 * CGuiClickPanel::OnControlClick is a thiscall method with two stack arguments and ret 0x8. If the control pointer equals the embedded widget at this+0xd8, it asks the resource manager at this+0x28 for id 0x11858 through vtable slot 0 and calls ApplyResource on the result. If the control equals the embedded widget at this+0x39c, it does the same with id 0x1fc17. Otherwise, if the control vtable slot +0x48 returns nonzero, it reads the type id at control+0x4c, loads g_pGuiLookupRoot, dereferences the inner object at offset 0, calls GetLookup, fetches a value with kind 7 into a local, and passes that local to ApplyChoice on this. The unused second argument is ignored. Modders handling these two panel buttons should use the 0xd8 and 0x39c embedded-control addresses and the 0x11858 / 0x1fc17 resource ids.
 */

class CGuiResClient {
public:
    void ApplyResource();
};

class CGuiResManager {
public:
    virtual CGuiResClient* GetResource(int nResId);
};

class CGuiClickControl {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual int Query48();

    unsigned char m_pad04[0x48];
    int m_nTypeId;
};

class CGuiLookup {
public:
    void Fetch(int nTypeId, int nKind, int* pOut);
};

class CGuiLookupInner {
public:
    CGuiLookup* GetLookup();
};

class CGuiLookupRoot {
public:
    CGuiLookupInner* m_pInner;
};

extern CGuiLookupRoot* g_pGuiLookupRoot;

class CGuiClickPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiResManager* m_pResMgr;
    unsigned char m_pad2c[0xac];
    CGuiClickControl m_cPrimary;
    unsigned char m_padPrimary[0x39c - 0xd8 - 0x50];
    CGuiClickControl m_cSecondary;

    void ApplyChoice(int nValue);
    void OnControlClick(CGuiClickControl* pControl, int nArg);
};

void CGuiClickPanel::OnControlClick(CGuiClickControl* pControl, int nArg) {
    if (pControl == &m_cPrimary) {
        m_pResMgr->GetResource(0x11858)->ApplyResource();
        return;
    }
    if (pControl == &m_cSecondary) {
        m_pResMgr->GetResource(0x1fc17)->ApplyResource();
        return;
    }
    if (pControl->Query48() != 0) {
        int nTypeId = pControl->m_nTypeId;
        int nValue;
        CGuiLookup* pLookup = g_pGuiLookupRoot->m_pInner->GetLookup();
        pLookup->Fetch(nTypeId, 7, &nValue);
        ApplyChoice(nValue);
    }
}
