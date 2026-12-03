// Function: je_crt_006438e0
// Address:  0x006438e0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:15:38.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006438e0
/*
 * Notes:
 * Instantiation of VC7.1 Dinkumware STL stdext::_Hash<...>::erase(iterator _Where) in Engine_Runtime_CRT.cpp (VA 0x006438e0, 130 bytes), called by je_render_00646740. The hash table stores a 24-bit composite key (uint16_t at node+0x08, uint8_t at node+0x0a) hashed as ((size_t)key.hi << 16) + key.lo. Struct layout matches VC7.1 stdext::_Hash: +0x00 comparator/traits, +0x04 std::list (_Myhead at +0x08, _Mysize at +0x0c), +0x10 std::vector<iterator> (_Myfirst at +0x14), +0x20 _Mask, +0x24 _Maxidx. Uses 32-bit x86 __thiscall (this in ECX, hidden return pointer for std::list::iterator at [esp+0x4], _Where at [esp+0x8], ret 0x8). Computes the bucket via _Hashval, advances any leading bucket iterators pointing to _Where down to bucket 0, then unlinks and deletes the list node via _List.erase(_Where) (operator delete at je_crt_006b450d) and decrements _Mysize.
 */

#include "je_common.h"
#include <list>
#include <vector>

struct HashKey {
    uint16_t lo;
    uint8_t hi;
};

struct HashTable {
    uint32_t _Comp;
    std::list<HashKey> _List;
    std::vector<std::list<HashKey>::iterator> _Vec;
    uint32_t _Mask;
    uint32_t _Maxidx;

    size_t _Hashval(const HashKey& k) const {
        size_t num = ((static_cast<size_t>(k.hi) << 16) + k.lo) & _Mask;
        if (_Maxidx <= num) {
            num -= (_Mask >> 1) + 1;
        }
        return num;
    }

    std::list<HashKey>::iterator sub_006438e0(std::list<HashKey>::iterator where);
};

std::list<HashKey>::iterator HashTable::sub_006438e0(std::list<HashKey>::iterator where) {
    size_t bucket = _Hashval(*where);
    for (; where == _Vec[bucket]; --bucket) {
        ++_Vec[bucket];
        if (bucket == 0) {
            break;
        }
    }
    return _List.erase(where);
}
