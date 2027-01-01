// Function: je_crt_00580f80
// Address:  0x00580f80 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:36.016Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580f80
/*
 * Notes:
 * Sibling destructor of the 0x0056ec90 family. The object has a 0xd8-byte base and two 0x1f0-byte widgets at +0x0d8 and +0x2c8. Destruction is reverse order through 0x00513df0 twice and then the base destructor 0x0051e490. The function is non-virtual here; the deleting wrapper is the caller at 0x00580f60. Because the body is empty, all observable behavior is member lifetime: if a widget destructor throws, SEH still unwinds the earlier sibling and the base. There are no field writes and no heap frees in this frame. When patching the parent class, keep both widgets 0x1f0 bytes and keep the base at 0xd8 or the lea offsets in this destructor will no longer match the live layout. The two widgets are the same type because they share one destructor address.
 */

class Base_00580f80 {
public:
    ~Base_00580f80();
    unsigned char pad[0xd8];
};
class Mid_00580f80 {
public:
    ~Mid_00580f80();
    unsigned char pad[0x1f0];
};
class Cls_00580f80 : public Base_00580f80 {
public:
    Mid_00580f80 m_a;
    Mid_00580f80 m_b;
    ~Cls_00580f80();
};
Cls_00580f80::~Cls_00580f80() {}
