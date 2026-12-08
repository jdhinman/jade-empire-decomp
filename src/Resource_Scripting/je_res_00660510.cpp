// Function: je_res_00660510
// Address:  0x00660510 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:24:18.033Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660510
/*
 * Notes:
 * Resource-registry lookup helper from Jade Empire's Resource_Scripting subsystem. The owning object is a small registry: a 32-bit element count at +0x18 and a pointer to a packed array of 28-byte (0x1c) records at +0x1c. Each record starts with a 16-byte key block that Entry::Match compares against a caller-supplied 16-byte value, and carries a 16-bit identifier at +0x1a used as a cheap pre-filter before that comparison. Find(outIndex, context, key) walks the array in order and returns the first record whose 16-bit id equals key and whose Match(context) succeeds, writing the zero-based index through outIndex and returning 1. A missing registry or no match returns 0 and leaves outIndex untouched. The base pointer is reloaded every iteration because Match may reallocate the array, so the loop deliberately never caches the record address across the call. The stride 0x1c plus the two offsets fully define the record layout, so a mod can reuse this routine with its own record type as long as the 16-byte key block and the 16-bit pre-filter stay at the same offsets. Edge cases: empty registry (count 0) skips the loop; duplicate keys resolve to the lowest index; outIndex is written only on success.
 */

struct Entry
{
    char m_keyData[16];
    int m_n10;
    int m_n14;
    unsigned short m_w18;
    unsigned short m_wKey;
    int Match(void* p);
};

class CEntryList
{
public:
    int Find(int* out, void* ctx, unsigned short key);

private:
    char m_pad[0x18];
    unsigned m_nCount;
    Entry* m_pEntries;
};

int CEntryList::Find(int* out, void* ctx, unsigned short key)
{
    if (m_pEntries == 0)
        return 0;
    for (unsigned i = 0; i < m_nCount; i++)
    {
        if (m_pEntries[i].m_wKey == key && m_pEntries[i].Match(ctx))
        {
            *out = i;
            return 1;
        }
    }
    return 0;
}
