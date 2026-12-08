// Function: je_ui_00534ba0
// Address:  0x00534ba0 (526 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:05:02.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534ba0
/*
 * Notes:
 * Destructor of a heavyweight UI object (UI_GUI_Menus translation unit), __thiscall: this in ECX, no stack arguments, plain ret. The object embeds 23 sub-objects with out-of-line destructors: three at 0xd4/0x620/0x810/0xa00, then a run of 18 from 0xf4c to 0x303c, and one at 0x3244, separated by two 0x35c padding runs. At 0x3230 sits a reference-counted resource pointer: the count is the 4-byte header immediately before the object, and the destructor calls the object's first virtual slot with argument 3 when the count is nonzero, otherwise frees the header; the field is then cleared. At 0x3240 an owned sub-object is destroyed with a scalar delete (direct destructor call plus operator delete) and the pointer cleared. The body runs before the member destructors, which is why the two pointer cleanups come first in the listing although their offsets sit between members. The fs:0x0 SEH frame and the descending try-level stores at [esp+0x14] are the standard VC7.1 /GS+/EHsc prologue for a destructor whose sub-destructors may throw.
 */

// Large UI object destructor, reconstructed from the target object code.
// Member layout is driven by the target offsets: a run of sub-objects of the
// same type (0x1f0 bytes each) with padding in between, a reference-counted
// resource pointer at 0x3230 and an owned object pointer at 0x3240.

struct Member {
    char data[0x1f0];
    ~Member();
};

struct IRefCounted {
    virtual void Release(int mode);
};

struct ResourceHeader {
    int m_refCount;
};

struct SubObject {
    ~SubObject();
};

struct Base {
    virtual ~Base();
};

extern "C" void FreeResource(void* p);
void operator delete(void*);

class UIObject : public Base {
public:
    ~UIObject();

private:
    char pad0[0xd4 - 4];
    Member m0;                  // 0xd4
    char pad1[0x35c];
    Member m1;                  // 0x620
    Member m2;                  // 0x810
    Member m3;                  // 0xa00
    char pad2[0x35c];
    Member m4;                  // 0xf4c
    Member m5;                  // 0x113c
    Member m6;                  // 0x132c
    Member m7;                  // 0x151c
    Member m8;                  // 0x170c
    Member m9;                  // 0x18fc
    Member m10;                 // 0x1aec
    Member m11;                 // 0x1cdc
    Member m12;                 // 0x1ecc
    Member m13;                 // 0x20bc
    Member m14;                 // 0x22ac
    Member m15;                 // 0x249c
    Member m16;                 // 0x268c
    Member m17;                 // 0x287c
    Member m18;                 // 0x2a6c
    Member m19;                 // 0x2c5c
    Member m20;                 // 0x2e4c
    Member m21;                 // 0x303c
    char pad3[0x4];
    void* m_pResource;          // 0x3230
    char pad4[0xc];
    SubObject* m_pSub;          // 0x3240
    Member m22;                 // 0x3244
};

UIObject::~UIObject() {
    if (m_pResource) {
        ResourceHeader* hdr = (ResourceHeader*)m_pResource - 1;
        if (hdr->m_refCount != 0)
            ((IRefCounted*)m_pResource)->Release(3);
        else
            FreeResource(hdr);
        m_pResource = 0;
    }

    if (m_pSub) {
        delete m_pSub;
    }
    m_pSub = 0;
}
