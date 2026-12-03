// Function: je_crt_00530810
// Address:  0x00530810 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:38:45.629Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530810
/*
 * Notes:
 * UTF-8 aware backspace handler at 0x00530810 (Engine_Runtime_CRT.cpp) for a text input edit box whose 12-byte engine string resides at this+0x173c. It filters incoming event tokens against constant 1 and an alternate event sentinel address, then clamps the trailing slice length to at most 6 bytes (the maximum length of a legacy UTF-8 sequence) and extracts it via Right(nTailLen). If the string is empty it returns early; otherwise, if the final byte is ASCII (bit 7 clear), it deletes 1 byte. For multibyte UTF-8 characters (bit 7 set), it walks backward using index [nTailLen - nDel], incrementing nDel over continuation bytes until encountering a leading byte with bits 0xC0 set or exhausting nTailLen, then applies Left(GetLength() - nDel) via SetText. Modders localizing Jade Empire UI text input into non-ASCII scripts can rely on this routine preserving valid UTF-8 codepoint boundaries during deletion.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    ~CString0C();
    int32_t GetLength();
    CString0C Right(int32_t nCount);
    CString0C Left(int32_t nCount);
    const char* CStr();
};

struct CEditBox {
    int32_t m_pad[1487];
    CString0C m_sText;
    void SetText(const CString0C& sText);
    void OnBackspace(int32_t nArg0, const void* pEvent);
};

extern const int32_t g_altEvent;

void CEditBox::OnBackspace(int32_t nArg0, const void* pEvent) {
    if (pEvent != (const void*)1 && pEvent != &g_altEvent) {
        return;
    }
    int32_t nTailLen = m_sText.GetLength();
    if (nTailLen > 6) {
        nTailLen = 6;
    }
    int32_t nDel = 1;
    CString0C sTail = m_sText.Right(nTailLen);
    if (nTailLen == 0) {
        return;
    }
    if ((sTail.CStr()[nTailLen - nDel] & 0x80) == 0) {
        nDel = 1;
    } else {
        while (nDel < nTailLen) {
            if ((sTail.CStr()[nTailLen - nDel] & 0x80) != 0) {
                nDel++;
            }
            if ((sTail.CStr()[nTailLen - nDel] & 0xc0) == 0xc0) {
                break;
            }
        }
    }
    SetText(m_sText.Left(m_sText.GetLength() - nDel));
}
