// Function: je_ai_00476aa0
// Address:  0x00476aa0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:08:29.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476aa0
/*
 * Notes:
 * Reset() of a pathing walk-mesh bitmap holder (AI_Pathing_WalkMesh.cpp). this+4 points to a Bitmap block: +0x10 signed bit count, +0x14 byte offset into an address-keyed map, +0x18 backing buffer. this+8 is an array of 8-byte Entry records {int id; unsigned char value; pad[3]}, this+0x10 the entry count. Behaviour: (1) if the backing buffer exists, zero ceil(bits/32)*4 bytes of it; the signed (bits+31)>>5 arithmetic shift followed by *4 comes from memset(buf,0,((bits+31)>>5)*4) with int bits; the rep stosd/rep stosb pair is the stock MSVC memset expansion (dword body + size&3 tail). (2) Walk entries from the last index down to 0: for a live id (!= -1) write value into byte [id + offset] - id is really a target address, offset a per-block displacement - then mark the record id as -1; the compiler folds the loop decrement into the mark address ([ecx+eax*8+8] after sub eax,1). (3) count = 0. Calling convention __thiscall (this in ecx on entry, moved to edx because ecx is needed by rep stos and loop scratch); leaf, ret. The exact allocation (ebx pushed only after the i>=0 guard, byte in bl) falls out of i and this being live at the byte load, leaving no other byte-addressable register free.
 */

#include "je_common.h"

struct Bitmap {
    uint8_t pad[0x10];
    int bits;          // +0x10
    int offset;        // +0x14
    void* buffer;      // +0x18
};

struct Entry {
    int id;            // +0
    uint8_t value;     // +4
    uint8_t pad[3];
};

struct Obj {
    void* vtable;      // +0
    Bitmap* a;         // +4
    Entry* arr;        // +8
    int padC;          // +0xC
    int count;         // +0x10
    void Reset();
};

void Obj::Reset() {
    if (a->buffer)
        memset(a->buffer, 0, ((a->bits + 31) >> 5) * 4);
    for (int i = count - 1; i >= 0; --i) {
        if (arr[i].id != -1)
            ((char*)arr[i].id)[a->offset] = arr[i].value;
        arr[i].id = -1;
    }
    count = 0;
}
