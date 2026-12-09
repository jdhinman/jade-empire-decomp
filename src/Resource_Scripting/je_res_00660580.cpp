// Function: je_res_00660580
// Address:  0x00660580 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:44:59.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660580
/*
 * Notes:
 * This __thiscall method hashes a NUL-terminated name of at most 16 bytes (the length of a resource reference) with a CRC32-style table update and returns the hash modulo the entry count stored at this+0x18, i.e. a bucket index. The second stack argument is a 16-bit seed: declaring it unsigned short is what makes MSVC 7.1 emit mov bp, WORD PTR [esp+...] and a movzx of the seed for every unrolled block of four characters. The character is tested through its low byte only, which allows the partial-register mov dl idiom, and the index expression ((c + seed) ^ crc) & 0xFF reproduces the add/xor/and sequence exactly. The loop counter is unsigned, matching cmp esi,0x10 / jb, and a zero byte breaks out before the modulo. The final unsigned div uses edx=0 and the count field in ECX, which the compiler keeps holding this across the whole loop because this is only needed there; the remainder in EDX becomes the return value. No calls, no frame pointer and no floating point are involved.
 */

extern unsigned int g_crcTable[256];

class CEntryList
{
public:
    unsigned int HashString(const char* text, unsigned short seed);

private:
    char m_pad[0x18];
    unsigned int m_nCount;
};

unsigned int CEntryList::HashString(const char* text, unsigned short seed)
{
    unsigned int crc = 0;
    for (unsigned int i = 0; i < 16; i++)
    {
        char c = text[i];
        if (c == 0)
            break;
        crc = g_crcTable[((c + seed) ^ crc) & 0xFF] ^ (crc >> 8);
    }
    return crc % m_nCount;
}
