// Function: je_game_0047a480
// Address:  0x0047a480 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:44.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a480
/*
 * Notes:
 * Destructor for a polymorphic game-logic object that owns one heap buffer at offset +0x10. On entry the derived vtable is installed so any virtual call during teardown dispatches to this class. The buffer is released with the CRT free helper even if the pointer is null, because the free routine accepts null, and the slot is then cleared so a second destructor pass will not double-free. After the body, the base vtable is restored. Offsets +0x04 through +0x0C are unused by this destructor and must stay intact for derived layout. Callers reach this through the virtual destructor slot; a scalar deleting destructor is a separate thunk. Modders replacing the allocator must keep the free/null pair, otherwise later code that tests +0x10 for null will treat a freed pointer as live.
 */

extern void __cdecl je_free(void* ptr);

class CGameBufBase {
public:
    virtual ~CGameBufBase() {}
};

class CGameBufObj : public CGameBufBase {
public:
    void* m_pad04;
    void* m_pad08;
    void* m_pad0C;
    void* m_pBuf;
    virtual ~CGameBufObj();
};

CGameBufObj::~CGameBufObj() {
    je_free(m_pBuf);
    m_pBuf = 0;
}
