// Function: je_render_00646e60
// Address:  0x00646e60 (505 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:03:34.337Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646e60
/*
 * Notes:
 * CGlyphCache::AllocateGlyph(const GlyphKey* pKey) (Aurora_Renderer_D3D9.cpp, __thiscall) allocates or evicts a texture-atlas glyph slot in the D3D9 font glyph cache, enqueues an asynchronous glyph rasterization/load job, updates the LRU linked list and hash map, and returns a pointer to the inserted GlyphEntry.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CGlyphCache*`): `m_nTextureWidth` (+0x00), `m_nCellWidth` (+0x14), `m_nCellHeight` (+0x18), `m_nUsedSlots` (+0x1c), `m_lruList` (`m_pHead` +0x20, `m_pTail` +0x24), `m_nMaxSlots` (+0x28), `m_glyphMap` (`stdext::hash_map<GlyphKey, GlyphEntry>` at +0x2c, sentinel head at +0x34), `m_nCols` (+0x58).
 * - `pKey` (`const GlyphKey*`): 4-byte key `{ unsigned short m_ch; unsigned char m_style; unsigned char m_pad; }`.
 * - `GlyphEntry` (0x20 bytes): `m_status` (+0x00, 0xff), `m_key` (+0x02), `m_y` (+0x06), `m_x` (+0x08), signed `m_width`/`m_height`/`m_advance` (+0x0a..+0x0c, initialized to -1), `m_pLruNode` (+0x10), `m_texOffset` (+0x14), `m_flags` (+0x18, 0), `m_pageIndex` (+0x1c).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nUsedSlots < m_nMaxSlots`, allocates the next grid cell (`x = m_nCellWidth * (m_nUsedSlots % m_nCols)`, `y = m_nCellHeight * (m_nUsedSlots / m_nCols)`, `m_texOffset = y * m_nTextureWidth + x`, `m_pageIndex = 0`) and increments `m_nUsedSlots`.
 * 2. Otherwise, evicts the LRU tail (`m_lruList.m_pTail->m_pEntry`), copies its `(m_x, m_y, m_texOffset, m_pageIndex)`, and erases its old key from `m_glyphMap`.
 * 3. Inserts `(*pKey, entry)` into `m_glyphMap`, allocates a 0x28-byte `GlyphLoadJob` linked to `this` and `*pKey`, and inserts `{ { pKey->m_ch * 8, 4 }, pJob }` into `g_pGlyphLoadQueue`.
 * 4. Links the new `GlyphEntry` to a newly allocated `GlyphLruNode` pushed to the front (`PushFront`) when allocating a fresh slot, or reuses `m_lruList.m_pTail` and calls `MoveToFront` on eviction.
 * 5. Looks up `*pKey` via `FindGlyph` and returns `&it->second` (or NULL if not found).
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` emits a 0x58-byte stack frame without `/GS` cookie, `or al, 0xff` for the signed `-1` glyph metrics, dead argument-slot reuse (`[esp+0x6c]`) for `bNewSlot` and `hash_map::find` iterators, and dual return epilogues with `xor esi, esi` for the nullable `FindGlyph` return path.
 */

#include <stddef.h>

void* operator new(size_t size);

struct GlyphKey {
    unsigned short m_ch;
    unsigned char m_style;
    unsigned char m_pad;
};

struct GlyphLruNode;

struct GlyphEntry {
    unsigned char m_status;
    unsigned char m_pad01;
    GlyphKey m_key;
    unsigned short m_y;
    unsigned short m_x;
    signed char m_width;
    signed char m_height;
    signed char m_advance;
    unsigned char m_pad0d;
    unsigned char m_pad0e;
    unsigned char m_pad0f;
    GlyphLruNode* m_pLruNode;
    unsigned int m_texOffset;
    unsigned int m_flags;
    unsigned char m_pageIndex;
    unsigned char m_pad1d;
    unsigned char m_pad1e;
    unsigned char m_pad1f;

    GlyphEntry() {
        m_width = -1;
        m_height = -1;
        m_advance = -1;
    }
};

struct GlyphLruNode {
    GlyphLruNode* m_pPrev;
    GlyphLruNode* m_pNext;
    GlyphEntry* m_pEntry;
};

struct GlyphLruList {
    GlyphLruNode* m_pHead;
    GlyphLruNode* m_pTail;

    void MoveToFront(GlyphLruNode* pNode);

    void PushFront(GlyphLruNode* pNode) {
        if (m_pHead == 0) {
            pNode->m_pPrev = 0;
            pNode->m_pNext = 0;
            m_pHead = pNode;
            m_pTail = pNode;
        } else {
            pNode->m_pPrev = 0;
            pNode->m_pNext = m_pHead;
            m_pHead->m_pPrev = pNode;
            m_pHead = pNode;
        }
    }
};

struct GlyphMapPair {
    GlyphKey first;
    GlyphEntry second;

    GlyphMapPair(const GlyphKey& k, const GlyphEntry& e) : first(k), second(e) {}
};

struct GlyphMapNode {
    GlyphMapNode* m_pNext;
    GlyphMapNode* m_pPrev;
    GlyphKey m_key;
    GlyphEntry m_value;
};

