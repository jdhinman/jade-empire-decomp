// Function: je_res_00665910
// Address:  0x00665910 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:22:14.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665910
/*
 * Notes:
 * ResArray::Empty in Resource_Scripting.cpp: clears a dynamic array of 12-byte resource entries (char* str + two int fields, e.g. name plus ids/flags). Layout: +0 m_first (Entry* base), +4 m_last (Entry* pointing at last live element, null when empty), +8 m_end/capacity (cleared but not read here). Behavior: early return when m_last is null (empty, nothing to free); n=m_last-m_first (pointer difference, compiler emits sub plus signed /12 via magic 0x2aaaaaab and sar 1 with sign correction); loop i=0..n frees each entry's string via operator delete (same callee reused for the buffer), using byte offset edi stepping 12 and countdown ebx=n+1 with base reloaded each iteration; then operator delete[] on the buffer and zeroes m_first/m_end/m_last. Edge cases: empty (null last) does nothing; negative diff (end<begin) skips element loop but still frees buffer; free/delete handles null strings safely. Modding use: safe to call to reset script resource tables before reload; after call the array is null/empty and reusable; replacing with free() keeps codegen identical since targets are rel-matched.
 */

struct ResEntry { char* s; int a; int b; };
struct ResArray { ResEntry* m_first; ResEntry* m_last; ResEntry* m_end; void Empty(); };
void ResArray::Empty() {
  if (!m_last) return;
  int n = m_last - m_first;
  for (int i = 0; i <= n; ++i) {
    delete m_first[i].s;
  }
  delete[] m_first;
  m_first = 0;
  m_end = 0;
  m_last = 0;
}
