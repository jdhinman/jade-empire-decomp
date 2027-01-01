// Function: je_render_005f4900
// Address:  0x005f4900 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:48.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4900
/*
 * Notes:
 * CRenderShader::GetBucketIndex at 0x005F4900. this is ECX. The shader stores a raw bucket or material key at offset 0x3C. The method forwards that key to ResolveBucket at 0x00599660 and returns the resolved opaque-bucket index in EAX. Callers such as QueueRenderNode at 0x00615DC0 use the result to append a render node into g_aOpaqueBuckets[index]. There are no stack arguments and the function ends with a plain ret. A modder who changes the +0x3C field or the helper mapping will reroute every opaque node that uses this shader. Returning a constant without calling the helper would skip whatever remapping 0x00599660 applies, including any default-bucket fallback.
 */

int ResolveBucket(int nBucket);
struct CRenderShader {
    char m_pad[0x3c];
    int m_nBucket;
    int GetBucketIndex();
};
int CRenderShader::GetBucketIndex() {
    return ResolveBucket(m_nBucket);
}
