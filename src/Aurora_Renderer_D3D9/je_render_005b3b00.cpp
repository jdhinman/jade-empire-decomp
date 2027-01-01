// Function: je_render_005b3b00
// Address:  0x005b3b00 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:43.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3b00
/*
 * Notes:
 * Constructor for a 0x60-byte Aurora renderer object. ABI is thiscall with one stack argument forwarded to the base constructor je_render_005a2740. After the 0x40-byte base is built, the embedded container at +0x40 zeroes its three dwords in the order +4, +8, +0 and calls je_render_0063d590 with argument 0, which initializes that container. EH state 0 covers the member. The constructor then clears +0x50, +0x4C, +0x58, and +0x54, writes the type tag 0x40001 at +0x00, stores 1 at +0x3C inside the base, and stores 6 at +0x5C. The first dword is a type/id tag rather than a C++ vtable in this listing. Callers are je_render_005bdf90 and je_render_0060b600. Modders changing the container must keep the three-dword header at +0x40; a fourth field would shift the trailing integers and the mode word at +0x5C. The constants 0x40001, 1, and 6 are part of the object's initial identity and are likely consumed by later renderer setup. The constructor returns this in EAX and cleans the single stack argument with ret 4.
 */

class CRenderBase5b3b00 {
public:
    int m_nType;
    unsigned char m_pad04[0x3c - 4];
    int m_nFlag3c;
    CRenderBase5b3b00(void* p);
    ~CRenderBase5b3b00();
};
class CRenderMem40 {
public:
    int m_a;
    int m_b;
    int m_c;
    void Init(int n);
    ~CRenderMem40();
    CRenderMem40() {
        m_b = 0;
        m_c = 0;
        m_a = 0;
        Init(0);
    }
};
class CRenderObj5b3b00 : public CRenderBase5b3b00 {
public:
    CRenderMem40 m_mem;
    int m_n4c;
    int m_n50;
    int m_n54;
    int m_n58;
    int m_n5c;
    CRenderObj5b3b00(void* p);
};
CRenderObj5b3b00::CRenderObj5b3b00(void* p) : CRenderBase5b3b00(p) {
    m_n50 = 0;
    m_n4c = 0;
    m_n58 = 0;
    m_n54 = 0;
    m_nType = 0x40001;
    m_nFlag3c = 1;
    m_n5c = 6;
}
