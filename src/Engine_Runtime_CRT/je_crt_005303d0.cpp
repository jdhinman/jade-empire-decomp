// Function: je_crt_005303d0
// Address:  0x005303d0 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:26:12.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005303d0
/*
 * Notes:
 * Updates the stored text buffer and visible text widget of a BioWare Aurora text-entry UI panel (CGuiTextInputPanel::SetInputText, __thiscall, 1 stack arg, ret 0x4).
 * 
 * Parameters & key struct offsets:
 * - this (ECX): text-input panel instance.
 * - sText ([esp+0x34]): const CExoString& containing the new input string.
 * - 0x66c: CGuiTextControl m_textDisplay, the on-screen label/edit widget displaying the current input.
 * - 0xe3e4: CExoString m_sInputText (12-byte string: m_sString, m_nBufferLength, m_nAllocId), storing the canonical text without any trailing underscore indicator.
 * 
 * Algorithm & side effects:
 * 1. Assigns m_sInputText = sText via CExoString::operator=.
 * 2. Copy-constructs a local display string sDisplay(m_sInputText).
 * 3. Checks sDisplay.GetLength() < 20 (0x14, the maximum character limit). When shorter than 20 characters, appends "_" via implicit CExoString(const char*) conversion and CExoString::operator+ so the user sees a trailing underscore indicator for the next character slot.
 * 4. Calls m_textDisplay.SetText(sDisplay) and destroys sDisplay on exit.
 * 
 * Codegen: Local frame is 0x24 bytes (three 12-byte CExoString slots) under MSVC 7.1 /EHsc with SEH states 0 -> 1 -> 2 -> 1 -> 0 -> -1. Writing `sDisplay = sDisplay + "_"` matches the exact temporary slot ordering and register allocation.
 */

class CExoString {
public:
    CExoString(const char* pText);
    CExoString(const CExoString& other);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
    int GetLength() const;

    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;
};

class CGuiTextControl {
public:
    void SetText(const CExoString& sText);
    unsigned char m_pad00[0x10];
};

class CGuiTextInputPanel {
public:
    void SetInputText(const CExoString& sText);

    unsigned char m_pad00[0x66c];
    CGuiTextControl m_textDisplay;
    unsigned char m_pad67c[0xe3e4 - 0x67c];
    CExoString m_sInputText;
};

void CGuiTextInputPanel::SetInputText(const CExoString& sText) {
    m_sInputText = sText;
    CExoString sDisplay(m_sInputText);
    if (sDisplay.GetLength() < 20) {
        sDisplay = sDisplay + "_";
    }
    m_textDisplay.SetText(sDisplay);
}
