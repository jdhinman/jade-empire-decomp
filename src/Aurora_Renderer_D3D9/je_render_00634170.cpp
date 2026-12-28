// Function: je_render_00634170
// Address:  0x00634170 (3462 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T21:03:32.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00634170
/*
 * Notes:
 * Lightning branches attach between 10% and 90% of the parent span and inherit scaled sizes. The later half uses the target position and parent end tangent. Earlier branches use a randomized off-axis endpoint and opposite tangents. Field names and the 0.75 and 0.25 lateral coefficients are inferred because the packet numeric list ends at L431.
 */

#include <stdlib.h>

struct Vector {
    float x, y, z;

    Vector() {}
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
    Vector operator+(const Vector& b) const { return Vector(x + b.x, y + b.y, z + b.z); }
    Vector operator-(const Vector& b) const { return Vector(x - b.x, y - b.y, z - b.z); }
    Vector operator-() const { return Vector(-x, -y, -z); }
    Vector operator*(float k) const { return Vector(x * k, y * k, z * k); }
};

float Magnitude(const Vector&);
Vector operator/(const Vector&, float);
Vector Perpendicular(const Vector&);
Vector Normalize(const Vector&);

struct Quaternion {
    float w, x, y, z;
    Quaternion() {}
    Quaternion(Vector axis, float radians);
};

__forceinline Vector operator*(const Vector& v, const Quaternion& q)
{
    if (q.w == 1.0f || q.w == -1.0f)
        return v;
    float z = q.z, y = q.y, x = q.x, w = q.w;
    float xx = x * x, yy = y * y, zz = z * z;
    float xy = y * x, xz = z * x, xw = x * w;
    float yz = z * y, yw = y * w, zw = z * w;
    return Vector(
        2.0f * (-(yy + zz) * v.x + (xy - zw) * v.y + (yw + xz) * v.z) + v.x,
        2.0f * ((yz - xw) * v.z - (xx + zz) * v.y + (xy + zw) * v.x) + v.y,
        2.0f * ((yz + xw) * v.y - (xx + yy) * v.z + (xz - yw) * v.x) + v.z);
}

__forceinline Vector Rotate(const Vector& v, const Quaternion& q)
{
    if (q.w == 1.0f || q.w == -1.0f)
        return v;
    float z = q.z, y = q.y, x = q.x, w = q.w;
    float xx = x * x, yy = y * y, zz = z * z;
    float xy = y * x, xz = z * x, xw = x * w;
    float yz = z * y, yw = y * w, zw = z * w;
    return Vector(
        2.0f * (-(yy + zz) * v.x + (xy - zw) * v.y + (yw + xz) * v.z) + v.x,
        2.0f * ((xy + zw) * v.x - (xx + zz) * v.y + (yz - xw) * v.z) + v.y,
        2.0f * ((xz - yw) * v.x - (xx + yy) * v.z + (yz + xw) * v.y) + v.z);
}

template<class T> struct List {
    T* data;
    int count;
    int capacity;
};

struct Node {
    int fields[2];
    Vector position;
};

struct LightningSettings {
    int fields[18];
    int maxBranches;
};

struct SceneNode {
    virtual void Slot000();
    virtual void Slot004();
    virtual void Slot008();
    virtual void Slot00C();
    virtual void Slot010();
    virtual void Slot014();
    virtual void Slot018();
    virtual void Slot01C();
    virtual void Slot020();
    virtual void Slot024();
    virtual void Slot028();
    virtual void Slot02C();
    virtual void Slot030();
    virtual void Slot034();
    virtual void Slot038();
    virtual void Slot03C();
    virtual void Slot040();
    virtual void Slot044();
    virtual void Slot048();
    virtual void Slot04C();
    virtual void Slot050();
    virtual void Slot054();
    virtual void Slot058();
    virtual void Slot05C();
    virtual void Slot060();
    virtual void Slot064();
    virtual void Slot068();
    virtual void Slot06C();
    virtual void Slot070();
    virtual void Slot074();
    virtual void Slot078();
    virtual void Slot07C();
    virtual void Slot080();
    virtual void Slot084();
    virtual void Slot088();
    virtual void Slot08C();
    virtual void Slot090();
    virtual void Slot094();
    virtual void Slot098();
    virtual Vector SetPosition(Vector);
    virtual void Slot0A0();
    virtual void Slot0A4();
    virtual void Slot0A8();
    virtual Vector Position();
};

