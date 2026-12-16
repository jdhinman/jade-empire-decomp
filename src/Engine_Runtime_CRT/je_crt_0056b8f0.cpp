// Function: je_crt_0056b8f0
// Address:  0x0056b8f0 (454 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:27:51.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056b8f0
/*
 * Notes:
 * CGuiCodexPanel::OnPlaySelectedEntryVO (sub_0056b8f0, VA 0x0056b8f0, 454 bytes, Engine_Runtime_CRT.cpp) is a GUI event handler in Jade Empire's pause-menu codex/lore/journal screen that stops any currently playing voiceover cue, releases the previous VO sound bank, resolves the selected entry's gender-specific VO cue name via CExoLocString::GetSound, acquires the entry's VO sound bank, and starts playback through CExoSound. Calling convention: __thiscall with CGuiCodexPanel* this in ECX (saved in EBP), two 32-bit stack arguments (unused CGuiControl* pSender at +0x04, int nEventType at +0x08), callee-cleaned via ret 0x8 with a 0x1c-byte SEH-protected local frame (for CExoString sVoiceCue and scoped temporaries). Struct layouts & globals: CGuiCodexPanel embeds CGuiListBox m_listBox (+0x84c, whose GetSelectedItem() returns CGuiListItem* holding int m_nEntryIndex at +0x4c), CVOSoundBank* m_pVOSoundBank (+0x1558), and CSoundCue m_soundCue (+0x155c). CAppManager (g_pAppManager) holds CGameWorld* m_pGameWorld at +0xa0; CGameWorld embeds CExoArrayList<CCodexEntry*> m_aCodexEntries at +0x2e4 (m_nNumElements +0x00, m_nAllocatedSize +0x04, m_pElements +0x08). Each CCodexEntry stores CExoLocString m_locVoiceName at +0x14 and CExoResRefString m_sSoundBank at +0x28. CGameCreature exposes virtual unsigned char GetGender() at vtable slot 49 (+0xc4). Callees: CGuiListBox::GetSelectedItem (0x00521c00), CExoString default/char* /copy-assign/dtor (0x00653480, 0x006534b0, 0x00653700, 0x005a1a50), CExoDebug::ReportAssert (0x006531f0, line 0x72b in exobase.h), CExoResRefString::IsNotEmpty/CStr (0x00654ed0, 0x00654ea0), CSoundCue::Stop (0x00676460), CExoSound::UnacquireVOSoundBank (0x00677bd0), CGameWorld::GetPlayerCreature (0x00424700), CExoLocString::GetSound(unsigned char) const (0x00654840), CExoArrayList::GetElementPtr (0x00438330), CExoSound::AcquireVOSoundBank (0x00677f80), and CExoSound::PlayVOCue (0x0066f490). Edge cases: Events with nEventType == -1 or 0 return immediately without constructing sVoiceCue or touching audio state; empty m_sSoundBank or empty resolved sVoiceCue skips bank acquisition and playback. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Matching the authentic BioWare unsigned char signature on both CGameCreature::GetGender() and CExoLocString::GetSound(unsigned char) const causes MSVC 7.1 to schedule add ecx,0x14 immediately after mov ecx,DWORD PTR [esi] at L72 ahead of the argument pushes, producing a 100% (126/126, stack_delta=0) exact match.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CExoDebug {
public:
    void ReportAssert(int32_t nLine, const char* szFile, int32_t nFlags);
};

class CExoBase {
public:
    unsigned char m_pad000[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoLocString {
public:
    CExoString GetSound(unsigned char nGender) const;
};

class CExoResRefString {
public:
    int32_t IsNotEmpty();
    const char* CStr();
};

class CCodexEntry {
public:
    unsigned char m_pad000[0x14];
    CExoLocString m_locVoiceName;
    unsigned char m_pad015[0x13];
    CExoResRefString m_sSoundBank;
};

class CCodexEntryList {
public:
    int32_t m_nNumElements;
    int32_t m_nAllocatedSize;
    CCodexEntry** m_pElements;

    CCodexEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->ReportAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    CCodexEntry** GetElementPtr(int32_t nIndex);
};

class CGameCreature {
public:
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
    virtual unsigned char GetGender();
};

class CGameWorld {
public:
    unsigned char m_pad000[0x2e4];
    CCodexEntryList m_aCodexEntries;

    CGameCreature* GetPlayerCreature();
};

class CAppManager {
public:
    unsigned char m_pad000[0xa0];
    CGameWorld* m_pGameWorld;
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern CAppManager* g_pAppManager;

class CVOSoundBank;

class CSoundCue {
public:
    void Stop(int32_t bFadeOut);
};

class CExoSound {
public:
    void UnacquireVOSoundBank(CVOSoundBank** ppSoundBank);
    void AcquireVOSoundBank(const CExoString& sBankName, CVOSoundBank** ppSoundBank);
    void PlayVOCue(CVOSoundBank* pSoundBank, CSoundCue* pCue, const CExoString* pLineName);
};

extern CExoSound* g_pExoSound;

class CGuiListItem {
public:
    unsigned char m_pad000[0x4c];
    int32_t m_nEntryIndex;
};

class CGuiListBox {
public:
    CGuiListItem* GetSelectedItem();
};

class CGuiCodexPanel {
public:
    unsigned char m_pad000[0x84c];
    CGuiListBox m_listBox;
    unsigned char m_pad84d[0xd0b];
    CVOSoundBank* m_pVOSoundBank;    // +0x1558
    CSoundCue m_soundCue;            // +0x155c

    void OnPlaySelectedEntryVO(int32_t nControlPtr, int32_t nEventType);
};

void CGuiCodexPanel::OnPlaySelectedEntryVO(int32_t nControlPtr, int32_t nEventType) {
    if (nEventType >= -1 && nEventType <= 1) {
        if (nEventType <= 0) {
            return;
        }
    }

    CGameWorld* pWorld = g_pAppManager->m_pGameWorld;
    CCodexEntryList& aEntries = pWorld->m_aCodexEntries;
    int32_t nEntryIdx = m_listBox.GetSelectedItem()->m_nEntryIndex;
    CExoString sVoiceCue;

    if (aEntries[nEntryIdx]->m_sSoundBank.IsNotEmpty()) {
        m_soundCue.Stop(1);
        g_pExoSound->UnacquireVOSoundBank(&m_pVOSoundBank);
        CGameCreature* pPlayer = g_pAppManager->GetGameWorld()->GetPlayerCreature();

        sVoiceCue = aEntries[nEntryIdx]->m_locVoiceName.GetSound(pPlayer->GetGender());
        if (sVoiceCue.m_sString && sVoiceCue.m_sString[0] != '\0') {
            {
                CExoString sBankName((*aEntries.GetElementPtr(nEntryIdx))->m_sSoundBank.CStr());
                g_pExoSound->AcquireVOSoundBank(sBankName, &m_pVOSoundBank);
            }
            g_pExoSound->PlayVOCue(m_pVOSoundBank, &m_soundCue, &sVoiceCue);
        }
    }
}
