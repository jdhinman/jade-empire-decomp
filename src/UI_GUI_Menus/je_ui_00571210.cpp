// Function: je_ui_00571210
// Address:  0x00571210 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:24:59.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571210
/*
 * Notes:
 * Subsystem & Role: CPanelOptionsAudio::ConfirmSaveChanges() (VA 0x00571210, 304 bytes, UI_GUI_Menus.cpp / cpaneloptions.cpp) commits all modified audio option values from the Audio Options menu panel to the global audio settings object and persists the EnviroFX toggle to the Sound INI section. Invoked by CPanelOptionsAudio::OnSaveAndExit (0x005736d0) when the player confirms audio option changes.
 * 
 * Calling Convention & Registers: 32-bit x86 MSVC __thiscall (this = CPanelOptionsAudio* in ECX, 0 stack args, plain ret, void return). Spills this into [esp+0x4] (accessed as [esp+0x10] inside the loop after saving EBX/EBP/ESI). Register assignment: EDI = signed loop index i (initialized to 0 before the entry guard), EBX = &this->m_lstControls (ecx+0x810), EBP = &this->m_lstLabels (ecx+0x2c4), ESI = extracted nValue.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CPanelOptionsAudio: +0x2c4 CGuiListBox m_lstLabels (0x54c B), +0x810 CGuiListBox m_lstControls (0x54c B), +0xd00 int32_t m_nOptionCount.
 * - CGuiListBox::GetItem(int32_t) (0x00521bd0, __thiscall, ret 0x4) returns CGuiControl*.
 * - CGuiControl virtual downcasts: slot 16 (+0x40) AsCGuiLabel() (toggle label with StrRef at +0x1c4, where 0x93 = On/Enabled), slot 17 (+0x44) AsCGuiLabelAlt() (caption label with option StrRef at +0x1c4), slot 20 (+0x50) AsCGuiSlider() (slider value int32_t at +0xac).
 * - CAppManager (g_pAppManager): +0xb8 CAudioSettings* m_pAudioSettings, storing int32_t volumes at +0x90 (StrRef 0x87), +0x94 (StrRef 0x88), +0x98 (StrRef 0x89), and +0x9c (StrRef 0x8a).
 * - Global table g_aAudioOptionStrRefs[] identifies which row corresponds to the EnviroFX toggle (StrRef 0x1fbff); case 0x1fbff updates global bool g_bEnviroFxEnabled and calls __cdecl WriteIniInt("Sound", "EnviroFX", nValue, 0) (0x00597ef0, cleaned via add esp, 0x10).
 * 
 * Edge Cases & Invariants: If m_nOptionCount <= 0, the function exits immediately without pushing EBX/EBP/ESI. Unrecognized caption StrRefs fall through the switch harmlessly. Modders adding custom audio options must extend both g_aAudioOptionStrRefs and the switch table while preserving the StrRef-to-control-type mapping.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) Codegen Rationale: Declaring uninitialized int32_t nValue at function scope outside the for loop together with inline GetStrRef()/GetValue() accessors aligns MSVC 7.1 /G7's callee-saved register coloring (EDI=i, ESI=nValue, EBX=&m_lstControls, EBP=&m_lstLabels, this spilled to [esp+0x4]), enabling the /G7 pass to emit all five Pentium 4 tuning idioms—cmp [ecx+0xd00], edi; dual lea esp, [esp+0x0] loop alignment; cmp [eax+0x1c4], 0x93; sub eax, 0x1; and add edi, 0x1 / cmp edi, [eax+0xd00]—matching all 85/85 instructions byte-for-byte with zero stack delta.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CGuiSlider {
public:
    uint8_t m_pad00[0xac];
    int32_t m_nValue;
    int32_t GetValue() const { return m_nValue; }
};

class CGuiLabel {
public:
    uint8_t m_pad00[0x1c4];
    uint32_t m_nStrRef;
    uint32_t GetStrRef() const { return m_nStrRef; }
};

class CGuiControl {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual CGuiLabel* AsCGuiLabel();
    virtual CGuiLabel* AsCGuiLabelAlt();
    virtual void V12(); virtual void V13();
    virtual CGuiSlider* AsCGuiSlider();
};

class CGuiListBox {
public:
    CGuiControl* GetItem(int32_t nIndex);
};

class CAudioSettings {
public:
    uint8_t m_pad00[0x90];
    int32_t m_nMasterVolume;
    int32_t m_nMusicVolume;
    int32_t m_nVoiceVolume;
    int32_t m_nSfxVolume;
};

class CAppManager {
public:
    uint8_t m_pad00[0xb8];
    CAudioSettings* m_pAudioSettings;
};

extern int32_t g_aAudioOptionStrRefs[];
extern CAppManager* g_pAppManager;
extern bool g_bEnviroFxEnabled;
extern void __cdecl WriteIniInt(const char* szSection, const char* szKey, int32_t nValue, int32_t bFlush);

class CPanelOptionsAudio {
public:
    uint8_t m_pad00[0x2c4];
    CGuiListBox m_lstLabels;
    uint8_t m_pad2C5[0x54b];
    CGuiListBox m_lstControls;
    uint8_t m_pad811[0x4ef];
    int32_t m_nOptionCount;

    void ConfirmSaveChanges();
};

void CPanelOptionsAudio::ConfirmSaveChanges() {
    int32_t nValue;
    for (int32_t i = 0; i < m_nOptionCount; ++i) {
        if (g_aAudioOptionStrRefs[i] == 0x1fbff) {
            nValue = (m_lstControls.GetItem(i)->AsCGuiLabel()->GetStrRef() == 0x93) ? 1 : 0;
        } else {
            nValue = m_lstControls.GetItem(i)->AsCGuiSlider()->GetValue();
        }
        switch (m_lstLabels.GetItem(i)->AsCGuiLabelAlt()->GetStrRef()) {
        case 0x87:
            g_pAppManager->m_pAudioSettings->m_nMasterVolume = nValue;
            break;
        case 0x88:
            g_pAppManager->m_pAudioSettings->m_nMusicVolume = nValue;
            break;
        case 0x89:
            g_pAppManager->m_pAudioSettings->m_nVoiceVolume = nValue;
            break;
        case 0x8a:
            g_pAppManager->m_pAudioSettings->m_nSfxVolume = nValue;
            break;
        case 0x1fbff:
            g_bEnviroFxEnabled = (nValue != 0);
            WriteIniInt("Sound", "EnviroFX", nValue, 0);
            break;
        }
    }
}
