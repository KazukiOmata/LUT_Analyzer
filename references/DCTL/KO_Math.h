
// // Kazuki Omata
// //KO_Math.h
// //version 0.0.1
// //2025/09/02


#ifndef _KO_MATH_
#define _KO_MATH_


// -------------------------------------------
// mathmatical const
__CONSTANT__ float math_PI = 3.14159265358979323846264338327950288f;

// -------------------------------------------

// struct

typedef struct {
    float x, y, z, w, m;
} float5;

// row vector
typedef struct {
    float2 r0, r1;
} mat2;

// row vector
typedef struct {
    float3 r0, r1, r2;
} mat3;

// row vector
typedef struct {
    float4 r0, r1, r2, r3;
} mat4;

// -------------------------------------------

// 行ベクトルのをx2扱い
__DEVICE__ mat2 make_mat2( float2 A, float2 B) {
    mat2 m;
    m.r0 = A; 
    m.r1 = B;
    return m;
}

// row vector3つの行列を作成
__DEVICE__ mat3 make_mat3( float3 A, float3 B, float3 C) {
    mat3 m;
    m.r0 = A; 
    m.r1 = B; 
    m.r2 = C;
    return m;
}

__DEVICE__ mat4 make_mat4( float4 A, float4 B, float4 C, float4 D) {
    mat4 m;
    m.r0 = A; 
    m.r1 = B; 
    m.r2 = C;
    m.r3 = D;
    return m;
}

__DEVICE__ float deg2rad(float deg){
    float radian = deg * math_PI / 180.0f;
    return radian;

}

__DEVICE__ float rad2deg(float radian){
    float degree = radian * 180.0f / math_PI;
    return degree;
}



__DEVICE__ float min_f3( float3 a) {
    return _fminf( a.x, _fminf( a.y, a.z));
}

__DEVICE__ float max_f3( float3 a) {
    return _fmaxf( a.x, _fmaxf( a.y, a.z));
}

__DEVICE__ float3 max_f3_f( float3 a, float b) {
    float3 out;
    out.x =_fmaxf(a.x, b); out.y =_fmaxf(a.y, b); out.z =_fmaxf(a.z, b);
    return out;
}

__DEVICE__ float clip( float v) {
    return _fminf(v, 1.0f);
}

__DEVICE__ float3 clip_f3( float3 in) {
    float3 out;
    out.x = clip( in.x); out.y = clip( in.y); out.z = clip( in.z);
    return out;
}

__DEVICE__ float3 add_f_f3( float a, float3 b) {
    float3 out;
    out.x = a + b.x; out.y = a + b.y; out.z = a + b.z;
    return out;
}

__DEVICE__ float3 pow_f3( float3 a, float b) {
    float3 out;
    out.x = _powf(a.x, b); out.y = _powf(a.y, b); out.z = _powf(a.z, b);
    return out;
}

__DEVICE__ float3 exp10_f3( float3 a) {
    float3 out;
    out.x = _exp10f(a.x); out.y = _exp10f(a.y); out.z = _exp10f(a.z);
    return out;
}

__DEVICE__ float3 log10_f3( float3 a) {
    float3 out;
    out.x = _log10f(a.x); out.y = _log10f(a.y); out.z = _log10f(a.z);
    return out;
}

__DEVICE__ float _sign( float x) {
    float y;
    if (x < 0.0f) y = -1.0f;
    else if (x > 0.0f) y = 1.0f;
    else y = 0.0f;
    return y;
}
// https://trev16.hatenablog.com/entry/2025/11/04/204259
// https://colour.readthedocs.io/en/master/_modules/colour/algebra/common.html#spow
__DEVICE__ float spow(float n, float power){
    return _sign(n) * _powf(_fabs(n), power);
}

__DEVICE__ float3 spow_f3(float3 n, float power){
    float3 out;
    out.x = spow(n.x, power);
    out.y = spow(n.y, power);
    out.z = spow(n.z, power);

    return out;
}


__DEVICE__ float3 mult_f_f3( float f, float3 x) {
    float3 r;
    r.x = f * x.x; r.y = f * x.y; r.z = f * x.z;
    return r;
}

