// Function: je_render_00646c10
// Address:  0x00646c10 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:29:42.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646c10
/*
 * Notes:
 * ProcessPendingShaderQueue (0x00646c10, 312 bytes) drains queued renderer resource/shader compilation requests from a global std::map up to a per-frame budget, resolving handler callbacks from a secondary lookup map before dispatching and erasing each entry.
 * 
 * Globals and data structures:
 * - g_pPendingShaderMap (0x007ee668): std::map<SPendingKey, SPendingShaderItem*>* (node layout: +0x00 left, +0x04 parent, +0x08 right, +0x0C key0, +0x10 key1, +0x14 item*, +0x18 color, +0x19 isNil).
 * - g_pShaderLookupMap (0x007ee660): std::map<uint32_t, SShaderHandlers>* mapping item type byte (+0x1A) to a pair of handler pointers (+0x10 primary, +0x14 alternate).
 * - g_nProcessedShaders (0x007ee658) and g_nMaxShadersPerFrame (0x00769c10, default 0x14 = 20): per-frame throttle counters.
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if g_pPendingShaderMap is null or empty (m_nSize == 0).
 * 2. Iterates from begin() while end() != it, breaking early once g_nProcessedShaders >= g_nMaxShadersPerFrame.
 * 3. Inspects it->second->m_bUseAltOffset (+0x20):
 *    - When 0, looks up it->second->m_nTypeKey (+0x1A) in g_pShaderLookupMap (0x00643730), selects m_pHandlerA (+0x10) or null if absent, and calls DispatchPendingShader(pHandler, pItem, key1, key0, pItem) (0x006462d0).
 *    - When non-zero, selects m_pHandlerB (+0x14) and passes (uint8_t*)pItem + 4 as the payload pointer.
 * 4. Removes the processed node safely via g_pPendingShaderMap->erase(it++) (0x00645220), using MSVC 7.1 std::_Tree post-increment traversal before erasing the prior iterator.
 * 
 * Codegen notes: Using standard MSVC 7.1 <map> reproduces the exact 12-byte stack frame (sub esp, 0xc), RB-tree in-order successor loop, and shared temporary slot between find key and erase return iterator.
 */

#include <map>

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SPendingShaderItem {
    uint32_t m_nHeader;
    uint8_t m_pad04[0x16];
    uint8_t m_nTypeKey;
    uint8_t m_pad1B[0x05];
    int32_t m_bUseAltOffset;
};

struct SPendingKey {
    uint32_t m_nKey0;
    uint32_t m_nKey1;
    bool operator<(const SPendingKey& rhs) const {
        if (m_nKey0 != rhs.m_nKey0) {
            return m_nKey0 < rhs.m_nKey0;
        }
        return m_nKey1 < rhs.m_nKey1;
    }
};

struct SShaderHandlers {
    void* m_pHandlerA;
    void* m_pHandlerB;
};

typedef std::map<SPendingKey, SPendingShaderItem*> CPendingShaderMap;
typedef std::map<uint32_t, SShaderHandlers> CShaderLookupMap;

extern CPendingShaderMap* g_pPendingShaderMap;
extern CShaderLookupMap* g_pShaderLookupMap;
extern int32_t g_nProcessedShaders;
extern int32_t g_nMaxShadersPerFrame;

void __cdecl DispatchPendingShader(void* pHandler, void* pData, uint32_t nKey1, uint32_t nKey0, SPendingShaderItem* pItem);

static inline void* LookupHandlerA(SPendingShaderItem* pItem) {
    CShaderLookupMap* pLookup = g_pShaderLookupMap;
    if (pLookup) {
        CShaderLookupMap::iterator it = pLookup->find(pItem->m_nTypeKey);
        if (it != pLookup->end()) {
            return it->second.m_pHandlerA;
        }
    }
    return 0;
}

static inline void* LookupHandlerB(SPendingShaderItem* pItem) {
    CShaderLookupMap* pLookup = g_pShaderLookupMap;
    if (pLookup) {
        CShaderLookupMap::iterator it = pLookup->find(pItem->m_nTypeKey);
        if (it != pLookup->end()) {
            return it->second.m_pHandlerB;
        }
    }
    return 0;
}

void __cdecl ProcessPendingShaderQueue() {
    if (!g_pPendingShaderMap || g_pPendingShaderMap->empty()) {
        return;
    }

    CPendingShaderMap::iterator it = g_pPendingShaderMap->begin();
    while (g_pPendingShaderMap->end() != it) {
        if (g_nProcessedShaders >= g_nMaxShadersPerFrame) {
            break;
        }

        if (it->second->m_bUseAltOffset == 0) {
            void* pHandler = LookupHandlerA(it->second);
            DispatchPendingShader(pHandler, it->second, it->first.m_nKey1, it->first.m_nKey0, it->second);
        } else {
            void* pHandler = LookupHandlerB(it->second);
            DispatchPendingShader(pHandler, (uint8_t*)it->second + 4, it->first.m_nKey1, it->first.m_nKey0, it->second);
        }

        g_pPendingShaderMap->erase(it++);
    }
}
