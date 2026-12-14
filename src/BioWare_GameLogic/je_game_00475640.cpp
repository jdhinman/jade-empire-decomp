// Function: je_game_00475640
// Address:  0x00475640 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:31:10.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00475640
/*
 * Notes:
 * CAnimationTrackChunk::LoadFromBuffer (0x00475640, 155 B) deserializes a binary header and two parallel variable-length data arrays from a contiguous memory buffer.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine binary asset/state deserialization layer. Reads four 32-bit header fields from a serialized stream, derives the element count from the difference between two range bounds (`m_nEndFrame - m_nStartFrame`), allocates two heap buffers of `9 * count` and `28 * count` bytes, and copies both blocks out of the stream.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx` -> `ebx`): `CAnimationTrackChunk` instance.
 * - `pBuffer` (`[esp+0x10]` -> `ebp`): pointer to the serialized input stream.
 * - `this + 0x00` (`m_nHeader00`), `this + 0x04` (`m_nHeader04`), `this + 0x08` (`m_nStartFrame`), `this + 0x0c` (`m_nEndFrame`): four 32-bit header integers.
 * - `this + 0x10` (`m_pPackedKeys`): heap buffer of `9 * (m_nEndFrame - m_nStartFrame)` bytes.
 * - `this + 0x14` (`m_pFrameData`): heap buffer of `28 * (m_nEndFrame - m_nStartFrame)` bytes.
 * 
 * Algorithm & Side Effects:
 * 1. Reads four sequential 32-bit integers from `pBuffer`, advancing the pointer by 16 bytes.
 * 2. Computes `nCount = m_nEndFrame - m_nStartFrame`, allocates `nCount * 9` bytes for `m_pPackedKeys` and `nCount * 28` bytes for `m_pFrameData` via `operator new[]`.
 * 3. Copies `nCount * 9` bytes from `pBuffer` into `m_pPackedKeys`, and `nCount * 28` bytes from `pBuffer + nCount * 9` into `m_pFrameData`, then returns `1`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /Oi` computes `nCount * 9` via `lea edi, [esi+esi*8]`, `nCount * 28` via `lea eax, [esi*8]; sub eax, esi; add eax, eax; add eax, eax`, and inlines both `memcpy` calls as `rep movsd` + `rep movsb` with 4 bytes of local scratch (`push ecx`).
 */

#include <string.h>

class CAnimationTrackChunk {
public:
    int m_nHeader00;
    int m_nHeader04;
    int m_nStartFrame;
    int m_nEndFrame;
    unsigned char* m_pPackedKeys;
    unsigned char* m_pFrameData;

    int LoadFromBuffer(const unsigned char* pBuffer);
};

int CAnimationTrackChunk::LoadFromBuffer(const unsigned char* pBuffer) {
    m_nHeader00 = *(const int*)pBuffer;
    pBuffer += 4;
    m_nHeader04 = *(const int*)pBuffer;
    pBuffer += 4;
    m_nStartFrame = *(const int*)pBuffer;
    pBuffer += 4;
    m_nEndFrame = *(const int*)pBuffer;
    pBuffer += 4;

    int nCount = m_nEndFrame - m_nStartFrame;
    int nKeyBytes = nCount * 9;
    m_pPackedKeys = new unsigned char[nKeyBytes];
    int nFrameBytes = nCount * 28;
    m_pFrameData = new unsigned char[nFrameBytes];

    memcpy(m_pPackedKeys, pBuffer, nKeyBytes);
    memcpy(m_pFrameData, pBuffer + nKeyBytes, nFrameBytes);
    return 1;
}