__DEVICE__ float3 add_f3_f3( float3 x, float3 y) {
    float3 r;
    r.x = x.x + y.x; r.y = x.y + y.y; r.z = x.z + y.z;
    return r;
}

__DEVICE__ float3 sub_f3_f3( float3 x, float3 y) {
    float3 r;
    r.x = x.x - y.x; r.y = x.y - y.y; r.z = x.z - y.z;
    return r;
}

__DEVICE__ float3 cross_f3_f3( float3 x, float3 y) {
    float3 r;
    r.z = x.x * y.y - x.y * y.x; r.x = x.y * y.z - x.z * y.y; r.y = x.z * y.x - x.x * y.z;
    return r;
}

__DEVICE__ float3 clamp_f3( float3 A, float mn, float mx) {
    float3 out;
    out.x = _clampf( A.x, mn, mx); out.y = _clampf( A.y, mn, mx); out.z = _clampf( A.z, mn, mx);
    return out;
}

__DEVICE__ float dot_f3_f3( float3 x, float3 y) {
    return x.x * y.x + x.y * y.y + x.z * y.z;
}

__DEVICE__ float length_f3( float3 x) {
    return _sqrtf( x.x * x.x + x.y * x.y + x.z * x.z );
}

__DEVICE__ mat2 transpose_f22( mat2 A) {
    mat2 B;
    B.r0 = make_float2(A.r0.x, A.r1.x); B.r1 = make_float2(A.r0.y, A.r1.y);
    return B;
}

__DEVICE__ mat3 transpose_f33( mat3 A) {
    float r[3][3];
    float a[3][3] = {{A.r0.x, A.r0.y, A.r0.z}, {A.r1.x, A.r1.y, A.r1.z}, {A.r2.x, A.r2.y, A.r2.z}};
    for( int i = 0; i < 3; ++i){
        for( int j = 0; j < 3; ++j){
            r[i][j] = a[j][i];
        }
    }
    mat3 R = make_mat3(make_float3(r[0][0], r[0][1], r[0][2]), make_float3(r[1][0], r[1][1], r[1][2]), make_float3(r[2][0], r[2][1], r[2][2]));
    return R;
}

// scalar * matrix
__DEVICE__ mat3 mult_f_f33( float f, mat3 A) {
    float r[3][3];
    float a[3][3] = {{A.r0.x, A.r0.y, A.r0.z}, {A.r1.x, A.r1.y, A.r1.z}, {A.r2.x, A.r2.y, A.r2.z}};
    for( int i = 0; i < 3; ++i ){
        for( int j = 0; j < 3; ++j ){
            r[i][j] = f * a[i][j];
        }
    }
    mat3 R = make_mat3(make_float3(r[0][0], r[0][1], r[0][2]), make_float3(r[1][0], r[1][1], r[1][2]), make_float3(r[2][0], r[2][1], r[2][2]));
    return R;
}

// 行ベクトル * 行列
// ==  転置行列*列ベクトル
__DEVICE__ float3 mult_f3_f33( float3 X, mat3 A) {
    float r[3];
    float x[3] = {X.x, X.y, X.z};
    float a[3][3] = {{A.r0.x, A.r0.y, A.r0.z}, {A.r1.x, A.r1.y, A.r1.z}, {A.r2.x, A.r2.y, A.r2.z}};
    for( int i = 0; i < 3; ++i){
        r[i] = 0.0f;
        for( int j = 0; j < 3; ++j){
            r[i] = r[i] + x[j] * a[j][i];
        }
    }
    return make_float3(r[0], r[1], r[2]);
}

// 行列*列ベクトル
// == 行ベクトル * 転置行列
__DEVICE__ float3 mult_f33_f3( mat3 A, float3 X) {
    float r[3];
    float x[3] = {X.x, X.y, X.z};
    float a[3][3] = {{A.r0.x, A.r0.y, A.r0.z}, {A.r1.x, A.r1.y, A.r1.z}, {A.r2.x, A.r2.y, A.r2.z}};
    for( int i = 0; i < 3; ++i){
        r[i] = 0.0f;
        for( int j = 0; j < 3; ++j){
            r[i] = r[i] + x[j] * a[i][j];
        }
    }
    return make_float3(r[0], r[1], r[2]);
}

