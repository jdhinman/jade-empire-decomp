// Function: je_crt_0052fdb0
// Address:  0x0052fdb0 (458 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:55:46.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fdb0
/*
 * Notes:
 * CGuiKeyboardPanel::LoadKeyboardLabels populates the key-button text labels for the on-screen virtual keyboard UI from a localized 2DA table (table ID 0x5F), converting Unicode code points to UTF-8 via Win32 WideCharToMultiByte, with an ASCII 'A'+i fallback when the 2DA is unavailable.
 * 
 * Class Layout & Globals:
 * - this (CGuiKeyboardPanel*): m_aKeyButtons array at +0xBF4 (element stride 0x2C4 bytes, CGuiKeyButton::SetText at 0x00529280); m_nNumKeys (int) at +0xE418.
 * - g_pRules (0x0076C928): provides m_p2DAArrays (+0x00) -> Get2DA(0x5F) (0x0065E030).
 * - WideCharToMultiByte (IAT 0x006E10D0): Win32 UTF-8 (CP_UTF8 = 0xFDE9) encoder.
 * 
 * Algorithm:
 * 1. Initializes sTemp ("                          ", 26 spaces) and sColName ("Label"), then fetches p2DA = g_pRules->m_p2DAArrays->Get2DA(0x5F).
 * 2. If p2DA == NULL: loops i in [0, m_nNumKeys), formats "%c" with i + 0x41 ('A') via CExoString::Format (0x00653FC0), and sets m_aKeyButtons[i].SetText(sTemp).
 * 3. If p2DA != NULL: initializes wc[2] = L" " and for each key i reads column "Label" via C2DA::GetINTEntry (0x00658620), assigns wc[0] = (unsigned short)nCodePoint, queries UTF-8 byte length via WideCharToMultiByte(CP_UTF8, 0, wc, 1, szUtf8, 0, NULL, NULL), and when nLen > 0 encodes into char szUtf8[5], null-terminates szUtf8[nLen], assigns sTemp = szUtf8, and calls m_aKeyButtons[i].SetText(sTemp).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /GS /EHsc) protects the 5-byte char buffer szUtf8[5] with a /GS security cookie (0x006B2A40), installs 3 SEH unwind states for the CExoString locals, and emits a single 32-bit immediate store (0x20) for L" " initialization.
 */

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned int CodePage,
    unsigned long dwFlags,
    const unsigned short* lpWideCharStr,
    int cchWideChar,
    char* lpMultiByteStr,
    int cbMultiByte,
    const char* lpDefaultChar,
    int* lpUsedDefaultChar);

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    CExoString(const char* szString);
    ~CExoString();
    CExoString& operator=(const char* szString);
    void Format(const char* szFormat, ...);
};

class C2DA
{
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

class C2DAArrayManager
{
public:
    C2DA* Get2DA(int nTableId);
};

struct CRules
{
    C2DAArrayManager* m_p2DAArrays;
};

extern CRules* g_pRules;

class CGuiKeyButton
{
public:
    unsigned char m_pad00[0x2c4];

    void SetText(const CExoString& sText);
};

class CGuiKeyboardPanel
{
public:
    unsigned char m_pad00[0xbf4];
    CGuiKeyButton m_aKeyButtons[77];
    unsigned char m_padE0E8[0x330];
    int m_nNumKeys;

    void LoadKeyboardLabels();
};

void CGuiKeyboardPanel::LoadKeyboardLabels()
{
    CExoString sTemp("                          ");
    CExoString sColName("Label");

    C2DA* p2DA = g_pRules->m_p2DAArrays->Get2DA(0x5f);
    if (p2DA == 0)
    {
        for (int i = 0; i < m_nNumKeys; i++)
        {
            sTemp.Format("%c", i + 0x41);
            m_aKeyButtons[i].SetText(sTemp);
        }
    }
    else
    {
        CExoString sUnused;
        unsigned short wc[2] = L" ";
        int nCodePoint;
        char szUtf8[5];

        for (int i = 0; i < m_nNumKeys; i++)
        {
            p2DA->GetINTEntry(i, sColName, &nCodePoint);
            wc[0] = (unsigned short)nCodePoint;
            int nLen = WideCharToMultiByte(0xfde9, 0, wc, 1, szUtf8, 0, 0, 0);
            if (nLen > 0)
            {
                WideCharToMultiByte(0xfde9, 0, wc, 1, szUtf8, 5, 0, 0);
                szUtf8[nLen] = '\0';
                sTemp = szUtf8;
                m_aKeyButtons[i].SetText(sTemp);
            }
        }
    }
}
