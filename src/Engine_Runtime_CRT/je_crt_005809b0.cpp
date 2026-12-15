// Function: je_crt_005809b0
// Address:  0x005809b0 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:14:52.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005809b0
/*
 * Notes:
 * Displays a HUD money/silver notification (`CGuiNotificationManager::ShowMoneyNotification(int32_t nAmount)`) in `Engine_Runtime_CRT.cpp`.
 * 
 * Algorithm & behavior:
 * 1. Default-constructs a local 12-byte `CExoString sMessage` (EH unwind state 0).
 * 2. Fetches the localized format string from `g_pExoApp->GetTlkTable()->GetSimpleString(0xB4F1, 1, 0)` (global app pointer at `0x0076C924`, `CTlkTable*` at offset `+0xBC`, StrRef `46321`) into `CExoString sFormat` (EH state 1).
 * 3. Calls variadic `__cdecl CExoString::Format(sFormat.CStr(), nAmount)` to format the silver amount into `sMessage`.
 * 4. Constructs two by-value `CExoString` arguments on the stack — `"ui_i_money"` (icon resource name, EH state 2 while copying `sMessage`) and a copy of `sMessage` — and invokes `AddNotification(sMessage, CExoString("ui_i_money"))` (`0x00580840`), which cleans the 24 bytes of arguments.
 * 5. Destroys `sFormat` and `sMessage` in reverse order and restores the SEH chain.
 * 
 * Codegen note: Accessing `CTlkTable*` via the inline `CExoApp::GetTlkTable()` getter shifts MSVC 7.1's scratch register phase to `eax`/`edx`/`ecx`, and MSVC reuses the 12-byte `__cdecl Format` argument stack area directly for the by-value `CExoString("ui_i_money")` parameter.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    CExoString(const char* szSource);
    CExoString(const CExoString& other);
    ~CExoString();

    const char* CStr() const;
    void __cdecl Format(const char* szFormat, ...);
};

class CTlkTable {
public:
    CExoString GetSimpleString(uint32_t nStrRef, int32_t bGender, int32_t bFlag);
};

class CExoApp {
public:
    uint8_t m_pad00[0xbc];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() {
        return m_pTlkTable;
    }
};

extern CExoApp* g_pExoApp;

class CGuiNotificationManager {
public:
    void AddNotification(CExoString sText, CExoString sIcon);
    void ShowMoneyNotification(int32_t nAmount);
};

void CGuiNotificationManager::ShowMoneyNotification(int32_t nAmount) {
    CExoString sMessage;
    CExoString sFormat = g_pExoApp->GetTlkTable()->GetSimpleString(0xb4f1, 1, 0);
    sMessage.Format(sFormat.CStr(), nAmount);
    AddNotification(sMessage, CExoString("ui_i_money"));
}
