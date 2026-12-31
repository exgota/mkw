// credits: kiwi
// https://github.com/kiwi515/ogws/blob/master/include/egg/math/eggMatrix.h

#ifndef EGG_MATH_MATRIX_H
#define EGG_MATH_MATRIX_H

#include "egg/math/eggVector.hpp"
#include "egg/math/eggQuat.hpp"

namespace EGG
{
    struct Matrix33f : public nw4r::math::MTX33
    {
        f32& operator()(int i, int j) { return mtx[i][j]; }
    };

    struct Matrix34f : public nw4r::math::MTX34
    {
        Matrix34f() {}
        Matrix34f(f32, f32, f32, f32,
            f32, f32, f32, f32,
            f32, f32, f32, f32);

        void makeZero()
        {
	    for(int i = 0; i < 3; i++) {
                for(int j = 0; j < 4; j++) {
                    mtx[i][j] = 0.0f;
                }
            }
        }

        // Copies the elements one by one, as floats
        void copyFrom(const Matrix34f& other)
        {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 4; j++) {
                    mtx[i][j] = other.mtx[i][j];
                }
            }
        }

        void inverseToC(Matrix34f& inv) const;
        void inverseTo(Matrix34f& inv) const;
        void makeIdentity();
        void fromQuat(const Quatf&);
        void makeQ(const Quatf&);
        void makeQT(const Quatf&, const Vector3f&);
        void makeS(const Vector3f&);
        void makeR(const Vector3f&);
        void makeRT(const Vector3f&, const Vector3f&);
        void makeSRT(const Vector3f&, const Vector3f&, const Vector3f&);
        void makeT(const Vector3f&);
        void makeST(const Vector3f& scale, const Vector3f& translation);
        void inverseTransposeTo(Matrix34f& result) const;
        void setAxisRotation(const Vector3f &, f32);
        void multiplyTo(const Matrix34f&, Matrix34f&) const;
        EGG::Vector3f multVector(const EGG::Vector3f&) const;
        // Defined inline and emitted in KartWheelPhysics
        EGG::Vector3f multVector33(const EGG::Vector3f&) const NEVER_INLINE;
        void loadPosMtx(u32);

        f32& operator()(int i, int j) { return mtx[i][j]; }
        f32 operator()(int i, int j) const { return mtx[i][j]; }

        // Columns: the three axes, then the translation
        void getBase(int index, Vector3f& base) const
        {
            base.x = (*this)(0, index);
            base.y = (*this)(1, index);
            base.z = (*this)(2, index);
        }
        void setBase(int index, const Vector3f& base)
        {
            (*this)(0, index) = base.x;
            (*this)(1, index) = base.y;
            (*this)(2, index) = base.z;
        }

        friend Vector3f operator*(const Matrix34f& M, const Vector3f& v) {
            Vector3f out;
            const float vecX = v.x;
            const float vecY = v.y;
            const float vecZ = v.z;
            out.x = (vecX * M.mtx[0][0]) + (vecY * M.mtx[0][1]) + (vecZ * M.mtx[0][2]);
            out.y = (vecX * M.mtx[1][0]) + (vecY * M.mtx[1][1]) + (vecZ * M.mtx[1][2]);
            out.z = (vecX * M.mtx[2][0]) + (vecY * M.mtx[2][1]) + (vecZ * M.mtx[2][2]);
            return out;
        }

        static Matrix34f ident;
    };
inline Vector3f operator*(f32 lhs, const Vector3f& rhs) {return Vector3f(lhs*rhs.x, lhs*rhs.y, lhs*rhs.z);}

class Matrix34f_aligned8 : public Matrix34f {} __attribute__ ((aligned (8)));;
}

#endif
