// Function: je_crt_00457e80
// Address:  0x00457e80 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:27.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457e80
/*
 * Notes:
 * Destructor for a small Engine_Runtime_CRT object that participates in a process-wide reference count stored in a global dword. On entry the destructor decrements that global; if the new value is less than or equal to zero it calls the shutdown helper je_crt_00457dc0, which tears down the shared subsystem once the last owner is gone. After the refcount step the object releases two heap blocks: first the pointer at +0x18, then the pointer at +0x08. Each release is a null-checked operator delete through je_crt_006b2306; the pointers themselves are not rewritten because the object is dying. The 12-byte gap between +0x08 and +0x18 is unused POD. MSVC 2003 models the two pointers as members with inline destructors, which is why the listing has an fs:0 EH frame, saves this, and walks unwind states 1 -> 0 -> -1 even though the source destructor body only contains the refcount logic. The signed jg after the decrement means a negative count also takes the shutdown path, so modders must not let the global wrap. Callers include je_crt_00469fa0. Changing the shutdown threshold or the two pointer offsets would desynchronize both the last-owner check and the EH funclets that free those blocks during unwind.
 */

void __cdecl operator delete(void*);
extern int g_nRef457e80;
extern void Shutdown457e80();
class HeapPtr457e80 {
public:
    void* m_p;
    ~HeapPtr457e80() {
        if (m_p != 0) {
            operator delete(m_p);
        }
    }
};
class Cls00457e80 {
public:
    unsigned char m_pad00[8];
    HeapPtr457e80 m_p08;
    unsigned char m_pad0c[0x0c];
    HeapPtr457e80 m_p18;
    ~Cls00457e80();
};
Cls00457e80::~Cls00457e80() {
    g_nRef457e80 = g_nRef457e80 - 1;
    if (g_nRef457e80 <= 0) {
        Shutdown457e80();
    }
}