struct CAurLightning {
    int field00;
    LightningSettings* settings;
    int fields08[19];
    Vector startSize, endSize;
    int fields6c[32];
    int lifetime;
    int fieldsf0[5];
    int targetMode;
    int fields108[2];
    int delay;
    int field114;
    float tangentLength;
    int fields11c[3];
    int branchLifetime, branchDelay;
    int fields130[21];
    Vector origin;
    int fields190[12];
    List<Node*> nodes;
    int fields1cc[24];
    SceneNode* target;
    int fields230[12];
    List<Vector> points;
    int fields26c[3];
    List<Vector> tangents;
    int fields284[3];
    List<CAurLightning*> branches;
    List<int> attachments;
    int active;
    bool isBranch;

    void GenerateBranches();
};

static inline float UnitRandom()
{
    const float u = float(rand()) / (RAND_MAX + 1.0f);
    return u;
}

static const float Pi = 3.14159265f;

static inline float RandomTilt()
{
    const float u = (rand() / (RAND_MAX + 1.0f));
    const double angle = u * (Pi / 4);
    return angle;
}

void CAurLightning::GenerateBranches()
{
    LightningSettings* config = settings;
    active = 0;
    Vector span(0, 0, 0), axis(0, 0, 0), normal;
    if (!config->maxBranches || isBranch)
        return;
    span = nodes.data[nodes.count - 1]->position - nodes.data[0]->position;
    float length = Magnitude(span);
    axis = span / length;
    normal = Perpendicular(axis);
    if (length < 1.0f)
        return;

    active = rand() % (config->maxBranches + 1);
    Quaternion tilt, spin;
    for (int i = 0; i < active; ++i) {
        CAurLightning& child = *branches.data[i];
        float t = UnitRandom() * 0.8f + 0.1f;
        float scale = 1.0f - t;
        child.startSize.x = startSize.x * scale;
        child.startSize.y = startSize.y * scale;
        child.startSize.z = startSize.z * scale;
        child.endSize.x = endSize.x * scale;
        child.endSize.y = endSize.y * scale;
        child.endSize.z = endSize.z * scale;
        attachments.data[i] = int((nodes.count - 1) * t + 0.5f);
        const Vector& anchor = nodes.data[attachments.data[i]]->position;
        child.origin = anchor;
        child.points.data[0] = anchor;

        if (t > 0.5f) {
            child.targetMode = targetMode;
            child.points.data[1] = target->Position();
            tilt = Quaternion(normal, RandomTilt());
            spin = Quaternion(axis, UnitRandom() * (2 * Pi));
            child.tangents.data[0] = axis * tilt * spin * tangentLength;
            child.tangents.data[1] = tangents.data[tangents.count - 1];
        } else {
            float radius = length * 0.5f;
            float along = ((UnitRandom() + 1.0f) * 0.5f) * radius;
            float across = (UnitRandom() * 0.75f + 0.25f) * radius;
            spin = Quaternion(axis, UnitRandom() * (2 * Pi));
            child.points.data[1] = child.points.data[0] + axis * along + Rotate(normal, spin) * across;
            child.targetMode = 0;
            Vector direction = Normalize(child.points.data[1] - child.points.data[0]);
            Vector side = Perpendicular(direction);
            tilt = Quaternion(side, RandomTilt());
            spin = Quaternion(direction, UnitRandom() * (2 * Pi));
            child.tangents.data[0] = direction * tilt * spin * tangentLength;
            child.tangents.data[1] = -child.tangents.data[0];
        }

        child.target->SetPosition(child.points.data[1]);
        child.branchDelay = delay;
        child.branchLifetime = lifetime;
    }
}
