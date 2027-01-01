// Function: je_render_005dc6c0
// Address:  0x005dc6c0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:51.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc6c0
/*
 * Notes:
 * Virtual destructor of a D3D9 resource object with two polymorphic bases. The primary base occupies +0x00 through +0x77; the side base vtable sits at +0x78; the COM interface pointer is at +0x7C. The destructor writes both derived vtables, and if the interface pointer is non-null it calls stdcall Release (vtable slot 2) by pushing the interface pointer. It then restores the side-base vtable and runs the primary base destructor at 005dc580. SEH state 1 covers the Release call so a throw still destroys both bases. Modders holding D3D or COM objects in this slot must Release them here; leaking the pointer keeps the device resource alive. The caller 005dd750 is the scalar deleting destructor path for heap instances.
 */

#include "je_common.h"
class C5dc6c0Base {
public:
    virtual ~C5dc6c0Base();
    unsigned char m_pad[0x74];
};
class IFace6c0 {
public:
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
class CSide6c0 {
public:
    virtual ~CSide6c0() {}
};
class C5dc6c0 : public C5dc6c0Base, public CSide6c0 {
public:
    IFace6c0* m_pIface;
    virtual ~C5dc6c0();
};
C5dc6c0::~C5dc6c0() {
    if (m_pIface != 0) {
        m_pIface->Release();
    }
}
