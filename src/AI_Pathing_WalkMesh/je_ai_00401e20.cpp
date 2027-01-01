// Function: je_ai_00401e20
// Address:  0x00401e20 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:52.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401e20
/*
 * Notes:
 * CPathNode::~CPathNode tears down a queued AI/pathing node. Layout: 0x14 bytes of node header (owner id, state, and related fields live in that prefix) followed by an 8-byte CVariant at +0x14 holding m_nType and m_nVal. The destructor body calls Cleanup on that variant so any live payload is released, then the implicit member destructor writes the retired-variant sentinel: type 6 and payload 0xabacadab. Readers that still hold a pointer to a destroyed node can detect the poison value. EH state 0 is active across Cleanup so a throw still runs the poison stores. Callers include the pathing manager delete path that frees pending nodes. Do not skip Cleanup or the poison stores; list walkers and later takes depend on type 6 meaning the variant is dead. This is a thiscall destructor with this in ECX, no stack arguments, and a plain ret.
 */

struct CVariant {
    unsigned m_nType;
    unsigned m_nVal;
    void Cleanup();
    ~CVariant() {
        m_nType = 6;
        m_nVal = 0xabacadab;
    }
};
class CPathNode {
public:
    unsigned char m_pad00[0x14];
    CVariant m_val14;
    ~CPathNode();
};
CPathNode::~CPathNode() {
    m_val14.Cleanup();
}
