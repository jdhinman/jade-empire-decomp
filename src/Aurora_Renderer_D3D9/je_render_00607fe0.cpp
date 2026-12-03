// Function: je_render_00607fe0
// Address:  0x00607fe0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:00:42.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607fe0
/*
 * Notes:
 * Renderer query Owner2::Get(int a, void** b, void** c): tries LookupRes(this,a,&a) where &a is lea [esp+4] before any push (lets helper normalize the stack copy in place). Null result path (fall-through after test;jne): optional *b=0 and *c=GOBJ with null-gated je skips, returns false in AL. Non-null Res* r path (after ret): *b=r->v50 at +0x50, *c=(char*)r->v88+8 at +0x88 plus 8 bytes (likely embedded sub-object or adjusted interface pointer), returns true. Frameless __thiscall (/Oy, no EBP, no sub esp), this in ECX, three stack args so ret 0xc, bool in AL. Edge cases: b/c may each be null (skipped); GOBJ is the global default fallback address stored directly (not dereferenced). Modding use: override LookupRes or GOBJ to change defaults; extending Res must keep +0x50/+0x88/+8 layout or success-path loads break.
 */

#include "je_common.h"
struct HRec { char _a[80]; void* f50; char _b[52]; void* f88; };
extern "C" HRec* HHelper(void* self, int val, void* pval);
extern int G_addr;
struct QCls { char _p[1]; bool Query(int v, void** o1, void** o2); };
bool QCls::Query(int v, void** o1, void** o2) {
HRec* h = HHelper(this, v, &v);
if (!h) {
if (o1) *o1 = 0;
if (o2) *o2 = &G_addr;
return false;
}
if (o1) *o1 = h->f50;
if (o2) *o2 = (char*)h->f88 + 8;
return true;
}
