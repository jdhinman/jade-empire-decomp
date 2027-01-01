// Function: je_ai_00401350
// Address:  0x00401350 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:50.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401350
/*
 * Notes:
 * CEventNode::GetRef extracts the tagged payload at +0x14 and leaves the node in the empty state used throughout this TU: type 5 and magic 0. The returned CEventRef is an 8-byte object with a destructor that writes type 6 and 0xabacadab, so callers must consume type/magic before the temporary dies. PopEvent at 0x004022e0 copies the returned pair into a caller buffer and then deletes the node. After GetRef the node's payload pointer is null, so a second GetRef yields an empty handle. Type 5 is the empty tag; type 6 is the destroyed tag. Do not confuse the two when tracing leaked events.
 */

struct CEventRef {
    unsigned int m_nType;
    unsigned int m_nMagic;
    CEventRef() {}
    ~CEventRef() {
        m_nType = 6;
        m_nMagic = 0xabacadab;
    }
};

struct CEventNode {
    unsigned char pad[0x14];
    CEventRef m_ref;
    CEventRef GetRef();
};

CEventRef CEventNode::GetRef()
{
    CEventRef out;
    out.m_nType = m_ref.m_nType;
    out.m_nMagic = m_ref.m_nMagic;
    m_ref.m_nType = 5;
    m_ref.m_nMagic = 0;
    return out;
}
