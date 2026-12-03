// Function: je_render_00628d30
// Address:  0x00628d30 (560 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:13:41.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628d30
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall model resource loader method (VA 0x00628D30, 560 bytes, 187 instructions, ret 0x10) operating on a loader header object whose first four 32-bit unsigned fields store section sizes: +0x00 (m_nHeaderSize, primary MDL payload size), +0x04 (m_nDataSizeA), +0x08 (m_nDataSizeB), and +0x0C (m_nDataSizeC), where m_nDataSizeA + m_nDataSizeB > 0 indicates secondary MDX vertex/geometry stream data is required and total secondary buffer size is m_nDataSizeC + m_nDataSizeB + m_nDataSizeA. Parameters are (streamA, streamB, useAltPath, name). It reads the four 4-byte header fields via je_render_00613900 / je_render_00613960, returning NULL immediately if the first read fails. It allocates and copies the primary buffer (m_nHeaderSize bytes) with operator new[] and intrinsic memcpy. If m_nDataSizeA + m_nDataSizeB > 0 and streamB is NULL, it formats an error message into a 512-byte stack buffer (triggering MSVC /GS security cookie protection in the 0x210-byte stack frame) using je_render_005d5030 (with or without the optional resource name), frees the primary buffer, and returns NULL. Otherwise it reads and copies the secondary buffer when m_nDataSizeA + m_nDataSizeB is non-zero, releases the mapped read buffer, and dispatches to je_render_00628910 (when !useAltPath) or je_render_00628c60 (when useAltPath) to construct the RenderModel. Finally, it queries the inner ModelData via je_render_005a2720, binds streamB at +0xBC and streamA at +0x48, resets streamA via je_render_00613e20(streamA, 0), cleans up streamB, frees the temporary secondary copy (while the created model retains ownership of dstHeader), and returns the model pointer. ABI/codegen notes: declaring dstData = 0 after the srcData if/else enables MSVC 2003 zero-register CSE into edi across L77-L122; writing m_nDataSizeC + m_nDataSizeB + m_nDataSizeA consistently across ReadStreamChunk, new[], and memcpy with distinct header pointer locals matches the exact [ebx+0xC], [ebx+0x8], [ebx+0x4] evaluation order at L132-L135.
 */

#include "je_common.h"
#include <string.h>

struct ModelData {
    uint8_t pad00[0x48];
    void *m_pStreamA;
    uint8_t pad4c[0x70];
    void *m_pStreamB;
};

struct RenderModel {
    ModelData *GetData();
};

extern "C" {
    void *ReadStreamChunk(uint32_t size, void *stream);
    void ReleaseStreamChunk(void *stream, void *ptr);
    void FormatError(char *buf, int32_t bufSize, const char *fmt, ...);
    void ResetStream(void *stream, int32_t offset);
    void CleanupStreamB(void *stream);
}

struct ModelLoader {
    uint32_t m_nHeaderSize;
    uint32_t m_nDataSizeA;
    uint32_t m_nDataSizeB;
    uint32_t m_nDataSizeC;

    RenderModel *CreateModelA(void *headerBuf, void *dataBuf, void *streamA);
    RenderModel *CreateModelB(void *headerBuf, void *dataBuf, void *streamA);
    RenderModel *sub_00628d30(void *streamA, void *streamB, bool useAltPath, const char *name);
};

RenderModel *ModelLoader::sub_00628d30(void *streamA, void *streamB, bool useAltPath, const char *name) {
    char errBuf[512];
    uint32_t *p0 = (uint32_t *)ReadStreamChunk(4, streamA);
    if (!p0) {
        return 0;
    }
    m_nHeaderSize = *p0;
    ReleaseStreamChunk(streamA, p0);

    uint32_t *p1 = (uint32_t *)ReadStreamChunk(4, streamA);
    m_nDataSizeA = *p1;
    ReleaseStreamChunk(streamA, p1);

    uint32_t *p2 = (uint32_t *)ReadStreamChunk(4, streamA);
    m_nDataSizeB = *p2;
    ReleaseStreamChunk(streamA, p2);

    uint32_t *p3 = (uint32_t *)ReadStreamChunk(4, streamA);
    m_nDataSizeC = *p3;
    ReleaseStreamChunk(streamA, p3);

    void *srcHeader = ReadStreamChunk(m_nHeaderSize, streamA);
    uint8_t *dstHeader = new uint8_t[m_nHeaderSize];
    memcpy(dstHeader, srcHeader, m_nHeaderSize);
    ReleaseStreamChunk(streamA, srcHeader);

    if (m_nDataSizeA + m_nDataSizeB > 0 && !streamB) {
        if (name) {
            FormatError(errBuf, 512, "Missing data stream for %s", name);
        } else {
            FormatError(errBuf, 512, "Missing data stream");
        }
        delete[] dstHeader;
        return 0;
    }

    void *srcData;
    if (m_nDataSizeA + m_nDataSizeB > 0) {
        srcData = ReadStreamChunk(m_nDataSizeC + m_nDataSizeB + m_nDataSizeA, streamB);
    } else {
        srcData = 0;
    }

    uint8_t *dstData = 0;
    if (m_nDataSizeA + m_nDataSizeB != 0) {
        dstData = new uint8_t[m_nDataSizeC + m_nDataSizeB + m_nDataSizeA];
        memcpy(dstData, srcData, m_nDataSizeC + m_nDataSizeB + m_nDataSizeA);
    }

    ReleaseStreamChunk(streamA, srcData);

    RenderModel *model;
    if (!useAltPath) {
        model = CreateModelA(dstHeader, dstData, streamA);
    } else {
        model = CreateModelB(dstHeader, dstData, streamA);
    }

    model->GetData()->m_pStreamB = streamB;
    model->GetData()->m_pStreamA = streamA;
    ResetStream(streamA, 0);
    CleanupStreamB(streamB);
    delete[] dstData;
    return model;
}
