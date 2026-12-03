// Function: je_game_0047a9f0
// Address:  0x0047a9f0 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:50:39.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a9f0
/*
 * Notes:
 * CFactory::CreateByType (0x0047a9f0, 213 bytes) is a __thiscall factory method (ret 0x4, unused this) that instantiates one of three derived game object classes from an integer type tag. Type 0 allocates 0x100 bytes and invokes CType0::CType0(0) (0x0050f480) under EH state 0; type 2 allocates 0x1c bytes and invokes CType2::CType2() (0x004784c0) under EH state 1; type 1 allocates 0x34 bytes and invokes CType1::CType1() (0x00478f90) under EH state 2. Any other type ID or failed allocation returns nullptr. Modders adding custom object subtypes to this factory can hook the fallback return path to handle new type IDs without disturbing existing IDs 0, 1, and 2.
 */

typedef int int32_t;

struct CBase {
    int32_t m_nBase;
};

struct CType0 : public CBase {
    char m_pad[0x100 - 4];
    CType0(int32_t nFlag);
};

struct CType1 : public CBase {
    char m_pad[0x34 - 4];
    CType1();
};

struct CType2 : public CBase {
    char m_pad[0x1c - 4];
    CType2();
};

struct CFactory {
    CBase* CreateByType(int32_t nType);
};

CBase* CFactory::CreateByType(int32_t nType) {
    if (nType == 0) {
        return new CType0(0);
    }
    if (nType == 2) {
        return new CType2();
    }
    if (nType == 1) {
        return new CType1();
    }
    return 0;
}
