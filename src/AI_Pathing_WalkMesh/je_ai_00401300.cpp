// Function: je_ai_00401300
// Address:  0x00401300 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:58.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401300
/*
 * Notes:
 * CEventPayload constructor at 0x00401300. this is ECX, one stack argument, ret 4, object returned in EAX. The type tag at +0 is 3 and the caller-supplied value is stored at +4. The sole listed caller is 0x004D2390, which builds this payload variant rather than the type-0 or type-5 forms. The layout is the same 8-byte pair used by the neighboring constructors, so code that inspects only the type field can distinguish this event class. Modders must keep the 8-byte size and the +4 payload slot; changing the type constant 3 will reroute or drop the event in the AI dispatcher that consumes it.
 */

struct CEventPayload {
    int m_nType;
    int m_nData;
    CEventPayload(int nData);
};
CEventPayload::CEventPayload(int nData) {
    m_nType = 3;
    m_nData = nData;
}