// matrix * matrix
__DEVICE__ mat3 mult_f33_f33( mat3 A, mat3 B) {
    float r[3][3];
    float a[3][3] = {
        {A.r0.x, A.r0.y, A.r0.z},
        {A.r1.x, A.r1.y, A.r1.z},
        {A.r2.x, A.r2.y, A.r2.z}
    };
    float b[3][3] = {
        {B.r0.x, B.r0.y, B.r0.z},
        {B.r1.x, B.r1.y, B.r1.z},
        {B.r2.x, B.r2.y, B.r2.z}
    };
    for( int i = 0; i < 3; ++i){
        for( int j = 0; j < 3; ++j){
            r[i][j] = 0.0f;
            for( int k = 0; k < 3; ++k){
                r[i][j] = r[i][j] + a[i][k] * b[k][j];
            }
        }
    }
    mat3 R = make_mat3(make_float3(r[0][0], r[0][1], r[0][2]), make_float3(r[1][0], r[1][1], r[1][2]), make_float3(r[2][0], r[2][1], r[2][2]));
    return R;
}

    

__DEVICE__ mat3 add_f33_f33( mat3 A, mat3 B) {
    float r[3][3];
    float a[3][3] = {{A.r0.x, A.r0.y, A.r0.z}, {A.r1.x, A.r1.y, A.r1.z}, {A.r2.x, A.r2.y, A.r2.z}};
    float b[3][3] = {{B.r0.x, B.r0.y, B.r0.z}, {B.r1.x, B.r1.y, B.r1.z}, {B.r2.x, B.r2.y, B.r2.z}};
    for( int i = 0; i < 3; ++i ){
        for( int j = 0; j < 3; ++j ){
            r[i][j] = a[i][j] + b[i][j];
        }
    }
    mat3 R = make_mat3(make_float3(r[0][0], r[0][1], r[0][2]), make_float3(r[1][0], r[1][1], r[1][2]), make_float3(r[2][0], r[2][1], r[2][2]));
    return R;
}

//行列式と余因子行列から逆行列を求める方法
// mat3はrow vectorを集めた行列
__DEVICE__ mat3 invert_f33( mat3 A) {
    mat3 R;
    float result[3][3];
    float a[3][3] = {{A.r0.x, A.r0.y, A.r0.z}, {A.r1.x, A.r1.y, A.r1.z}, {A.r2.x, A.r2.y, A.r2.z}};
    float det = a[0][0] * a[1][1] * a[2][2] + a[0][1] * a[1][2] * a[2][0]
    + a[0][2] * a[1][0] * a[2][1] - a[2][0] * a[1][1] * a[0][2]
    - a[2][1] * a[1][2] * a[0][0] - a[2][2] * a[1][0] * a[0][1];
    if( det != 0.0f ){
        // 余因子行列が定義より転置させないといけないため、計算が転置している
        result[0][0] = a[1][1] * a[2][2] - a[1][2] * a[2][1]; result[0][1] = a[2][1] * a[0][2] - a[2][2] * a[0][1];
        result[0][2] = a[0][1] * a[1][2] - a[0][2] * a[1][1]; result[1][0] = a[2][0] * a[1][2] - a[1][0] * a[2][2];
        result[1][1] = a[0][0] * a[2][2] - a[2][0] * a[0][2]; result[1][2] = a[1][0] * a[0][2] - a[0][0] * a[1][2];
        result[2][0] = a[1][0] * a[2][1] - a[2][0] * a[1][1]; result[2][1] = a[2][0] * a[0][1] - a[0][0] * a[2][1];
        result[2][2] = a[0][0] * a[1][1] - a[1][0] * a[0][1];
        R = make_mat3(make_float3(result[0][0], result[0][1], result[0][2]), make_float3(result[1][0], result[1][1],
        result[1][2]), make_float3(result[2][0], result[2][1], result[2][2]));
        return mult_f_f33( 1.0f / det, R);
    }
    // 行列式が0なときは、単位行列を返しておく。
    R = make_mat3(make_float3(1.0f, 0.0f, 0.0f), make_float3(0.0f, 1.0f, 0.0f), make_float3(0.0f, 0.0f, 1.0f));
    return R;
}


#endif	// _KO_MATH_
