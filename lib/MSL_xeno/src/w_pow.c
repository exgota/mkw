extern double __ieee754_pow(double, double);

double pow(double __x, double __y) { return (double)__ieee754_pow(__x, __y); }
