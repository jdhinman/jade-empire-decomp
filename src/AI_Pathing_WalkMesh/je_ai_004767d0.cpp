// Function: je_ai_004767d0
// Address:  0x004767d0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:31.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004767d0
/*
 * Notes:
 * This constructor creates the AI pathing node pool owned by the object. It allocates 16 bytes, and if allocation succeeds it constructs the pool with capacity 0x2000; a failed allocation stores a null pointer. After the pool pointer is written at offset +0x00, the constructor clears +0x08, +0x0c, +0x10 and +0x04 in that order. The function is thiscall with no stack arguments, returns this in EAX, and uses an SEH frame so a throwing pool constructor can free the allocation. Modders changing pool capacity must keep the 0x2000 argument and the 16-byte pool layout used by the pool constructor at the following address.
 */

struct Pool00476630 {
    char m_data[16];
    Pool00476630(unsigned int nCapacity);
};
struct Obj004767d0 {
    Pool00476630* m_pPool;
    int m_n04;
    int m_n08;
    int m_n0c;
    int m_n10;
    Obj004767d0();
};
Obj004767d0::Obj004767d0() {
    m_pPool = new Pool00476630(0x2000);
    m_n08 = 0;
    m_n0c = 0;
    m_n10 = 0;
    m_n04 = 0;
}
