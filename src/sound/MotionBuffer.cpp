#include <rk_types.h>

namespace {
struct Sample {
    f32 x, y, z;
    void assign(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    void set(const Sample& s) { x = s.x; y = s.y; z = s.z; }
};

struct Point {
    f32 x, y;
    Point(f32 x, f32 y) : x(x), y(y) {}
    Point(const Point& p) : x(p.x), y(p.y) {}
};

struct Crossing {
    int start;
    int direction;
};

struct MotionBuffer {
    void* vtable;
    int current;
    f32 threshold;
    Crossing crossing[3];
    Sample* samples;

    void wrap(int& i) {
        if (i < 0) i += 128;
        else if (i >= 128) i -= 128;
    }
    f32& value(int i, int axis) {
        wrap(i);
        return (&samples[i].x)[axis];
    }
    f32 difference(int i, int axis, int step) {
        return value(i, axis) - value(i - step, axis);
    }
};
}

extern "C" {
void __ct__Q23EGG8Vector3fFv();
void __dt__Q23EGG8Vector3fFv();
Sample* __construct_new_array(void*, void (*)(), void (*)(), u32, u32);
void __destroy_new_array(void*, void (*)());
void VEC3_sub(Sample*, const Sample&, const Sample&);
Point __pl__Q23EGG8Vector2fCFRCQ23EGG8Vector2f(const Point&, const Point&);
MotionBuffer* fn_1_20D278(MotionBuffer*, int);
void fn_1_20D8E0(MotionBuffer*, int);
Sample fn_1_20D484(MotionBuffer*, int) __attribute__((never_inline));
void fn_1_20D4AC(Sample*, MotionBuffer*, int, int) __attribute__((never_inline));
Point fn_1_20DCC8(MotionBuffer*, const Point&, const Point&, const Point&, const Point&, f32) __attribute__((never_inline));
Point fn_1_20DE08(const Point&, f32) __attribute__((never_inline));

f32 lbl_1_data_168D0 = 0.08f;
void* lbl_1_data_168D4[] = {0, 0, (void*)fn_1_20D278};

MotionBuffer* fn_1_20D1EC(MotionBuffer* self, int sensitive) {
    self->current = 0;
    self->vtable = lbl_1_data_168D4;
    self->samples = 0;
    self->threshold = sensitive ? 2.09f : 3.39f;
    self->samples = __construct_new_array(::operator new[](0x610), __ct__Q23EGG8Vector3fFv,
                                         __dt__Q23EGG8Vector3fFv, sizeof(Sample), 128);
    return self;
}

MotionBuffer* fn_1_20D278(MotionBuffer* self, int freeMemory) {
    if (self) {
        self->vtable = lbl_1_data_168D4;
        __destroy_new_array(self->samples, __dt__Q23EGG8Vector3fFv);
        self->samples = 0;
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

void fn_1_20D2EC(MotionBuffer* self) {
    Sample* samples = self->samples;
    for (int i = 0; i < 128; ++i) {
        Sample& s = samples[i];
        s.x = s.y = s.z = 0.0f;
    }
    for (int i = 0; i < 3; ++i) {
        self->crossing[i].start = 0;
        self->crossing[i].direction = 0;
    }
}

void fn_1_20D3E8(MotionBuffer* self, const Sample& input) {
    Sample sample;
    sample.set(input);
    self->current = (self->current + 1) % 128;
    self->samples[self->current].set(sample);
    for (int i = 0; i < 3; ++i) fn_1_20D8E0(self, i);
}

Sample fn_1_20D484(MotionBuffer* self, int index) {
    return self->samples[index];
}

void fn_1_20D4AC(Sample* out, MotionBuffer* self, int index, int step) {
    self->wrap(index);
    int previous = index - step;
    if (previous < 0) previous += 128;
    VEC3_sub(out, self->samples[index], self->samples[previous]);
}

void fn_1_20D4EC(Sample* out, MotionBuffer* self, int index, int step) {
    self->wrap(index);
    Sample current;
    fn_1_20D4AC(&current, self, index, step);
    --index;
    self->wrap(index);
    Sample previous;
    fn_1_20D4AC(&previous, self, index, step);
    VEC3_sub(out, current, previous);
}

Sample fn_1_20D5A8(MotionBuffer* self, int index) {
    return fn_1_20D484(self, index);
}

int fn_1_20D5AC() { return 128; }

f32 fn_1_20D5B4(MotionBuffer* self, int axis, int start, int end) {
    if (end < start) end += 128;
    f32 maximum = -9999.9f;
    for (int i = 0; i < end - start; ++i) {
        const f32& value = self->value(start + i, axis);
        if (value > maximum) maximum = value;
    }
    return maximum;
}

f32 fn_1_20D620(MotionBuffer* self, int axis, int start, int end) {
    if (end < start) end += 128;
    f32 minimum = 9999.9f;
    for (int i = 0; i < end - start; ++i) {
        const f32& value = self->value(start + i, axis);
        if (value < minimum) minimum = value;
    }
    return minimum;
}

void fn_1_20D68C(MotionBuffer* self, const Sample& input) {
    Sample sample;
    sample.assign(input.x, input.y, input.z);
    self->current = (self->current + 1) % 128;
    self->samples[self->current].set(sample);
    for (int i = 0; i < 3; ++i) fn_1_20D8E0(self, i);
}

void fn_1_20D728(MotionBuffer* self, int& index) { self->wrap(index); }
f32& fn_1_20D754(MotionBuffer* self, int index, int axis) { return self->value(index, axis); }
f32 fn_1_20D788(MotionBuffer* self, int index, int axis, int step) {
    return self->difference(index, axis, step);
}
f32 fn_1_20D7EC(MotionBuffer* self, int index, int axis, int step) {
    return self->difference(index, axis, step) - self->difference(index - 1, axis, step);
}
f32& fn_1_20D8AC(MotionBuffer* self, int index, int axis) { return self->value(index, axis); }

void fn_1_20D8E0(MotionBuffer* self, int axis) {
    int index = self->current;
    f32 threshold = self->threshold;
    f32& current = self->value(index, axis);
    f32& previous = self->value(index - 1, axis);
    Crossing& crossing = self->crossing[axis];
    int start = crossing.start;
    if (!crossing.direction) {
        if (current >= threshold) {
            crossing.direction = 1;
            crossing.start = index;
        } else if (current <= -threshold) {
            crossing.direction = -1;
            crossing.start = index;
        }
        return;
    }
    bool finished = false;
    bool clipped = false;
    if (crossing.direction > 0) {
        if (previous < threshold) {
            finished = true;
            clipped = !(current < threshold);
        }
    } else if (previous > -threshold) {
        finished = true;
        clipped = !(current > -threshold);
    }
    if (!finished) return;

    int end = index - 1;
    if (end < start) end += 128;
    int length = end - start - 1;
    f32& before = self->value(start - 2, axis);
    f32& first = self->value(start - 1, axis);
    f32& left = self->value(start, axis);
    f32& right = self->value(end - 1, axis);
    f32& last = self->value(end, axis);
    Point tangent0(1.0f, first - before);
    Point tangent1(1.0f, clipped ? last - right : current - last);
    Point p0(0.0f, left);
    Point p1(length, right);
    if (length > 0) {
        for (int i = start; i < end; ++i) {
            Point p = fn_1_20DCC8(self, p0, tangent0, p1, tangent1, f32(i - start) / length);
            f32& value = self->value(i, axis);
            f32 y = p.y;
            if (__fabs(y) > threshold) {
                if (y > 0.0f) y += lbl_1_data_168D0 * (y - threshold) * (length * length);
                else y += lbl_1_data_168D0 * (y + threshold) * (length * length);
            }
            value = y;
        }
    }
    crossing.direction = 0;
}

Point fn_1_20DCC8(MotionBuffer*, const Point& a, const Point& da, const Point& b, const Point& db, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 h0 = 1.0f + (2.0f * t3 - 3.0f * t2);
    f32 h1 = -2.0f * t3 + 3.0f * t2;
    f32 h2 = t + (t3 - 2.0f * t2);
    f32 h3 = t3 - t2;
    const Point& start = fn_1_20DE08(a, h0);
    const Point& end = fn_1_20DE08(b, h1);
    const Point& positions = __pl__Q23EGG8Vector2fCFRCQ23EGG8Vector2f(start, end);
    const Point& slope0 = fn_1_20DE08(da, h2);
    const Point& partial = __pl__Q23EGG8Vector2fCFRCQ23EGG8Vector2f(positions, slope0);
    const Point& slope1 = fn_1_20DE08(db, h3);
    const Point& result = __pl__Q23EGG8Vector2fCFRCQ23EGG8Vector2f(partial, slope1);
    return result;
}

Point fn_1_20DE08(const Point& p, f32 scale) {
    // Preserve the trailing zero in the original constant pool.
    const double zero = 0.0;
    return Point(p.x * scale, p.y * scale);
}
}
