// Function: je_render_005b7770
// Address:  0x005b7770 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:48:41.515Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7770
/*
 * Notes:
 * Aurora renderer scene-graph name lookup in Aurora_Renderer_D3D9.cpp. Searches a node hierarchy for a node whose GetName() string equals key via helper je_crt_006b56cc (strcmp-like, returns 0 on equal). Layout: node+0x2c is array of child pointers (RNode**), node+0x30 is child count. Behavior: null root returns null; name match returns root itself; otherwise depth-first recursion over children in order, returning first non-null hit, else null. Callers include self-recursion plus render/UI setup paths resolving named scene nodes, meshes, or UI elements. Modding use: hook or call this to find scene nodes by name, enumerate children via +0x2c/+0x30, or replace comparison for case-insensitive lookup. Frameless __cdecl with callee-saved edi/ebp/ebx/esi, no stack cookie, compatible with MSVC 2003 /O2 /Oy codegen.
 */

#include "je_common.h"
struct RNode {
  uint8_t _pad[0x2c];
  struct RNode** m_children;
  int m_childCount;
  const char* GetName();
};
extern "C" int crt_cmp56cc(const char* a, const char* b);
extern "C" struct RNode* sub_005b7770(struct RNode* root, const char* key);
struct RNode* sub_005b7770(struct RNode* root, const char* key) {
  if (!root) return 0;
  const char* n = root->GetName();
  if (crt_cmp56cc(key, n) == 0) return root;
  int cnt = root->m_childCount;
  for (int i = 0; i < cnt; i++) {
    struct RNode* r = sub_005b7770(root->m_children[i], key);
    if (r) return r;
  }
  return 0;
}
