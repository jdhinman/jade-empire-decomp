// Function: je_crt_0052fb50
// Address:  0x0052fb50 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:21:39.440Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fb50
/*
 * Notes:
 * CGuiNameEntryPanel::UpdateNameDisplay(const CExoString& sName) stores the current character/profile name entry string and refreshes the on-screen text label, appending a trailing underscore caret when the string has fewer than 20 characters.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> edi): CGuiNameEntryPanel UI panel instance.
 * - this + 0x66C (m_cNameDisplay): embedded CGuiTextControl label updated via SetText(const CExoString&).
 * - this + 0x173C (m_sEnteredName): stored 12-byte CExoString holding the raw entered name.
 * - sName (stack +0x4, ret 0x4): const CExoString& input name.
 * 
 * Algorithm & Side Effects:
 * 1. Assigns m_sEnteredName = sName via CExoString::operator=.
 * 2. Copy-constructs local CExoString sDisplay(m_sEnteredName) under C++ EH unwinding.
 * 3. Checks sDisplay.GetLength() < 20 (0x14). If true, constructs a named local CExoString sUnderscore("_"), concatenates sDisplay = sDisplay + sUnderscore, and destroys the temporary result and sUnderscore.
 * 4. Calls m_cNameDisplay.SetText(sDisplay) and destroys sDisplay on exit.
 * 
 * Compiler Codegen:
 * Declaring sUnderscore as a named local inside the if block assigns it the lower stack slot (esp+0x14) ahead of the operator+ return temporary (esp+0x20) and reproduces all 55 instructions with stack_delta=0.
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

    CExoString& operator=(const CExoString& sOther);
    CExoString operator+(const CExoString& sOther) const;
    int GetLength() const;
};

class CGuiTextControl {
public:
    int m_nReserved;

    void SetText(const CExoString& sText);
};

class CGuiNameEntryPanel {
public:
    unsigned char m_pad00[0x66C];
    CGuiTextControl m_cNameDisplay;
    unsigned char m_pad670[0x173C - 0x670];
    CExoString m_sEnteredName;

    void UpdateNameDisplay(const CExoString& sName);
};

void CGuiNameEntryPanel::UpdateNameDisplay(const CExoString& sName) {
    m_sEnteredName = sName;
    CExoString sDisplay(m_sEnteredName);
    if (sDisplay.GetLength() < 20) {
        CExoString sUnderscore("_");
        sDisplay = sDisplay + sUnderscore;
    }
    m_cNameDisplay.SetText(sDisplay);
}
