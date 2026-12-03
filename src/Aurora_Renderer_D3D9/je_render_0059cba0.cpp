// Function: je_render_0059cba0
// Address:  0x0059cba0 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:32:13.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cba0
/*
 * Notes:
 * GetOrCreateFont is a cdecl renderer cache lookup-or-create function for 0xc8-byte font/asset objects stored in the global dynamic array g_fontList. It first queries FindFont(szName); on a cache hit it increments m_nRefCount (+0x04) and returns the cached instance immediately. On a cache miss, it allocates a 0xc8-byte CFont(szName, 0) via operator new under EH state 0, sets the option flag byte at +0xb8 (m_bFlagB8), loads the asset data via pFont->Load(&pFont->m_name6C), appends pFont to g_fontList (inlining CExoArrayList::Add with initial capacity 8 and 2x geometric growth), increments m_nRefCount (+0x04), and returns the new pointer. Modders replacing or preloading custom fonts can hook GetOrCreateFont or inspect g_fontList.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CFont {
public:
    uint32_t m_pad00;
    int32_t m_nRefCount;
    uint8_t m_pad08[0x64];
    uint8_t m_name6C[0x4c];
    uint8_t m_bFlagB8;
    uint8_t m_padB9[0x0f];

    CFont(const char* szName, int32_t flag);
    void Load(void* pName);
};

class CFontList {
public:
    CFont** m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
    void Add(CFont* p) {
        if (m_nNum == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pData[m_nNum] = p;
        m_nNum++;
    }
};

extern CFont* FindFont(const char* szName);
extern CFontList g_fontList;

CFont* GetOrCreateFont(const char* szName, uint8_t bFlag) {
    CFont* pFont = FindFont(szName);
    if (pFont != 0) {
        pFont->m_nRefCount++;
        return pFont;
    }
    pFont = new CFont(szName, 0);
    pFont->m_bFlagB8 = bFlag;
    pFont->Load(&pFont->m_name6C);
    g_fontList.Add(pFont);
    pFont->m_nRefCount++;
    return pFont;
}
