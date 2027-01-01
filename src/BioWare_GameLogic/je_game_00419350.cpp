// Function: je_game_00419350
// Address:  0x00419350 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:16.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419350
/*
 * Notes:
 * This constructor initializes a timed owner object. It writes the owner pointer at +0x00, constructs an empty pointer list at +0x18 by clearing tail, head, and count, then queries the global engine timer at g_pEngineRoot+0x04 for a 64-bit microsecond stamp. The stamp is stored at +0x08 and copied to +0x10 so both the start time and the mark time begin equal. The list member has a destructor, so the constructor uses an EH frame. Modders changing timer semantics must keep the 64-bit pair and the +0x18 list, because the matching destructor later drains that list.
 */

struct Timer {
    __int64 GetMicroseconds();
};
struct EngineRoot {
    int m_pad;
    Timer* m_pTimer;
};
extern EngineRoot* g_pEngineRoot;
struct NodeList {
    void* m_head;
    void* m_tail;
    int m_count;
    NodeList() { m_tail = 0; m_head = 0; m_count = 0; }
    ~NodeList();
};
struct Obj00419350 {
    void* m_pOwner;
    int m_pad04;
    __int64 m_nStart;
    __int64 m_nMark;
    NodeList m_list;
    Obj00419350(void* pOwner);
};
Obj00419350::Obj00419350(void* pOwner) {
    m_pOwner = pOwner;
    __int64 t = g_pEngineRoot->m_pTimer->GetMicroseconds();
    m_nStart = t;
    m_nMark = m_nStart;
}
