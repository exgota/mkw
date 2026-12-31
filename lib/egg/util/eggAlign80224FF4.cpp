typedef unsigned int u32;

extern "C" u32 fn_80224FF4(u32 a, u32 b) {
    return (u32)(b + a - 1) & (u32)(~(u32)(b - 1));
}
