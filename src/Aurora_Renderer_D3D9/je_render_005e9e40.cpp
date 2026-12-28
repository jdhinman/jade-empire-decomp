// Function: je_render_005e9e40
// Address:  0x005e9e40 (3100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T23:42:25.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e9e40
/*
 * Notes:
 * This cdecl routine computes axis-aligned bounds for a mesh node. ESI holds the node and EDI its mesh at +4. The virtual call through +0x64 selects walkmesh data. For a render mesh the routine locks a vertex stream, reads the signed short count at mesh +0xec and uses the format at +0x114 to step through positions. Below seven degrees it rotates the completed box once. For larger angles it rotates each point before expanding the bounds. Walkmeshes read Vector3 entries from +0x124 with count at +0x128. The quaternion is at node +0x14 and translation at +8. Each nonempty path rounds translated extrema to 0.001 before writing node +0x44 and +0x50. Keeping both extrema in one bounds object permits independent coordinate updates without swapping the two stack locations.
 */

#include <string.h>
#include <math.h>

struct Vector3 {
    float x, y, z;

    void operator+=(const Vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
    }
};

__forceinline void Translate(Vector3& r, const Vector3& a, const Vector3& b) {
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
}

struct Matrix3 { float m[9]; };

struct Quaternion {
    float w, x, y, z;
    Matrix3* ToMatrix(Matrix3* dest) const;
    float Angle() const {
        float length = (float)sqrt(x*x + y*y + z*z);
        return (float)(atan2(length, w) * 2.0);
    }
};

__forceinline void RotateBufferPoint(Vector3& work, const Vector3& v, const Quaternion& q) {
    const float& w = q.w;
    const float& x = q.x;
    const float& y = q.y;
    const float& z = q.z;

    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = x * y;
    float xz = x * z;
    float xw = w * x;
    float yz = y * z;
    float yw = w * y;
    float zw = w * z;
    work.x = ((xy - zw) * v.y - (yy + zz) * v.x + (yw + xz) * v.z) * 2.0f + v.x;
    work.y = ((xy + zw) * v.x - (xx + zz) * v.y + (yz - xw) * v.z) * 2.0f + v.y;
    work.z = ((xz - yw) * v.x - (xx + yy) * v.z + (yz + xw) * v.y) * 2.0f + v.z;
}

__forceinline void CopyComponent(float& dest, const float& src) {
    // Preserve the exact coordinate bits, including signed zero.
    memcpy(&dest, &src, sizeof(float));
}

__forceinline void RotateWalkmeshPoint(Vector3& work, const Quaternion& q, const Vector3& v) {
    const float& z = q.z;
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = z * z;
    float xy = q.x * q.y;
    float xz = q.x * z;
    float xw = q.w * q.x;
    float yz = q.y * z;
    float yw = q.w * q.y;
    float zw = q.w * z;
    work.x = ((xy - zw) * v.y + (yw + xz) * v.z - (yy + zz) * v.x) * 2.0f + v.x;
    work.y = ((yz - xw) * v.z - (xx + zz) * v.y + (xy + zw) * v.x) * 2.0f + v.y;
    work.z = ((yz + xw) * v.y - (xx + yy) * v.z + (xz - yw) * v.x) * 2.0f + v.z;
}

__forceinline void RotateCoordinates(Vector3& r, const Quaternion& q, const Vector3& v, float& px, float& py, float& pz) {
    if (q.w == 1.0f || q.w == -1.0f) {
        CopyComponent(px, v.x);
        CopyComponent(py, v.y);
        CopyComponent(pz, v.z);
    } else {
        RotateWalkmeshPoint(r, q, v);
        CopyComponent(py, r.y);
        CopyComponent(px, r.x);
        CopyComponent(pz, r.z);
    }
}

struct DXBuffer {
    unsigned char pad[0xb4];
    void** buffers;
};

struct MeshBuffer {
    DXBuffer* AsDX();
};

struct VertexFormat {
    int offset;
    unsigned char pad04[0xc];
    int stride;
    unsigned char pad14[0x1c];
    int stream;
};

struct Mesh {
    unsigned char pad00[8];
    MeshBuffer* buffer;
    unsigned char pad0c[0xb0];
    int positionOffset;
    unsigned char padc0[0x2c];
    short count;
    unsigned char padee[0x26];
    VertexFormat* format;
    unsigned char pad118[0xc];
    Vector3* vertices;
    int vertexCount;
};

struct Node {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual int IsWalkmesh();
    Mesh* mesh;
    Vector3 position;
    Quaternion rotation;
    unsigned char pad24[0x20];
    Vector3 minimum, maximum;
};

unsigned char* Lock(void* vb, int offset, int size, int flags);
void Unlock(void* vb);
void RotateBounds(const Matrix3& m, const Vector3& low, const Vector3& high,
                  Vector3& outLow, Vector3& outHigh);
float RoundTo(float value, float unit);

__forceinline void RoundBounds(Vector3& work, const Vector3& v) {
    float z = RoundTo(v.z, 0.001f);
    float y = RoundTo(v.y, 0.001f);
    work.x = RoundTo(v.x, 0.001f);
    work.y = y;
    work.z = z;
}

__forceinline void Expand(const Vector3& v, Vector3& low, Vector3& high) {
    if (low.x < v.x) { if (!(v.x < high.x)) high.x = v.x; } else low.x = v.x;
    if (low.y < v.y) { if (!(v.y < high.y)) high.y = v.y; } else low.y = v.y;
    if (low.z < v.z) { if (!(v.z < high.z)) high.z = v.z; } else low.z = v.z;
}

