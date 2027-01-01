// Function: je_render_005bff70
// Address:  0x005bff70 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:46.921Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bff70
/*
 * Notes:
 * Copy constructor for the renderer mesh-state object. The embedded pass-element list sits at +0x114 with pointer at +0x114, count at +0x118, and capacity at +0x11c. The inline list constructor zeros count, then capacity, then the pointer, which produces the observed store order and lets xor eax,eax issue before push esi. After that the constructor calls CopyFrom (the matched deep-copy at 0x005bedf0) with the source mesh-state pointer. The SEH frame exists because the list has a non-trivial destructor; if CopyFrom throws, unwind releases any elements already allocated. The constructor returns this in EAX and cleans one stack argument with ret 4. Modders must keep the 12-byte list layout at +0x114; changing count/capacity offsets breaks both this constructor and CopyFrom. The source pointer is assumed valid and is forwarded without a null check.
 */

struct List {
    void* p;
    int n;
    int cap;
    List() { n = 0; cap = 0; p = 0; }
    ~List();
};
struct Mesh {
    char pad[0x114];
    List elems;
    Mesh(void* src);
    ~Mesh();
    void CopyFrom(void* src);
};
Mesh::Mesh(void* src) {
    CopyFrom(src);
}
