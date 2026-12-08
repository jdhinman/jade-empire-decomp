// Function: je_ui_0054a720
// Address:  0x0054a720 (582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:15:36.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a720
/*
 * Notes:
 * This function is the complete-object destructor of a large composite UI screen object (UI_GUI_Menus.cpp). Semantics: it resets the object's vtable, releases a polymorphic collaborator held at this+0x28 (vtable slot 0), and if a lookup helper returns non-null, it re-queries the collaborator, calls a second helper with argument 0x5f and this, and finally invokes a third helper on the returned interface. After that it destroys 29 embedded subobjects in reverse declaration order and runs the base destructor. The subobject sizes (0x1f0 = 496, 0x22c = 556, 0x2c4 = 708, 0x2c8 = 712, 0x54c = 1356 bytes) indicate the class aggregates several control/container families rather than one homogeneous array; the mix is the fingerprint of a top-level screen that owns panels, lists and dialogs inline. For modding, the member offsets are stable anchors: this+0x28 is the replaceable polymorphic collaborator, and the destructor chain means any hook that frees or reparents the object must run after the base destructor. The descending EH state bytes also document the exact construction order the original constructor used (ascending offsets), which is useful when reconstructing the class layout.
 */

extern void ext();

struct M1f0 { char d[0x1f0]; __declspec(noinline) ~M1f0(); };
struct M2c4 { char d[0x2c4]; __declspec(noinline) ~M2c4(); };
struct M22c { char d[0x22c]; __declspec(noinline) ~M22c(); };
struct M2c8 { char d[0x2c8]; __declspec(noinline) ~M2c8(); };
struct M54c { char d[0x54c]; __declspec(noinline) ~M54c(); };

M1f0::~M1f0() { ext(); }
M2c4::~M2c4() { ext(); }
M22c::~M22c() { ext(); }
M2c8::~M2c8() { ext(); }
M54c::~M54c() { ext(); }

struct VObj { virtual int Vfn(); };
struct X { int M1(int); int M2(int, void*); };
struct Y { void M3(); };

struct Base { virtual ~Base(); };
__declspec(noinline) Base::~Base() { ext(); }

class Big : public Base {
public:
    virtual ~Big();
    char pad0[0x24];
    VObj* m_p28;
    char pad1[0xac];
    M1f0 m1;
    M1f0 m2;
    M54c m3;
    M1f0 m4;
    M1f0 m5;
    M1f0 m6;
    M1f0 m7;
    M1f0 m8;
    M1f0 m9;
    M1f0 m10;
    M1f0 m11;
    M1f0 m12;
    M1f0 m13;
    M1f0 m14;
    M1f0 m15;
    M2c4 m16;
    M2c4 m17;
    M2c4 m18;
    M2c4 m19;
    M2c4 m20;
    M2c4 m21;
    M22c m22;
    M22c m23;
    M22c m24;
    M1f0 m25;
    M1f0 m26;
    M2c4 m27;
    M2c8 m28;
    M1f0 m29;
};

Big::~Big() {
    int r = m_p28->Vfn();
    if (((X*)r)->M1(0x5f)) {
        int r2 = m_p28->Vfn();
        int r3 = ((X*)r2)->M2(0x5f, this);
        ((Y*)r3)->M3();
    }
}
