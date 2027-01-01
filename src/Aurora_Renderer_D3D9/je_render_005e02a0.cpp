// Function: je_render_005e02a0
// Address:  0x005e02a0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:48:59.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e02a0
/*
 * Notes:
 * Destructor for a renderer object that uses multiple inheritance around an Aurora scene object. Layout recovered from the listing: a 4-byte polymorphic primary base at +0x00; a CAurObject-like base at +0x04 whose destructor is the matched CAurObject::~CAurObject at je_render_005b5840; that base carries its own primary vtable at +0x04 and a secondary interface vtable at +0x14, matching CAurObject's CAurRenderInterface at +0x10 relative to the scene object. The derived destructor writes all three vtables, then null-checks and frees the owned pointer at +0x2C8 through operator delete (je_crt_006b2306). EH state 1 covers that body; state 0 is written before calling the CAurObject destructor on this+4. After the base teardown the primary vtable is restored. The local frame is 8 bytes for the saved this and the +4 subobject pointer. Modders must keep the +4 adjustment when calling the scene-object destructor; invoking it on the most-derived this would mis-handle the embedded CAurBaseSubObject at +0x04 of CAurObject. The +0x2C8 pointer is owned exclusively by this derived class and is released before the base destructor walks the scene object's arrays and parts. A null pointer is safe; a stale non-null pointer is not.
 */

void __cdecl operator delete(void*);
class Primary5e02a0 {
public:
    virtual ~Primary5e02a0() {}
};
class Sub45e02a0 {
public:
    virtual ~Sub45e02a0();
    unsigned char m_pad[0x0c];
};
class IFace145e02a0 {
public:
    virtual ~IFace145e02a0();
};
class CAurLike5e02a0 : public Sub45e02a0, public IFace145e02a0 {
public:
    unsigned char m_pad[0x2c4 - 0x14];
    void* m_pBuf;
    ~CAurLike5e02a0();
};
class CRenderMI5e02a0 : public Primary5e02a0, public CAurLike5e02a0 {
public:
    virtual ~CRenderMI5e02a0();
};
CRenderMI5e02a0::~CRenderMI5e02a0() {
    if (m_pBuf != 0) {
        operator delete(m_pBuf);
    }
}
