// Function: je_render_00626650
// Address:  0x00626650 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:54:28.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626650
/*
 * Notes:
 * Copy constructor for a polymorphic renderer/STL helper object: 12-byte base with vtable and two ints, then a 28-byte basic_string name at +0x0c. this is ECX and the source object is the stack argument (ret 4). The function saves ESI/EDI, copy-constructs the base from the source, writes the derived vtable, then copy-constructs the string by SSO-init plus Assign from source+0x0c with offset 0 and npos. SEH state tracks the constructed base/string so a throwing Assign unwinds the partial object. Modders changing the embedded name must preserve the SSO layout: capacity 15 means the 16-byte inline buffer is live, size 0, and buf[0] is the terminator before Assign copies the source characters.
 */

class CBasicString {
public:
    unsigned int m_nAllocPad;
    union {
        char m_aBuf[16];
        char* m_pPtr;
    } m_storage;
    unsigned int m_nSize;
    unsigned int m_nCapacity;
    char* Ptr() {
        return (m_nCapacity < 16) ? m_storage.m_aBuf : m_storage.m_pPtr;
    }
    void Eos(unsigned int n) {
        m_nSize = n;
        Ptr()[n] = 0;
    }
    void Tidy() {
        m_nCapacity = 15;
        Eos(0);
    }
    CBasicString(const CBasicString& s) {
        Tidy();
        Assign(s, 0, 0xffffffff);
    }
    CBasicString& Assign(const CBasicString& right, unsigned int nOffset, unsigned int nCount);
    ~CBasicString();
};
struct Base00626650 {
    virtual ~Base00626650();
    int m_n04;
    int m_n08;
    Base00626650(const Base00626650& o);
};
struct Obj00626650 : public Base00626650 {
    CBasicString m_sName;
    Obj00626650(const Obj00626650& o);
    virtual ~Obj00626650();
};
Obj00626650::Obj00626650(const Obj00626650& o) : Base00626650(o), m_sName(o.m_sName) {}
