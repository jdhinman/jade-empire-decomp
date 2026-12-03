// Function: je_crt_00530b40
// Address:  0x00530b40 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:39:22.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530b40
/*
 * Notes:
 * UTF-8 aware backspace handler at 0x00530b40 (Engine_Runtime_CRT.cpp) for a companion text input panel whose 12-byte engine string resides at this+0xe3e4 (sister routine to 0x00530810 at offset +0x173c). It checks the event token against constant 1 and an alternate event sentinel address, clamps the trailing inspection window to at most 6 bytes, and extracts it via Right(nTailLen). On non-empty strings, ASCII trailing bytes delete 1 byte while multibyte UTF-8 sequences walk backward over continuation bytes via [nTailLen - nDel] until a leading byte with bits 0xC0 set is reached or nTailLen is exhausted, then commit Left(GetLength() - nDel) through the panel SetText method (0x005303d0). Modders localizing profile or save-name inputs into UTF-8 scripts can rely on this routine keeping multibyte codepoints intact.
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

struct CEditBoxAlt {
    int32_t m_pad[14585];
    CString0C m_sText;
    void SetText(const CString0C& sText);
    void OnBackspace(int32_t nArg0, const void* pEvent);
};

extern const int32_t g_altEvent;

void CEditBoxAlt::OnBackspace(int32_t nArg0, const void* pEvent) {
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
