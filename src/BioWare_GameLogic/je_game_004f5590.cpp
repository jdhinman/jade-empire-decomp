// Function: je_game_004f5590
// Address:  0x004f5590 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:39:52.226Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5590
/*
 * Notes:
 * sub_004f5590 (VA 0x004f5590, BioWare_GameLogic, Jade Empire: Special Edition) is a 4-byte __thiscall accessor that returns a pointer to the member at offset +0x3C of its object. It does not read memory; it only computes this+0x3C. Layout constraint worth knowing: the neighbouring accessor sub_004f5580 (VA 0x004f5580) returns this+0x40, only 4 bytes further on. Unless the two pointers deliberately overlap (one returning a sub-field of a larger struct that starts at +0x3C), the member here is at most 4 bytes: a dword, an int, a float, a pointer, or a packed flags word. It cannot be a full Vector3 or Quaternion. I declared it as a uint32_t flags word as an honest placeholder; the class name CJadeCreature and the field name are both inferred and unconfirmed. A third accessor in the same cluster, sub_004f5650, returns this+0x28, so all three likely belong to one class whose header-declared accessors were emitted out of line. How to identify the field: look at what callers do with the pointer. A 4-byte integer load, an fld (float), or a pointer dereference each points to a different type. If a caller reads 16 bytes starting at +0x3C, the overlapping-struct reading is correct instead. Modding cautions: the returned pointer aliases live object state, so writing through it bypasses any setter logic (dirty flags, network or save sync, event dispatch). It is valid only while the object lives and must never be freed. Hooking this address can affect other folded classes with an identical +0x3C accessor. ABI: __thiscall, this in ECX, no stack arguments, plain ret, pointer in EAX.
 */

class CJadeCreature {
public:
    uint32_t* GetStateFlags();

private:
    uint8_t m_pad00[0x3c];
    uint32_t m_stateFlags;
};

uint32_t* CJadeCreature::GetStateFlags()
{
    return &m_stateFlags;
}
