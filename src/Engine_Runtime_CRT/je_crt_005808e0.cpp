// Function: je_crt_005808e0
// Address:  0x005808e0 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:12:37.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005808e0
/*
 * Notes:
 * CGuiStatusOverlay::ShowExperienceGain(int nExperiencePoints) formats and queues an experience-gain HUD notification banner paired with the "ui_ex_xpoints" icon resource reference.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CGuiStatusOverlay HUD notification controller.
 * - nExperiencePoints (stack +0x4, ret 0x4): integer XP amount to display.
 * - g_pClientExoApp + 0xBC: pointer to global CTlkTable accessed via CClientExoApp::GetTlkTable().
 * - CExoString (12 bytes): char* m_sString (+0x0), uint32_t m_nBufferLength (+0x4), int32_t m_nPoolId (+0x8).
 * 
 * Algorithm & Side Effects:
 * Default-constructs sFormatted, fetches localized format template StrRef 0xB4F0 (46320) via CTlkTable::GetSimpleString(0xB4F0, 1, 0) into sFormat, formats sFormatted with CExoString::Format(sFormat.CStr(), nExperiencePoints), and calls QueueNotification(sFormatted, CExoString("ui_ex_xpoints")) passing both CExoStrings by value (callee pops 0x18). Destroys sFormat then sFormatted under C++ EH.
 * 
 * Compiler Codegen:
 * Using inline GetTlkTable() matches MSVC 7.1's scratch register phase (eax/ecx/edx) and reuses the 12-byte __cdecl variadic Format arg slot for the second by-value CExoString argument.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* sSource);
    CExoString(const CExoString& sOther);
    ~CExoString();

    const char* CStr() const;
    void Format(const char* sFormat, ...);
};

class CTlkTable {
public:
    CExoString GetSimpleString(uint32_t nStrRef, int bUseMale, int bUnused);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xBC];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CClientExoApp* g_pClientExoApp;

class CGuiStatusOverlay {
public:
    void QueueNotification(CExoString sText, CExoString sIconResRef);
    void ShowExperienceGain(int nExperiencePoints);
};

void CGuiStatusOverlay::ShowExperienceGain(int nExperiencePoints) {
    CExoString sFormatted;
    CExoString sFormat = g_pClientExoApp->GetTlkTable()->GetSimpleString(0xB4F0, 1, 0);
    sFormatted.Format(sFormat.CStr(), nExperiencePoints);
    QueueNotification(sFormatted, CExoString("ui_ex_xpoints"));
}
