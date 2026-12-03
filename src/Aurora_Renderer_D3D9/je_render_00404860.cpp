// Function: je_render_00404860
// Address:  0x00404860 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:15:28.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404860
/*
 * Notes:
 * Purpose: updates RendererNode cached world position at +0x188 from indexed 48-byte table. Inputs: this->m_pos (Vector3 at +0), m_idx (int at +0x1a0), table entry (Entry48 at (char*)this-12+m_idx*48, pos = first 12 bytes). Computes delta = entry.pos - m_pos into stack tmp via x87 fld/fsub, calls cdecl helper je_render_005c0b50(&out,&tmp) which returns Vector3* (likely normalize/transform), copies *ret to m_dst at +0x188. ABI: thiscall, this in ECX/ESI, no stack args, local frame 0x18, frameless (no EBP, /Oy). Float ABI: x87, intermediates on ST(0). Engine role: Aurora renderer node position refresh, called from 004048c0 and game 00422fd0. Edge: idx*48 via lea*3+shl4; table overlaps this for small idx, entries 36 bytes padding after pos.
 */

#include "je_common.h"
extern Vector3* je_render_005c0b50(Vector3* out, Vector3* in);
struct Entry48 { Vector3 pos; char fill[36]; };
class RendererNode {
public:
    Vector3 m_pos;
    char _pad0[0x17C];
    Vector3 m_dst;
    char _pad1[0xC];
    int m_idx;
    void sub_00404860();
};
void RendererNode::sub_00404860() {
    Entry48* e = (Entry48*)((char*)this - 12 + m_idx * 48);
    float fz = e->pos.z - m_pos.z;
    float fy = e->pos.y - m_pos.y;
    float fx = e->pos.x - m_pos.x;
    Vector3 tmp;
    tmp.x = fx;
    tmp.y = fy;
    tmp.z = fz;
    Vector3 out;
    Vector3* r = je_render_005c0b50(&out, &tmp);
    m_dst = *r;
}
