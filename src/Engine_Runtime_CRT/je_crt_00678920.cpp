// Function: je_crt_00678920
// Address:  0x00678920 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:16.934Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00678920
/*
 * Notes:
 * This constructor initializes a small runtime object that owns a 0x2c-byte heap block and an embedded string. The string at +0x0c is default-constructed first, which is why the SEH frame is present. The constructor then allocates 0x2c bytes, and if the allocation succeeds it zero-fills all 11 dwords and clears the bytes at +0x28 and +0x29 of the block, including a redundant clear of the dword at +0x20. The object fields at +0x04, +0x08, +0x18 and +0x1c are set to zero and +0x20 is set to 1. The allocated pointer is stored at +0x00 even when allocation fails, in which case it is null and the zero-fill is skipped. The function is thiscall, takes no stack arguments, and returns this in EAX. Mods that replace the block must keep the 0x2c size and the two trailing flag bytes, because later code reads those bytes after the dword clear.
 */

extern "C" void* memset(void* p, int v, unsigned n);
struct BioString {
    char* a; unsigned b; unsigned c;
    BioString();
    ~BioString();
};
struct Block2c {
    unsigned d[11];
};
struct Obj678920 {
    Block2c* m_p;
    int m_n4;
    int m_n8;
    BioString m_s;
    int m_n18;
    int m_n1c;
    int m_n20;
    Obj678920();
};
Obj678920::Obj678920() {
    m_p = (Block2c*)new char[0x2c];
    if (m_p != 0) {
        memset(m_p, 0, 0x2c);
        m_p->d[8] = 0;
        ((char*)m_p)[0x29] = 0;
        ((char*)m_p)[0x28] = 0;
    }
    m_n4 = 0;
    m_n8 = 0;
    m_n18 = 0;
    m_n1c = 0;
    m_n20 = 1;
}
