// Function: je_render_00647060
// Address:  0x00647060 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:26:50.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647060
/*
 * Notes:
 * CAurFontCache::CacheString (Aurora_Renderer_D3D9.cpp / aurrenderdx.cpp, VA 0x00647060) ensures all UTF-16 glyphs in a localized string are present in the renderer's LRU glyph cache, queuing any missing or unbaked glyphs.
 * 
 * Parameters & Layout:
 * - __thiscall (const unsigned short* pText, const SFontStyle* pStyle), ret 0x8.
 * - SFontStyle: +0x01 `m_nLatinFont` (used for code points < 0x3000), +0x02 `m_nCjkFont` (used for CJK code points >= 0x3000).
 * - CAurFontCache: +0x20 `SLruNode* m_pLruHead`, +0x24 `SLruNode* m_pLruTail`, +0x2c `stdext::hash_map<SGlyphKey, SGlyphEntry, SGlyphKeyTraits> m_glyphMap` (with `_Myhead` at +0x34).
 * - SGlyphEntry: +0x00 `unsigned char m_nPage` (0xff = pending/unbaked), +0x10 `SLruNode* m_pLruNode` (map node offset +0x1c).
 * 
 * Algorithm & Callers:
 * - Iterates over UTF-16 characters until NUL. Builds `SGlyphKey{wChar, nFontIndex}` and looks it up via `m_glyphMap.find` (0x643a90).
 * - On hit, promotes the glyph's `SLruNode` to `m_pLruHead` in the doubly-linked LRU list; if `m_nPage == 0xff`, sets `bChanged = 1`.
 * - On miss, calls `AddGlyph` (0x646e60) and sets `bChanged = 1`.
 * - Returns 1 if any glyph was added or remains pending (used by callers at 0x5dae1e and 0x647a5e to drive glyph atlas baking).
 * 
 * Codegen:
 * - Using real MSVC 7.1 `stdext::hash_map` with inlined `FindGlyph` reproduces exact `ebp` allocation (`pStyle`, reloaded after LRU unlink), `eax`/`edx` scratch coloring, and dead-arg slot reuse (`[esp+0x18]`) for `SGlyphKey`.
 */

#include <hash_map>

struct SFontStyle {
    unsigned char m_nUnknown0;
    unsigned char m_nLatinFont;
    unsigned char m_nCjkFont;
};

struct SGlyphKey {
    unsigned short m_wChar;
    unsigned char m_nFontIndex;

    bool operator<(const SGlyphKey& rhs) const {
        if (m_nFontIndex != rhs.m_nFontIndex) return m_nFontIndex < rhs.m_nFontIndex;
        return m_wChar < rhs.m_wChar;
    }
};

struct SGlyphKeyTraits : public stdext::hash_compare<SGlyphKey> {
    size_t operator()(const SGlyphKey& k) const {
        return ((size_t)k.m_nFontIndex << 16) + k.m_wChar;
    }
    bool operator()(const SGlyphKey& a, const SGlyphKey& b) const {
        return a < b;
    }
};

struct SLruNode {
    SLruNode* m_pNext;
    SLruNode* m_pPrev;
};

struct SGlyphEntry {
    unsigned char m_nPage;
    unsigned char m_pad01[0x0f];
    SLruNode* m_pLruNode;
};

typedef stdext::hash_map<SGlyphKey, SGlyphEntry, SGlyphKeyTraits> CGlyphHashMap;

class CAurFontCache {
public:
    unsigned char m_pad00[0x20];
    SLruNode* m_pLruHead;
    SLruNode* m_pLruTail;
    unsigned char m_pad28[0x04];
    CGlyphHashMap m_glyphMap;

    void AddGlyph(const SGlyphKey& key);

    __forceinline SGlyphEntry* FindGlyph(const SGlyphKey& key) {
        CGlyphHashMap::iterator it = m_glyphMap.find(key);
        if (it == m_glyphMap.end()) {
            return 0;
        }
        SLruNode* pNode = it->second.m_pLruNode;
        if (m_pLruHead != m_pLruTail && pNode != 0 && pNode != m_pLruHead) {
            pNode->m_pNext->m_pPrev = pNode->m_pPrev;
            if (pNode == m_pLruTail) {
                m_pLruTail = m_pLruTail->m_pNext;
            } else {
                pNode->m_pPrev->m_pNext = pNode->m_pNext;
            }
            pNode->m_pNext = 0;
            pNode->m_pPrev = m_pLruHead;
            m_pLruHead->m_pNext = pNode;
            m_pLruHead = pNode;
        }
        return &it->second;
    }

    int CacheString(const unsigned short* pText, const SFontStyle* pStyle);
};

int CAurFontCache::CacheString(const unsigned short* pText, const SFontStyle* pStyle) {
    int bChanged = 0;
    const unsigned short* pCur = pText;
    while (*pCur != 0) {
        SGlyphKey key;
        unsigned short wChar = *pCur;
        unsigned char nFont = (wChar < 0x3000) ? pStyle->m_nLatinFont : pStyle->m_nCjkFont;
        key.m_nFontIndex = nFont;
        key.m_wChar = wChar;
        SGlyphEntry* pEntry = FindGlyph(key);
        if (pEntry == 0) {
            AddGlyph(key);
            bChanged = 1;
        } else if (pEntry->m_nPage == 0xff) {
            bChanged = 1;
        }
        ++pCur;
    }
    return bChanged;
}
