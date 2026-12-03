// Function: je_render_006489c0
// Address:  0x006489c0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:04:54.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006489c0
/*
 * Notes:
 * Removes an entry at index from an Aurora renderer holder list (likely renderable/light/active-object list). Inputs: this in ECX, index on stack. Behavior: loads m_list[index], if non-null calls virtual Release(1) via vtable[0]; decrements m_count; if index < new count shifts trailing pointers left with for-loop; if index < m_unk44 decrements m_unk44 and clamps window so m_unk44+m_unk48 <= m_count by setting m_unk48 = m_count-m_unk44. Members: +0x24 array of pointers, +0x28 count, +0x44 secondary head, +0x48 secondary span. MSVC2003 quirks: int i=index must precede m_count-- to get cmp/mov/jge order; volatile reloads needed to keep store before loads. Used in renderer for compacting active lists.
 */

#include "je_common.h"
struct ListItem { virtual void Release(int flag); };
struct Holder { char _pad0[0x24]; ListItem** m_list; int m_count; char _pad1[0x18]; int m_unk44; int m_unk48; void RemoveAt(int index); };
void Holder::RemoveAt(int index) {
  ListItem* p = m_list[index];
  if (p) p->Release(1);
  int i = index;
  m_count--;
  if (index < m_count) {
    for (; i < m_count; ++i) m_list[i] = m_list[i+1];
  }

  if (index < m_unk44) {
    m_unk44 = m_unk44 - 1;
    volatile int* p44 = (volatile int*)&m_unk44;
    volatile int* p48 = (volatile int*)&m_unk48;
    int c44 = *p44;
    int c48 = *p48;
    if (c44 + c48 > m_count) m_unk48 = c48 = m_count - c44;
  }
}