struct GlyphMapIter {
    GlyphMapNode* m_pNode;
};

struct GlyphMapInsertResult {
    GlyphMapIter first;
    bool second;
};

struct GlyphHashMap {
    unsigned char m_pad00[0x08];
    GlyphMapNode* m_pHead;
    unsigned char m_pad0c[0x20];

    unsigned int erase(const GlyphKey& key);
    GlyphMapInsertResult insert(const GlyphMapPair& val);
    GlyphMapIter find(const GlyphKey& key);
};

class CGlyphCache;

struct GlyphLoadJob {
    unsigned int m_00;
    unsigned int m_04;
    unsigned int m_08;
    unsigned int m_0c;
    unsigned int m_10;
    unsigned int m_14;
    GlyphKey m_key;
    CGlyphCache* m_pCache;
    unsigned int m_20;
    unsigned int m_24;
};

struct GlyphQueueKey {
    unsigned int m_charOffset;
    unsigned int m_size;
};

struct GlyphQueuePair {
    GlyphQueueKey first;
    GlyphLoadJob* second;

    GlyphQueuePair(const GlyphQueueKey& k, GlyphLoadJob* j) : first(k), second(j) {}
};

struct GlyphQueueInsertResult {
    void* first;
    bool second;
};

struct GlyphLoadQueue {
    GlyphQueueInsertResult insert(const GlyphQueuePair& val);
};

extern GlyphLoadQueue* g_pGlyphLoadQueue;

class CGlyphCache {
public:
    unsigned int m_nTextureWidth;
    unsigned char m_pad04[0x10];
    unsigned int m_nCellWidth;
    unsigned int m_nCellHeight;
    unsigned int m_nUsedSlots;
    GlyphLruList m_lruList;
    unsigned int m_nMaxSlots;
    GlyphHashMap m_glyphMap;
    unsigned int m_nCols;

    GlyphEntry* FindGlyph(const GlyphKey* pKey) {
        GlyphEntry* pRet = 0;
        GlyphMapIter it = m_glyphMap.find(*pKey);
        if (it.m_pNode != m_glyphMap.m_pHead) {
            pRet = &it.m_pNode->m_value;
        }
        return pRet;
    }

    GlyphEntry* AllocateGlyph(const GlyphKey* pKey);
};

GlyphEntry* CGlyphCache::AllocateGlyph(const GlyphKey* pKey) {
    GlyphEntry entry;
    entry.m_key = *pKey;
    entry.m_status = 0xff;
    entry.m_flags = 0;

    int bNewSlot = 0;
    if (m_nUsedSlots < m_nMaxSlots) {
        entry.m_pageIndex = 0;
        bNewSlot = 1;
        unsigned short x = (unsigned short)(m_nCellWidth * (m_nUsedSlots % m_nCols));
        unsigned short y = (unsigned short)(m_nCellHeight * (m_nUsedSlots / m_nCols));
        entry.m_y = y;
        entry.m_x = x;
        entry.m_texOffset = (unsigned int)y * m_nTextureWidth + (unsigned int)x;
        m_nUsedSlots++;
    } else {
        GlyphEntry* pOld = m_lruList.m_pTail->m_pEntry;
        entry.m_x = pOld->m_x;
        entry.m_y = pOld->m_y;
        entry.m_texOffset = pOld->m_texOffset;
        entry.m_pageIndex = pOld->m_pageIndex;
        GlyphKey oldKey = pOld->m_key;
        m_glyphMap.erase(oldKey);
    }

    m_glyphMap.insert(GlyphMapPair(*pKey, entry));

    unsigned int charOffset = ((unsigned int)pKey->m_ch) * 8;
    GlyphLoadJob* pJob = new GlyphLoadJob;
    pJob->m_08 = 4;
    pJob->m_0c = 4;
    pJob->m_pCache = this;
    pJob->m_00 = 0;
    pJob->m_04 = 0;
    pJob->m_key = *pKey;
    pJob->m_20 = 0;

    GlyphQueueKey qKey;
    qKey.m_charOffset = charOffset;
    qKey.m_size = 4;
    GlyphQueueInsertResult qRes = g_pGlyphLoadQueue->insert(GlyphQueuePair(qKey, pJob));

    if (bNewSlot == 1) {
        GlyphLruNode* pNode = new GlyphLruNode;
        pNode->m_pPrev = 0;
        GlyphMapIter it = m_glyphMap.find(*pKey);
        GlyphEntry* pEntry = &it.m_pNode->m_value;
        pNode->m_pEntry = pEntry;
        pEntry->m_pLruNode = pNode;
        m_lruList.PushFront(pNode);
    } else {
        GlyphLruNode* pNode = m_lruList.m_pTail;
        pNode->m_pNext = 0;
        GlyphMapIter it = m_glyphMap.find(*pKey);
        GlyphEntry* pEntry = &it.m_pNode->m_value;
        pNode->m_pEntry = pEntry;
        pEntry->m_pLruNode = pNode;
        m_lruList.MoveToFront(pNode);
    }

    return FindGlyph(pKey);
}
