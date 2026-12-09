// Function: je_render_00647650
// Address:  0x00647650 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:28:35.474Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647650
/*
 * Notes:
 * Free function ShutdownResourceMap() in the render/resource caching subsystem (0x00647650, 203 bytes, __cdecl, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Tears down the global heap-allocated std::map<CExoString, void*>* g_pResourceMap (0x007ee668). If g_pResourceMap is NULL, returns immediately.
 * 1. Performs an in-order traversal from g_pResourceMap->begin() to g_pResourceMap->end() using MSVC 7.1 Dinkumware _Tree::iterator::operator++, freeing each entry's value pointer (it->second at node offset +0x14) via free (0x006b450d).
 * 2. Calls g_pResourceMap->clear(), which invokes _Tree::_Erase on the root node (0x00642fe0) to destroy all CExoString keys and red-black tree nodes, then resets the sentinel head's _Parent/_Left/_Right links to itself and _Mysize (offset +0x08) to 0.
 * 3. Destroys and frees g_pResourceMap via delete (calling the map destructor 0x00646d50 and operator delete 0x006b450d) and resets g_pResourceMap = NULL.
 * 
 * Compiler Codegen Notes:
 * Using the 8-byte CExoString key with a non-trivial destructor places value_type::second at node offset +0x14 and _Isnil at +0x19, and keeps _Tree::_Erase (0x00642fe0) out-of-line inside clear() while inlining the red-black tree iterator increment loop.
 */

#include <map>
#include <stdlib.h>

class CExoString {
public:
    char* m_pText;
    unsigned int m_nLength;

    ~CExoString();
    bool operator<(const CExoString& other) const;
};

extern std::map<CExoString, void*>* g_pResourceMap;

void ShutdownResourceMap() {
    if (g_pResourceMap) {
        for (std::map<CExoString, void*>::iterator it = g_pResourceMap->begin(); it != g_pResourceMap->end(); ++it) {
            free(it->second);
        }
        g_pResourceMap->clear();
        delete g_pResourceMap;
        g_pResourceMap = 0;
    }
}