struct Bounds { Vector3 high; Vector3 low; };
struct VertexPair { Vector3 v; Vector3 pos; };
struct RotationWorkspace { Vector3 work; Matrix3 matrix; };

void __cdecl sub_005e9e40(Node* node) {
    Bounds bounds;
    Vector3& high = bounds.high;
    Vector3& low = bounds.low;
    VertexPair points;
    Vector3& v = points.v;
    Vector3& pos = points.pos;
    RotationWorkspace workspace;
    Vector3& work = workspace.work;

    high.x = -100000.0f; high.y = -100000.0f; high.z = -100000.0f;
    low.x = 100000.0f; low.y = 100000.0f; low.z = 100000.0f;
    pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;

    int isWalkmesh = node->IsWalkmesh();
    Mesh* mesh = node->mesh;
    if (!isWalkmesh) {
        DXBuffer* dx = mesh->buffer->AsDX();
        void* vb = dx->buffers[mesh->format->stream];
        unsigned char* data = Lock(vb, 0, 0, 0x10);
        int offset = mesh->format->offset;
        int stride = mesh->format->stride;
        if (mesh->count > 0) {
            if (node->rotation.Angle() < 0.12217304855585098f) {
                // For rotations under seven degrees, rotate the box once.
                float* p = (float*)(data + offset + mesh->positionOffset);
                v.x = p[0]; v.y = p[1]; v.z = p[2];
                high = low = v;
                for (int i = 1; i < mesh->count; ++i) {
                    float* p = (float*)(data + offset + i * stride + mesh->positionOffset);
                    v.x = p[0]; v.y = p[1]; v.z = p[2];
                    Expand(v, low, high);
                }

                RotationWorkspace local;
                Matrix3& matrix = local.matrix;
                Vector3& translated = local.work;
                VertexPair out;
                out.pos.x = 0;
                out.pos.y = 0;
                out.pos.z = 0;
                out.v.x = 0;
                out.v.y = 0;
                out.v.z = 0;
                RotateBounds(*node->rotation.ToMatrix(&matrix), low, high, out.pos, out.v);
                Translate(translated, out.pos, node->position);
                low = translated;
                Translate(translated, out.v, node->position);
                high = translated;
                RoundBounds(translated, low);
                low = translated;
                RoundBounds(translated, high);
                high = translated;
            } else {
                float* p = (float*)(data + offset + mesh->positionOffset);
                pos.x = p[0]; pos.y = p[1]; pos.z = p[2];

                {
                    float vx, vy, vz;
                    if (node->rotation.w == 1.0f || node->rotation.w == -1.0f) {
                        Vector3 input = pos;
                        CopyComponent(vx, input.x);
                        CopyComponent(vy, input.y);
                        CopyComponent(vz, input.z);
                    } else {
                        RotateBufferPoint(work, pos, node->rotation);
                        CopyComponent(vy, work.y);
                        CopyComponent(vx, work.x);
                        CopyComponent(vz, work.z);
                    }
                    CopyComponent(low.x, vx);
                    CopyComponent(low.y, vy);
                    CopyComponent(low.z, vz);
                    CopyComponent(high.x, vx);
                    CopyComponent(high.y, vy);
                    CopyComponent(high.z, vz);
                }

                for (int i = 1; i < mesh->count; ++i) {
                    float* p = (float*)(data + offset + i * stride + mesh->positionOffset);
                    pos.x = p[0]; pos.y = p[1]; pos.z = p[2];

                    float vx;
                    if (node->rotation.w == 1.0f || node->rotation.w == -1.0f) {
                        CopyComponent(vx, pos.x);
                        CopyComponent(work.y, pos.y);
                        CopyComponent(work.z, pos.z);
                    } else {
                        RotateBufferPoint(work, pos, node->rotation);
                        CopyComponent(vx, work.x);
                    }
                    CopyComponent(v.x, vx);
                    CopyComponent(v.y, work.y);
                    CopyComponent(v.z, work.z);
                    Expand(v, low, high);
                }
                low += node->position;
                high += node->position;
                RoundBounds(work, low);
                low = work;
                RoundBounds(work, high);
                high = work;
            }
        }
        dx = mesh->buffer->AsDX();
        Unlock(dx->buffers[mesh->format->stream]);
    } else if (mesh->vertexCount > 0) {
        // Walkmesh vertices are already available in system memory.
        float px, py, pz;
        RotateCoordinates(work, node->rotation, mesh->vertices[0], px, py, pz);

        CopyComponent(low.x, px);
        CopyComponent(low.y, py);
        CopyComponent(low.z, pz);
        high.x = low.x;
        high.y = low.y;
        CopyComponent(high.z, pz);
        for (int i = 1; i < mesh->vertexCount; ++i) {
            float wx, wy, wz;
            RotateCoordinates(work, node->rotation, mesh->vertices[i], wx, wy, wz);
            CopyComponent(v.x, wx);
            CopyComponent(v.y, wy);
            CopyComponent(v.z, wz);
            Expand(v, low, high);
        }
        low.x += node->position.x;
        low.y += node->position.y;
        low.z += node->position.z;
        high += node->position;
        RoundBounds(work, low);
        low = work;
        RoundBounds(work, high);
        high = work;
    }
    node->minimum = low;
    node->maximum = high;
}
