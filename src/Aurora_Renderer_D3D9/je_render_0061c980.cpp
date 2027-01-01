// Function: je_render_0061c980
// Address:  0x0061c980 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:46.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061c980
/*
 * Notes:
 * Virtual destructor for a derived Aurora renderer object whose 0x40-byte base destructor is je_render_0061af40. On entry it writes the derived vtable, then frees five heap pointers without null checks: +0x40, +0x48, +0x44, +0x5C, and +0x60, using operator delete (je_crt_006b2306). The two pointers at +0x44 and +0x48 are released out of address order, which is source order rather than layout order. After the five frees the compiler calls the base destructor, which itself releases the base-owned blocks at +0x34, +0x28, and +0x1C. EH state 0 covers the derived frees; state -1 is written before the base destructor. Unlike the base destructor, these derived frees are not guarded, so every slot must be either a live heap pointer or null at teardown. The 0x10-byte gap at +0x4C is POD. Modders adding another owned buffer must free it in this destructor before the base runs, and must not introduce null checks if they want to stay faithful to the original binary. Because operator delete accepts null, a zeroed slot is safe, but a stale non-null pointer is not.
 */

void __cdecl operator delete(void*);
class Base0061c980 {
public:
    virtual ~Base0061c980();
    unsigned char m_pad[0x40 - 4];
};
class Cls0061c980 : public Base0061c980 {
public:
    void* m_p40;
    void* m_p44;
    void* m_p48;
    unsigned char m_pad4c[0x5c - 0x4c];
    void* m_p5c;
    void* m_p60;
    virtual ~Cls0061c980();
};
Cls0061c980::~Cls0061c980() {
    operator delete(m_p40);
    void* p48 = m_p48;
    operator delete(p48);
    void* p44 = m_p44;
    operator delete(p44);
    void* p5c = m_p5c;
    operator delete(p5c);
    void* p60 = m_p60;
    operator delete(p60);
}
