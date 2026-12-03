// Function: je_render_00646930
// Address:  0x00646930 (518 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:25.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646930
/*
 * Notes:
 * Purpose: Registers or retrieves a unique 8-bit identifier (0x00..0xFF) for a named D3D9 renderer entry (such as a shader/material parameter or render state tag) in Aurora_Renderer_D3D9.cpp. The function lazily allocates a global std::map<int, ShaderParamEntry> (12-byte Dinkumware VC7.1 red-black tree: +0x04 _Myhead, +0x08 _Mysize) if null, checks whether the signed counter g_nNextParamId exceeds 255 (returning the first map entry's key byte if saturated), scans existing entries via linear tree traversal comparing entry.name with strcmp, and on a miss heap-allocates copies of both name and desc via operator new[] + strcpy, inserts (g_nNextParamId, entry) into the map, and returns g_nNextParamId++.
 * 
 * Struct & Node Layout: Each std::_Tree::_Node has _Left (+0x00), _Parent (+0x04), _Right (+0x08), std::pair<const int, ShaderParamEntry> (+0x0C, 20 bytes), _Color (+0x20), and _Isnil (+0x21). Within the 16-byte mapped struct (+0x10 in the node): +0x00 char* name, +0x04 char* desc, +0x08 uint8_t flag (with 3 bytes padding), and +0x0C int extra (left uninitialized on insert, causing two DWORD copies from stack slots [esp+0x14] and [esp+0x18] into the pair temporary).
 * 
 * ABI & Codegen Notes: Plain __cdecl free function taking 3 stack arguments (const char*, const char*, uint8_t) and returning uint8_t in AL. Standard /EHsc SEH frame (fs:0x0, 0x24-byte local frame) is emitted solely for the throwing operator new + map constructor sequence. Caching endIt = g_pShaderParamMap->end() outside the loop is critical for VC7.1 (/O2 /Ob2 /Oi) to inline _Tree::_Inc() into edi and shrink-wrap push ebp/edi after the > 0xFF early return.
 * 
 * Edge Cases: Because g_nNextParamId is capped at 0xFF (> 255 returns begin()->first without checking if the name already exists), registering more than 256 distinct names silently aliases all subsequent registrations to the lowest-key entry. Passing null name or desc pointers will dereference null in inline strcmp/strlen. The trailing 4-byte extra field and 3 padding bytes after flag are uninitialized when inserted.
 */

#include "je_common.h"
#include <map>
#include <cstring>

struct ShaderParamEntry {
    char* name;
    char* desc;
    uint8_t flag;
    int extra;
};

typedef std::map<int, ShaderParamEntry> ShaderParamMap;

static ShaderParamMap* g_pShaderParamMap = 0;
static int g_nNextParamId = 0;

uint8_t sub_00646930(const char* name, const char* desc, uint8_t flag) {
    if (g_pShaderParamMap == 0) {
        g_pShaderParamMap = new ShaderParamMap();
    }
    if (g_nNextParamId > 0xff) {
        return (uint8_t)g_pShaderParamMap->begin()->first;
    }
    ShaderParamMap::iterator it = g_pShaderParamMap->begin();
    ShaderParamMap::iterator endIt = g_pShaderParamMap->end();
    while (it != endIt) {
        if (strcmp(it->second.name, name) == 0) {
            return (uint8_t)it->first;
        }
        ++it;
    }
    ShaderParamEntry entry;
    entry.name = new char[strlen(name) + 1];
    entry.desc = new char[strlen(desc) + 1];
    strcpy(entry.name, name);
    strcpy(entry.desc, desc);
    entry.flag = flag;
    g_pShaderParamMap->insert(ShaderParamMap::value_type(g_nNextParamId, entry));
    return (uint8_t)(g_nNextParamId++);
}
