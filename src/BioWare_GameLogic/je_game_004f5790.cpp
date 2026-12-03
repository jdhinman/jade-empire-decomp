// Function: je_game_004f5790
// Address:  0x004f5790 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:14.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5790
/*
 * Notes:
 * Constructor je_game_004f5790 (89 bytes, __thiscall returning this in eax) initializes a 0x4C-byte object across a three-level class hierarchy (Base1 -> Derived1 -> Derived2). Base1 (0x28 bytes) stores vptr (+0x00), owned subobject pointer (+0x04), zero-initialized Vector3 (+0x08..+0x10), scalar fields (+0x14, +0x18, +0x20), uninitialized pointer slot (+0x1c), and an object ID sentinel (+0x24) loaded from a global. Derived1 (+0x28..+0x48) adds owned pointer (+0x28), zeroed Vector3 (+0x2c..+0x34), scalar (+0x38), sentinel ID (+0x3c), and Vector3 (+0x40..+0x48), then clears Base1::m_1c and m_p28 in its constructor body. Derived2 sets the final vtable at +0x00. Because member constructors execute before constructor bodies, Vec3Ctor and ObjIdCtor fields emit before body zero-stores, matching MSVC 2003 /O2 /Ob2 scheduling exactly. Note: g_uInvalidId models the external OBJECT_INVALID sentinel global; no heap allocation or exceptions occur.
 */

#include "je_common.h"
extern uint32_t g_uInvalidId;
struct Vec3Ctor { float x, y, z; Vec3Ctor() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct ObjIdCtor { uint32_t id; ObjIdCtor() { id = g_uInvalidId; } };
class Base1 {
public:
    void* m_p04;
    Vec3Ctor m_v08;
    uint32_t m_14;
    uint32_t m_18;
    void* m_1c;
    uint32_t m_20;
    ObjIdCtor m_24;
    virtual ~Base1() {}
    Base1() {
        m_p04 = 0;
        m_14 = 0;
        m_18 = 0;
        m_20 = 0;
    }
};
class Derived1 : public Base1 {
public:
    void* m_p28;
    Vec3Ctor m_v2c;
    uint32_t m_38;
    ObjIdCtor m_3c;
    Vec3Ctor m_v40;
    virtual ~Derived1() {}
    Derived1() {
        m_38 = 0;
        m_1c = 0;
        m_p28 = 0;
    }
};
class Derived2 : public Derived1 {
public:
    virtual ~Derived2() {}
    Derived2();
};
Derived2::Derived2() {}
