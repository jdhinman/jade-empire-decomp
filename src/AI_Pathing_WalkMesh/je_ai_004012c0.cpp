// Function: je_ai_004012c0
// Address:  0x004012c0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:56.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004012c0
/*
 * Notes:
 * CEventPayload constructor at 0x004012C0 taking one pointer or integer argument. this is ECX, the argument is the first stack dword, and the constructed object is returned in EAX with ret 4. Type tag +0 is set to 0 and the argument is stored at +4. Reference notes for 0x00496E40 describe an 8-byte payload wrapping pEvent before CServerAIMaster::AddEventDeltaTime. Many game-logic sites from 0x00445DC0 through 0x004943F0 build this payload. Modders changing the type value or the stored pointer layout will break event delivery for every one of those callers. The function does not validate the incoming pointer.
 */

struct CEventPayload {
    int m_nType;
    void* m_pEvent;
    CEventPayload(void* pEvent);
};
CEventPayload::CEventPayload(void* pEvent) {
    m_nType = 0;
    m_pEvent = pEvent;
}
