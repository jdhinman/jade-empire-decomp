// Function: je_crt_0046a510
// Address:  0x0046a510 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:13.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a510
/*
 * Notes:
 * Destructor for a runtime object that owns three non-trivial members at offsets +0x00, +0x2C, and +0x64. The destructor body is empty; the compiler destroys the members in reverse construction order. Each member destructor is the shared string or container teardown helper. The EH states step from 1 to 0 to -1 so a throw in a later member destructor still destroys the earlier members. The gaps between offsets show that the first member occupies at least 0x2C bytes and the second at least 0x38 bytes. Modders who insert fields must preserve those offsets or the destructor will tear down the wrong subobjects. The function is thiscall with plain ret and does not free the object itself; a separate deleting thunk handles heap release when needed.
 */

class CStrSlot0 {
public:
    ~CStrSlot0();
    unsigned char m_data[0x2c];
};

class CStrSlot1 {
public:
    ~CStrSlot1();
    unsigned char m_data[0x38];
};

class CStrSlot2 {
public:
    ~CStrSlot2();
    unsigned char m_data[4];
};

class CTripleStrObj {
public:
    CStrSlot0 m_slot0;
    CStrSlot1 m_slot1;
    CStrSlot2 m_slot2;
    ~CTripleStrObj();
};

CTripleStrObj::~CTripleStrObj() {
}
