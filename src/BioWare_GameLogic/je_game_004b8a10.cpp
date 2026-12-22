// Function: je_game_004b8a10
// Address:  0x004b8a10 (349 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T13:16:07.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8a10
/*
 * Notes:
 * Member-wise copy assignment for a 0xC4-byte game-logic state record (likely a combat/creature status snapshot in BioWare_GameLogic.cpp). Calling convention is __thiscall: destination record in ECX (kept in ESI), source pointer passed on the stack (loaded into EDI) and ret 4; returns the destination pointer in EAX so chained assignments work. Layout from the emitted stores: dword at 0x00; two bytes at 0x04 and 0x05; dword at 0x08; an unused padding dword at 0x0c; then 17 consecutive dwords from 0x10 through 0x50. Four 12-byte sub-objects sit at 0x54, 0x80, 0x94 and 0xA4; each is copied via an out-of-line operator= call (helper 0x653700, which behaves like a growable-string/ref assignment: compares this against source, frees old storage, allocates length+1 and copies bytes, returning the destination pointer). Between them: eight dwords at 0x60-0x7c, two dwords at 0x8c-0x90, one dword at 0xa0, and five trailing dwords at 0xb0-0xc0. Invariant: all 12-byte members are deep-copied, so self-assignment is delegated to the sub-object operators; the compiler rotates EAX/ECX/EDX across the simple field copies and hoists each lea/push argument setup ahead of the preceding dword store, which this explicit assignment order reproduces byte-for-byte.
 */

// BioWare_GameLogic: member-wise copy assignment of a large game state record.

struct Sub12 {
    int a, b, c;
    Sub12& operator=(const Sub12& other);
};

struct BigRecord {
    int f00;
    unsigned char f04;
    unsigned char f05;
    unsigned char pad06[2];
    int f08;
    int pad0c;
    int f10, f14, f18, f1c, f20, f24, f28, f2c;
    int f30, f34, f38, f3c, f40, f44, f48, f4c, f50;
    Sub12 s54;
    int f60, f64, f68, f6c, f70, f74, f78, f7c;
    Sub12 s80;
    int f8c, f90;
    Sub12 s94;
    int fa0;
    Sub12 sa4;
    int fb0, fb4, fb8, fbc, fc0;

    BigRecord& Assign(const BigRecord& o);
};

BigRecord& BigRecord::Assign(const BigRecord& o)
{
    f00 = o.f00;
    f04 = o.f04;
    f05 = o.f05;
    f08 = o.f08;
    f10 = o.f10;
    f14 = o.f14;
    f18 = o.f18;
    f1c = o.f1c;
    f20 = o.f20;
    f24 = o.f24;
    f28 = o.f28;
    f2c = o.f2c;
    f30 = o.f30;
    f34 = o.f34;
    f38 = o.f38;
    f3c = o.f3c;
    f40 = o.f40;
    f44 = o.f44;
    f48 = o.f48;
    f4c = o.f4c;
    f50 = o.f50;
    s54 = o.s54;
    f60 = o.f60;
    f64 = o.f64;
    f68 = o.f68;
    f6c = o.f6c;
    f70 = o.f70;
    f74 = o.f74;
    f78 = o.f78;
    f7c = o.f7c;
    s80 = o.s80;
    f8c = o.f8c;
    f90 = o.f90;
    s94 = o.s94;
    fa0 = o.fa0;
    sa4 = o.sa4;
    fb0 = o.fb0;
    fb4 = o.fb4;
    fb8 = o.fb8;
    fbc = o.fbc;
    fc0 = o.fc0;
    return *this;
}
