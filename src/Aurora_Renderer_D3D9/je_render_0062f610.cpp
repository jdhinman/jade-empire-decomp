// Function: je_render_0062f610
// Address:  0x0062f610 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:19:10.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f610
/*
 * Notes:
 * CAurSceneNodeList::FindNodeByName performs a linear search over an array of Aurora renderer scene nodes in Aurora_Renderer_D3D9.cpp, returning the index of the first node whose attached model header name matches the requested string.
 * 
 * Calling convention and layout: __thiscall const member function taking `this` (const CAurSceneNodeList*) in ECX and `const char* szName` on the stack at [esp+0x4] (cleaned with `ret 0x4`), returning the 0-based index or -1 in EAX. CAurSceneNodeList follows the standard Aurora array-list layout: `CAurSceneNode** m_pNodes` at +0x00 and `int m_nNodeCount` at +0x04. Each `CAurSceneNode` holds `CAurModelData* m_pModelData` at +0x0C; `CAurModelData` holds `CAurModelHeader* m_pHeader` at +0x44; and `CAurModelHeader` stores its inline name string buffer `char m_szName[]` starting at +0x08.
 * 
 * Algorithm and invariants: Iterates `i` from `0` while `i < m_nNodeCount`. For each entry, loads `m_pNodes[i]->m_pModelData`; if non-NULL, compares `szName` against `pModelData->m_pHeader->m_szName` using the CRT string comparison routine at 0x6B56CC (`_stricmp`). On an exact match (return value 0), returns `i` immediately; if no node matches or `m_nNodeCount <= 0`, returns -1. Entries with NULL `m_pModelData` are safely skipped, while `m_pNodes[i]` and `pModelData->m_pHeader` are assumed non-NULL.
 * 
 * Codegen details: Compiled under MSVC 7.1 /O2 /G7. `this` is kept in EDI, the loop index `i` in ESI, and `szName` is hoisted into EBX after the initial `m_nNodeCount <= 0` guard. Under `/G7`, the loop increment uses `add esi, 0x1` instead of `inc esi`, and the not-found epilogue produces `-1` via `or eax, 0xffffffff`.
 */

extern "C" int __cdecl _stricmp(const char* szLeft, const char* szRight);

struct CAurModelHeader {
    unsigned char m_pad00[0x08];
    char m_szName[32];
};

struct CAurModelData {
    unsigned char m_pad00[0x44];
    CAurModelHeader* m_pHeader;
};

struct CAurSceneNode {
    unsigned char m_pad00[0x0c];
    CAurModelData* m_pModelData;
};

class CAurSceneNodeList {
public:
    CAurSceneNode** m_pNodes;
    int m_nNodeCount;

    int FindNodeByName(const char* szName) const;
};

int CAurSceneNodeList::FindNodeByName(const char* szName) const {
    for (int i = 0; i < m_nNodeCount; ++i) {
        CAurModelData* pModelData = m_pNodes[i]->m_pModelData;
        if (pModelData != 0) {
            if (_stricmp(szName, pModelData->m_pHeader->m_szName) == 0) {
                return i;
            }
        }
    }
    return -1;
}
