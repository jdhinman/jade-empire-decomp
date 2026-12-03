// Function: je_crt_0049c8e0
// Address:  0x0049c8e0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:31:34.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c8e0
/*
 * Notes:
 * sub_0049c8e0 (VA 0x0049c8e0, Engine_Runtime_CRT bucket of Jade Empire: Special Edition) is a 4-byte __thiscall accessor that returns the 32-bit value at offset +0x1C of its object. The class and field names (CExoRuntimeBuffer::GetSize) are inferred. BioWare's Aurora engine prefixes runtime classes with CExo and commonly exposes size/count accessors this way, but the bytes alone cannot identify the owner, and identical getters may be folded to this address. The CRT bucket assignment comes from address range only. Check callers to confirm what +0x1C means before renaming. Modding cautions: if the value is a size or count, callers trust it for bounds, so a hook reporting a larger value than the real allocation causes out-of-bounds access. Patching this function affects every folded caller. ABI: __thiscall, this in ECX, no stack arguments, plain ret, result in EAX.
 */

class CExoRuntimeBuffer {
public:
    uint32_t GetSize() const;

private:
    uint8_t m_pad00[0x1c];
    uint32_t m_size;
};

uint32_t CExoRuntimeBuffer::GetSize() const
{
    return m_size;
}
