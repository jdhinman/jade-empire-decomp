// Function: je_ai_00401290
// Address:  0x00401290 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:53.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401290
/*
 * Notes:
 * CEventPayload default constructor at 0x00401290. this arrives in ECX and is returned in EAX. The object is two dwords: a type tag at +0 written as 5, and a data or pointer field at +4 written as 0. Callers at 0x0047EFD0, 0x004DAAE0, and 0x004DBAE0 construct this payload on the stack or in a buffer and then queue it. The constructor does not allocate. A modder who changes the type constant 5 will change how the AI event dispatcher classifies every payload built through this path. Because the function returns this, inlined or chained construction depends on EAX remaining the original object pointer.
 */

struct CEventPayload {
    int m_nType;
    int m_nData;
    CEventPayload();
};
CEventPayload::CEventPayload() {
    m_nType = 5;
    m_nData = 0;
}
