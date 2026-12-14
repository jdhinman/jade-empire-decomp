// Function: je_render_0063e470
// Address:  0x0063e470 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:31:14.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e470
/*
 * Notes:
 * Two-global state update: the incoming byte becomes the current selection and the companion dword is invalidated in the same call. Only AL is read, so a caller's upper bits are ignored and values above 255 wrap. This is the classic 'change index, drop the cache' pair, so code that caches whatever g_dword describes must re-read it after this call. The byte global is the field to watch for selection changes, and the dword store can be patched out to preserve a cache across selections.
 */

extern unsigned char g_byte;
extern int g_dword;
void Set(unsigned char c) { g_byte = c; g_dword = 0; }
