// Function: je_crt_00505340
// Address:  0x00505340 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:55.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00505340
/*
 * Notes:
 * Virtual destructor for a 0x10-byte polymorphic Engine_Runtime_CRT object. The matched scalar deleting destructor je_ai_00401110 calls this body and then optionally frees the object. Layout is a vtable at +0x00 followed by three owned heap pointers at +0x04, +0x08, and +0x0C. The destructor writes the derived vtable, then for each pointer in ascending offset order: if non-null, operator delete (je_crt_006b2306) and store null. After the body the empty base destructor restores the base vtable. EH state 0 covers the three frees; there are no unwindable members beyond the polymorphic bases. The type is used from je_ai_00401110 and related AI teardown. Because each slot is cleared after free, a second destructor call is safe, which matters if an owning container both deletes and later walks remaining pointers. Modders adding a fourth owned block must extend both this body and the deleting wrapper; leaving a pointer uncleared would leak because the scalar deleting destructor only frees the object shell. The three offsets are tightly packed with no padding, so inserting a field shifts every subsequent free.
 */

void __cdecl operator delete(void*);
class Base00505340 {
public:
    virtual ~Base00505340() {}
};
class Cls00505340 : public Base00505340 {
public:
    void* m_p04;
    void* m_p08;
    void* m_p0c;
    virtual ~Cls00505340();
};
Cls00505340::~Cls00505340() {
    if (m_p04 != 0) {
        operator delete(m_p04);
        m_p04 = 0;
    }
    if (m_p08 != 0) {
        operator delete(m_p08);
        m_p08 = 0;
    }
    if (m_p0c != 0) {
        operator delete(m_p0c);
        m_p0c = 0;
    }
}
