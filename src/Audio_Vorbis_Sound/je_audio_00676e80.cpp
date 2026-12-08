// Function: je_audio_00676e80
// Address:  0x00676e80 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:32:31.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676e80
/*
 * Notes:
 * Object layout: vptr at +0, unused int at +4, pointer at +8 to a small node whose first int is cleared before the pointer is nulled. ds:0x76c92c holds a pointer to the sound manager (CExoSound): Remove(void*) is called with this in ECX and this also pushed as the stack argument; manager field +0x260 is an enabled flag. Remove writes -1 to the object's registration index at +0x10, so the compiler cannot keep the vptr cached across the call and reloads it from [esi] before the virtual call. The slot-4 call stays indirect only when made through a local pointer variable, not through this directly.
 */

struct Ref { int m_state; };

class SoundMgr {
public:
    char m_pad[0x260];
    int m_enabled;
    void Remove(void* p);
};

extern SoundMgr* g_pSound;

class Base {
public:
    Base();
    virtual ~Base();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v4(int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    int m_field4;
    Ref* m_ref;
};

Base::~Base() {
    g_pSound->Remove(this);
    if (g_pSound && g_pSound->m_enabled) {
        Base* p = this; p->v4(0);
        if (m_ref) {
            if (m_ref->m_state) m_ref->m_state = 0;
            m_ref = 0;
        }
    }
}
