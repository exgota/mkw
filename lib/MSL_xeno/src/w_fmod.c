extern double __ieee754_fmod(double, double);


double fmod(double __x, double __y) { return (double)__ieee754_fmod(__x, __y); }
