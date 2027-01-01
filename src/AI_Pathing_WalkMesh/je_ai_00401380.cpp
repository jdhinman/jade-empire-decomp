// Function: je_ai_00401380
// Address:  0x00401380 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:49.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401380
/*
 * Notes:
 * WalkMeshEntry::Unlink copies the 8-byte ObjectRef at +0x14 into the caller-provided return buffer and leaves the source intact. Layout is type at +0x14 and payload/magic at +0x18. Because ObjectRef has a destructor, MSVC returns it through a hidden pointer (the sole stack argument, ret 4) and the caller later poisons the temporary with type 6 and 0xabacadab. Callers 0x00402430 and 0x00402500 read the returned type/payload before that poison runs. Changing the destructor sentinel breaks every consumer that treats 0xabacadab as use-after-destroy. The copy is a plain two-dword transfer with no ownership transfer; 0x00401350 is the stealing twin that also clears the source.
 */

struct ObjectRef {
    unsigned int m_nType;
    unsigned int m_nMagic;
    ~ObjectRef() {
        m_nType = 6;
        m_nMagic = 0xabacadab;
    }
};

struct WalkMeshEntry {
    unsigned char pad[0x14];
    ObjectRef m_ref;
    ObjectRef Unlink();
};

ObjectRef WalkMeshEntry::Unlink()
{
    return m_ref;
}
