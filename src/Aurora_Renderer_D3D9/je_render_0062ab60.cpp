// Function: je_render_0062ab60
// Address:  0x0062ab60 (5582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T21:14:28.729Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062ab60
/*
 * Notes:
 * Node offsets +0x10 and +0x1c hold local position and scalar-first rotation. Children start at +0x2c with count at +0x30. Both output lists use the same preorder, so preserve child order to keep positions and rotations aligned. A scalar of +1 or -1 skips rotating the local offset.
 */

struct Vector3 {
    float x, y, z;

    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
};

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct Quaternion {
    float w, x, y, z;

    Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}
};

// Apply the local rotation first, then the parent rotation.
__forceinline Quaternion operator*(const Quaternion& local, const Quaternion& parent) {
    return Quaternion(
        parent.w * local.w - parent.x * local.x - parent.y * local.y - parent.z * local.z,
        parent.w * local.x + parent.x * local.w + parent.y * local.z - parent.z * local.y,
        parent.w * local.y - parent.x * local.z + parent.y * local.w + parent.z * local.x,
        parent.w * local.z + parent.x * local.y - parent.y * local.x + parent.z * local.w
    );
}

__forceinline Vector3 operator*(const Vector3& v, const Quaternion& q) {
    if (q.w == 1.0f || q.w == -1.0f)
        return v;

    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float xw = q.w * q.x;
    float yz = q.y * q.z;
    float yw = q.w * q.y;
    float zw = q.w * q.z;
    return Vector3(
        ((xy - zw) * v.y + (yw + xz) * v.z - (yy + zz) * v.x) * 2.0f + v.x,
        ((yz - xw) * v.z - (xx + zz) * v.y + (xy + zw) * v.x) * 2.0f + v.y,
        ((yz + xw) * v.y - (xx + yy) * v.z + (xz - yw) * v.x) * 2.0f + v.z
    );
}

template<class T>
struct CExoArrayList {
    T* data;
    int count;
    int capacity;

    void Allocate(int size);

    void Add(const T& value) {
        if (count == capacity)
            Allocate(capacity ? 2 * capacity : 8);
        data[count] = value;
        ++count;
    }
};

struct Node {
    unsigned char pad[0x10];
    Vector3 position;
    Quaternion rotation;
    CExoArrayList<Node*> children;

    const Vector3& GetPosition() const { return position; }
    const Quaternion& GetRotation() const { return rotation; }
};

#pragma inline_recursion(on)
void __cdecl sub_0062ab60(Node* node, CExoArrayList<Vector3>& positions,
                          CExoArrayList<Quaternion>& rotations,
                          Vector3 position, Quaternion rotation) {
    position = position + node->GetPosition() * rotation;
    rotation = node->GetRotation() * rotation;
    positions.Add(position);
    rotations.Add(rotation);

    for (int i = 0; i < node->children.count; ++i)
        sub_0062ab60(node->children.data[i], positions, rotations, position, rotation);
}
