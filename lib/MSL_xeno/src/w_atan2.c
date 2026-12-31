extern double __ieee754_atan2(double, double);


double atan2(double __x, double __y) { return (double)__ieee754_atan2(__x, __y); }
