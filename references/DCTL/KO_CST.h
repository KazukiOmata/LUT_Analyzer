// // Kazuki Omata
// //KO_CST.h
// //version 0.0.1
// //2025/09/02



// //function, matrix, vector, const...etc


#include "KO_Math.h"

#ifndef _KO_CST_
#define _KO_CST_

// //------------------------------------------------
// //typedef



typedef struct {
    float2 red; float2 green; float2 blue; float2 white;
} Chromaticities;

// //------------------------------------------------
// // constant


// // https://www.wikiwand.com/de/RGB-Farbraum
// //ここではCIE 1931 2度視野のxyの値
// //CIE 1964 10度視野のxyも値も下のwikiに記載あり
// // https://en.wikipedia.org/wiki/Standard_illuminant


__CONSTANT__ float3 A_whitepoint = make_float3(0.4476f, 0.4075f, 1.0f - 0.4476f -0.4075f);
__CONSTANT__ float3 B_whitepoint = make_float3(0.3486f, 0.3516f, 1.0f - 0.3486f - 0.3516f);
__CONSTANT__ float3 C_whitepoint = make_float3(0.3101f, 0.3162f, 0.3737f);
__CONSTANT__ float3 D50_whitepoint = make_float3(0.3457f, 0.3585f, 0.2958f);
__CONSTANT__ float3 D55_whitepoint = make_float3(0.3325f, 0.3475f, 1.0f-0.3475f-0.3325f);
__CONSTANT__ float3 D60_whitepoint = make_float3(0.32163f, 0.33774f, 1.0f-0.3475f-0.3325f);//https://github.com/colour-science/colour/issues/394
__CONSTANT__ float3 D65_whitepoint = make_float3(0.312713f, 0.329016f, 0.358271f);
__CONSTANT__ float3 D75_whitepoint = make_float3(0.2991f, 0.3149f, 1.0f- 0.2991f - 0.3149f);
__CONSTANT__ float3 D93_whitepoint = make_float3(0.2831f, 0.2971f, 1.0f- 0.2831f - 0.2971f); // https://en.wikipedia.org/wiki/Standard_illuminant
__CONSTANT__ float3 E_whitepoint = make_float3(1.0f/3.0f, 1.0f/3.0f, 1.0f/3.0f);

// https://en.wikipedia.org/wiki/Template:Color_temperature_white_points
__CONSTANT__ float3 F1_whitepoint = make_float3(0.31310f, 0.33727f, 1.0f- 0.31310f - 0.33727f);
__CONSTANT__ float3 F2_whitepoint = make_float3(0.37208f, 0.37529f, 1.0f- 0.37208f - 0.37529f);

__CONSTANT__ float3 F8_whitepoint = make_float3(0.3458f, 0.3586f, 1.0f- 0.3458f - 0.3586f);
__CONSTANT__ float3 F11_whitepoint = make_float3(0.3805f, 0.3769f, 1.0f- 0.3805f - 0.3769f);

__CONSTANT__ float3 ACES_D60_whitepoint = make_float3(0.32168f, 0.33767f, 1.0f - 0.32168f - 0.33767f);//https://docs.acescentral.com/tb/white-point#scope
__CONSTANT__ float3 DCI_white_whitepoint = make_float3(0.3140f, 0.3510f, 1.0f - 0.3140f - 0.3510f);



// //------------------------------------------------
// matrix constant

__CONSTANT__ mat3 CONE_RESP_MAT_XYZ_Scaling = make_mat3(
  make_float3(1.0f, 0.0f,  0.0f),
  make_float3(0.0f,  1.0f, 0.0f),
  make_float3(0.0f,  0.0f,  1.0f)
);



// この資料と比べて転置してある。
// https://www.xrite.com/ja-jp/blog/technical-explanation-of-chromatic-adaptation

__CONSTANT__ mat3 CONE_RESP_MAT_HPS = make_mat3(
  make_float3(0.38971f, -0.22981f,  0.0f),
  make_float3(0.68898f,  1.18340f, 0.0f),
  make_float3(-0.07868f,  0.04641f,  1.0f)
);

// ACESで使われているBRADFORD
// https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.ColorSpaces.ctl
// こちらの資料のものとは行ベクトル*行列の計算を前提にしているため転置行列の形になっている。
// https://www.xrite.com/ja-jp/blog/technical-explanation-of-chromatic-adaptation
// https://www.researchgate.net/publication/270511438_The_CIE_1997_Colour_Appearance_Model_CIECAM97s
__CONSTANT__ mat3 CONE_RESP_MAT_BRADFORD = make_mat3(
  make_float3(0.89510f, -0.75020f,  0.03890f),
  make_float3( 0.26640f,  1.71350f, -0.06850f),
  make_float3(-0.16140f,  0.03670f,  1.02960f)
);

// ACESで使われているCAT02
// https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.ColorSpaces.ctl
__CONSTANT__ mat3 CONE_RESP_MAT_CAT02 = make_mat3(
  make_float3( 0.73280f, -0.70360f,  0.00300f),
  make_float3( 0.42960f,  1.69750f,  0.01360f),
  make_float3(-0.16240f,  0.00610f,  0.98340f)
);

// https://santhalakshminarayana.github.io/blog/chromatic-adaptation
__CONSTANT__ mat3 CONE_RESP_MAT_SHARP = make_mat3(
  make_float3( 1.2694f, -0.8364f,  0.0297f),
  make_float3( -0.0988f,  1.8006f,  -0.0315f),
  make_float3( -0.1706f,  0.0357f,  1.0018f)
);

// Resolveと異なる。
// https://santhalakshminarayana.github.io/blog/chromatic-adaptation
__CONSTANT__ mat3 CONE_RESP_MAT_CAT2000 = make_mat3(
  make_float3( 0.7982f, -0.5918,  0.0008f),
  make_float3( 0.3389f,  1.5512f,  0.2390f),
  make_float3( -0.1371f,  0.0406f,  0.9753f)
);



// //------------------------------------------------
// Primary Matrix

// https://github.com/ampas/aces-input-and-colorspaces/blob/main/ADX/CSC.Academy.ADX10_to_ACES.ctl
// CDD(Channel Dependent Density) to CID(Channel Independent Density)
// 行ベクトルが集まっている定義
// CTLの定義がそもそもmult_f_f33しか定義していないので列ベクトルを考えていない
__CONSTANT__ mat3 CDD_TO_CID_mat = make_mat3(
    make_float3(0.75573f, 0.05901f, 0.16134f),
    make_float3(0.22197f, 0.96928f, 0.07406f),
    make_float3(0.02230f, -0.02829f, 0.76460f)
    
);


// https://github.com/ampas/aces-input-and-colorspaces/blob/main/ADX/CSC.Academy.ADX10_to_ACES.ctl
// 行ベクトルが集まっている定義
// CTLの定義がそもそもmult_f_f33しか定義していないので列ベクトルを考えていない
__CONSTANT__ mat3 EXP_TO_ACES_mat = make_mat3(
    make_float3(0.72286f, 0.11923f, 0.01427f),
    make_float3(0.12630f, 0.76418f, 0.08213f),
    make_float3(0.15084f, 0.11659f, 0.90359f)
);




// for mat * vec
// https://ja.wikipedia.org/wiki/YUV
__CONSTANT__ mat3 PAL_SECAM_to_YUV_mat = make_mat3(
    make_float3( 0.299f, 0.587f,  0.114f),
    make_float3( -0.14713f,  -0.28886f,  0.436f),
    make_float3( 0.615f,  -0.51499,  -0.10001f)
);


// for mat * vec
// https://ja.wikipedia.org/wiki/YUV
__CONSTANT__ mat3 BT601_to_YUV_mat = make_mat3(
    make_float3( 0.299f, 0.587f,  0.114f),
    make_float3( -0.167836f,  -0.331264f,  0.5f),
    make_float3( 0.5f,  -0.418688f,  -0.081312f)
);

// for mat * vec
// https://ja.wikipedia.org/wiki/YUV
__CONSTANT__ mat3 BT709_to_YUV_mat = make_mat3(
    make_float3( 0.2126f, 0.7152f,  0.0722f),
    make_float3( -0.114572f,  -0.385428f,  0.5f),
    make_float3( 0.5f,  -0.454153f,  -0.045847f)
    );


// //------------------------------------------------




__DEVICE__ Chromaticities make_chromaticities( float2 A, float2 B, float2 C, float2 D) {
    Chromaticities chromaticities;
    chromaticities.red = A; 
    chromaticities.green = B; 
    chromaticities.blue = C; 
    chromaticities.white = D;
    return chromaticities;
}







// //------------------------------------------------
// colorscinece conversion fucntion



// 下で別バージョンのオーバーロードアリ

__DEVICE__ float interpolate1D( float table[][2], int Size, float p) {
    if( p <= table[0][0] ) return table[0][1];
    if( p >= table[Size - 1][0] ) return table[Size - 1][1];
    for( int i = 0; i < Size - 1; ++i ){
        if( table[i][0] <= p && p < table[i + 1][0] ){
            float s = (p - table[i][0]) / (table[i + 1][0] - table[i][0]);
            return table[i][1] * ( 1.0f - s ) + table[i+1][1] * s;
        }
    }
    return 0.0f;
}

// overload
// https://github.com/aces-aswf/CTL/blob/master/doc/CtlManual.pdf
// Given a set of points, (table[i][0], table[i][1]), with 0 ≤ i ≤ table.size-1 and
// table[i][0] < table[i+1][0], function interpolate1D() first constructs a piecewise linear function, f,
// that interpolates the points. interpolate1D() then returns f(p).
// For table[i][0] ≤ p < table[i+1][1], f(p) is equal to
// table[i][1] * (1-s) + table[i+1][1] * s

// where
// s = (p - table[i][0]) / (table[i+1][0] - table[i][0])

// For p < table[0][0] and p ≥ table[table.size-1][0], f(p) is equal to table[0][1] and
// table[table.size-1][1] respectively.
// If table[i][0] ≥ table[i+1][0] for some i, then f(p) is undefined. 

// https://github.com/baldavenger/ACES_DCTL/blob/master/ACES_ADX_REC709_OFX.dctl

// table is array of float2
// Size is the number of rows in the table
// p is the value to interpolate
// returns the interpolated value
__DEVICE__ float interpolate1D( float table[][2], float p) {

    // これが機能しているのかわからない
    int Size = sizeof(&table);

    // 最小値
    if( p <= table[0][0] ){
        return table[0][1];
    }
    // 最大値
    if( p >= table[Size - 1][0] ){
        return table[Size - 1][1];
    }
    // それ以外のLUTの値
    for( int i = 0; i < Size - 1; ++i ){
        if( table[i][0] <= p && p < table[i + 1][0] ){
            // 線形補完
            float s = (p - table[i][0]) / (table[i + 1][0] - table[i][0]);
            return table[i][1] * ( 1.0f - s ) + table[i+1][1] * s;
        }
    }
    // 例外
    return 0.0f;
}



// // いわゆるMin-Max正規化
// 正規化は英語では”min-max normalization”と呼ばれ、データは最大値が1、最小値が0のデータとなるように行われます。正規化の方法は以下の通りです。
__DEVICE__ float min_max_normalization( float Y, float Ymax, float Ymin) 
{
    return (Y - Ymin) / (Ymax - Ymin);
}

// // いわゆるMin-Max正規化
// __DEVICE__ float linCV_2_Y( float linCV, float Ymax, float Ymin) 
// {
//   return linCV * (Ymax - Ymin) + Ymin;
// }

// https://docs.acescentral.com/clf/specification/#range
__DEVICE__ float range(float in, float minInValue, float minOutValue, float maxInValue, float maxOutValue){

    float scale = (maxOutValue - minOutValue)/(maxInValue - minInValue);
    float out = in * scale + minOutValue - minInValue * scale;
    return out;
}


// // https://technorgb.blogspot.com/2015/08/rgb-xyz.html?m=1
// http://www.enjoy.ne.jp/~k-ichikawa/CIEXYZ_RGBmat.html
// https://trev16.hatenablog.com/entry/2022/09/25/135322
// 資料とは異なり、
//行ベクトル * 行列の式となっているため行列も資料とは転置になっている。
__DEVICE__ mat3 RGBtoXYZ( Chromaticities N) {
    mat3 M = make_mat3(
        make_float3(N.red.x, N.red.y, 1.0f - (N.red.x + N.red.y)),
        make_float3(N.green.x, N.green.y, 1.0f - (N.green.x + N.green.y)), 
        make_float3(N.blue.x, N.blue.y, 1.0f - (N.blue.x + N.blue.y))
    );
    float3 wh = make_float3(N.white.x / N.white.y, 1.0f, (1.0f - (N.white.x + N.white.y)) / N.white.y);
    wh = mult_f3_f33(wh, invert_f33(M));
    mat3 WH = make_mat3(
        make_float3(wh.x, 0.0f, 0.0f), 
        make_float3(0.0f, wh.y, 0.0f), 
        make_float3(0.0f, 0.0f, wh.z)
    );
    M = mult_f33_f33(WH, M);
    return M;
}

__DEVICE__ mat3 XYZtoRGB( Chromaticities N) {
    mat3 M = invert_f33(RGBtoXYZ(N));
    return M;
}

// https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.ColorSpaces.ctl
__DEVICE__ float3 XYZ_to_xyY(float3 XYZ)
{  
    float3 xyY;
    float divisor = (XYZ.x + XYZ.y + XYZ.z);
    if (divisor == 0.0f) {
        divisor = 1e-10;
    }
    xyY.x = XYZ.x / divisor;
    xyY.y = XYZ.y / divisor;  
    xyY.z = XYZ.y;

    return xyY;
}

__DEVICE__ float3 xyY_to_XYZ(float3 xyY)
{
    float3 XYZ;
    XYZ.x = xyY.x * xyY.z / max( xyY.y, 1e-10);
    XYZ.y = xyY.z;  
    XYZ.z = (1.0 - xyY.x - xyY.y) * xyY.z / max( xyY.y, 1e-10);

    return XYZ;
}



// preRGBtopostRGBにおいてXYZ to postRGBのみわかっている場合のpre RGBのChromaticitiesを求める
// EXP_to_ACESでの使用を想定した計算
// EXP_to_XYZを求めるため
__DEVICE__ Chromaticities RGBtoRGB_Matrix_to_preChromaticities(mat3 mat, Chromaticities postRGB_Primary){

    // AP0_to_XYZ
    // AP0_TO_XYZ = RGBtoXYZ(ACES_AP0_Primary)
    mat3 postRGBtoXYZ_mat = RGBtoXYZ(postRGB_Primary);

    // 最終行ベクトルを使う想定なので
    // EXP_to_XYZ
    // NPM Matrix
    // EXP_TO_XYZ = EXP_TO_ACES @ AP0_TO_XYZ
    mat3 preRGB_to_XYZ = mult_f33_f33(mat, postRGBtoXYZ_mat);


    // R_xy = XYZ_to_xy(EXP_TO_XYZ[0, :])
    // G_xy = XYZ_to_xy(EXP_TO_XYZ[1, :])
    // B_xy = XYZ_to_xy(EXP_TO_XYZ[2, :])
    // [1, 0, 0] × NPM = [Xr, Yr, Zr] となり、確かに R=1 入力で R プライマリの XYZ が出ます。
    float3 R_xyY = XYZ_to_xyY(make_float3(preRGB_to_XYZ.r0.x, preRGB_to_XYZ.r0.y, preRGB_to_XYZ.r0.z));
    float3 G_xyY = XYZ_to_xyY(make_float3(preRGB_to_XYZ.r1.x, preRGB_to_XYZ.r1.y, preRGB_to_XYZ.r1.z));
    float3 B_xyY = XYZ_to_xyY(make_float3(preRGB_to_XYZ.r2.x, preRGB_to_XYZ.r2.y, preRGB_to_XYZ.r2.z));
    // 色空間の NPM（Native Primary Matrix）の各列の合計は、その色空間の白色点 XYZ に等しい。
    // WhiteのXYZはR=1 & G=1, B=1のときということなので、
    //NPM == scaling係数がかかった
    // W_XYZ = EXP_TO_XYZ.sum(axis=0)   # ← axis が列ベクトル版と逆
    // ここの理由がNPMを理解しないといけない
    float3 W_XYZ = make_float3(
        preRGB_to_XYZ.r0.x + preRGB_to_XYZ.r1.x + preRGB_to_XYZ.r2.x,
        preRGB_to_XYZ.r0.y + preRGB_to_XYZ.r1.y + preRGB_to_XYZ.r2.y,
        preRGB_to_XYZ.r0.z + preRGB_to_XYZ.r1.z + preRGB_to_XYZ.r2.z
    );
    float3 W_xyY = XYZ_to_xyY(W_XYZ);

    Chromaticities N = make_chromaticities(
        make_float2(R_xyY.x, R_xyY.y),
        make_float2(G_xyY.x, G_xyY.y),
        make_float2(B_xyY.x, B_xyY.y),
        make_float2(W_xyY.x, W_xyY.y)
    );



    return N;
}


// このACESの記法では行ベクトル * 行列なことに注意。
// 行列 * 列ベクトルとは逆順になる。
// https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.ColorSpaces.ctl
// chromatic adaptation
__DEVICE__ mat3 calculate_cat_matrix( 
    float2 src_xy,         // x,y chromaticity of source white
    float2 des_xy,         // x,y chromaticity of destination white
    mat3 coneRespMat = CONE_RESP_MAT_BRADFORD
)
{
  //
  // Calculates and returns a 3x3 Von Kries chromatic adaptation transform 
  // from src_xy to des_xy using the cone response primaries defined 
  // by coneRespMat. By default, coneRespMat is set to CONE_RESP_MAT_BRADFORD. 
  // The default coneRespMat can be overridden at runtime. 
  //
    float3 src_xyY = make_float3(src_xy.x, src_xy.y, 1.0f);
    float3 des_xyY = make_float3(des_xy.x, des_xy.y, 1.0f);

    float3 src_XYZ = xyY_to_XYZ( src_xyY );
    float3 des_XYZ = xyY_to_XYZ( des_xyY );

    float3 src_coneResp = mult_f3_f33( src_XYZ, coneRespMat);
    float3 des_coneResp = mult_f3_f33( des_XYZ, coneRespMat);

    mat3 vkMat = make_mat3(
        make_float3(des_coneResp.x / src_coneResp.x, 0.0f, 0.0f ) ,
        make_float3(0.0f, des_coneResp.y / src_coneResp.y, 0.0f) ,
        make_float3(0.0f, 0.0f, des_coneResp.z / src_coneResp.z)
    );

    mat3 cat_matrix = mult_f33_f33( coneRespMat, mult_f33_f33( vkMat, invert_f33( coneRespMat ) ) );

    return cat_matrix;
}


// https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.ColorSpaces.ctl
__DEVICE__ float3 chromaticAdaptation_f3(float3 XYZ, float2 src_whitepoint, float2 dest_whitepoint, mat3 coneRespMat = CONE_RESP_MAT_BRADFORD){
    float3 appliedXYZ;

    mat3 cat_matrix = calculate_cat_matrix(make_float2(src_whitepoint.x, src_whitepoint.y), make_float2(dest_whitepoint.x, dest_whitepoint.y), coneRespMat);
    appliedXYZ = mult_f3_f33(XYZ, cat_matrix);

    return appliedXYZ;

}

// Judd 1935 UCS
// 均等色度図： Uniform Chromaticity Scale
// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
// https://ja.wikipedia.org/wiki/CIE_1960_%E8%89%B2%E7%A9%BA%E9%96%93
// http://k-ichikawa.blog.enjoy.jp/etc/HP/js/CIEXYZ2/cie2.html
// https://opg.optica.org/josa/abstract.cfm?uri=josa-25-1-24
// https://en.wikipedia.org/wiki/CIE_1960_color_space

__DEVICE__ float3 XYZ_to_Judd1935_UCS_uvY(float3 XYZ){

    float3 xyY = XYZ_to_xyY(XYZ);
    float3 Judd_uvY;
    Judd_uvY.z = xyY.z;
    
    // uvY.x = (0.4661f * x + 0.1593f * y)/(y - 0.15735f * x + 0.2424f);
    // uvY.y = (0.6581f * y)/(y - 0.15735f * x + 0.2424f);

    //Juddが考案したuv
    // 上の式と等価
    Judd_uvY.x = (5.5932f * xyY.x + 1.9116f * xyY.y)/(12.0f * xyY.y - 1.882f * xyY.x + 2.9088f);
    Judd_uvY.y = (7.8972f * xyY.y)/(12.0f * xyY.y - 1.882f * xyY.x + 2.9088f);

    return Judd_uvY;
}

__DEVICE__ float3 Judd1935_UCS_uvY_to_XYZ(float3 Judd_uvY){
    float3 XYZ;
    float3 xyY;

    xyY.z = Judd_uvY.z;

    xyY.x = (2.8714f * Judd_uvY.x - 0.6951f * Judd_uvY.y)/(1.8578f * Judd_uvY.x - 8.8395f * Judd_uvY.y + 5.5213f);
    xyY.y = (2.0337f * Judd_uvY.y)/(1.8578f * Judd_uvY.x -8.8395f * Judd_uvY.y + 5.5213f);
    
    XYZ = xyY_to_XYZ(xyY);
    
    return XYZ;
}

// 1937 Mc Adam
//CIE 1960 UCS, uv デビッド・マクアダム
// https://ja.wikipedia.org/wiki/CIE_1960_%E8%89%B2%E7%A9%BA%E9%96%93
// http://k-ichikawa.blog.enjoy.jp/etc/HP/js/CIEXYZ2/cie2.html

// マゼンタがエラーで黒くなる。->何か対策が必要かも
// これを使っているU*V*W*, L*U*V*も同様の現象が起きてしまう
__DEVICE__ float3 XYZ_to_CIE1960UCS_uvY(float3 XYZ){
    float3 xyY = XYZ_to_xyY(XYZ);

    float3 uvY;
    uvY.z = xyY.z;

    

    //Juddが考案したものをCIE色度委員会で単純化したもの
    uvY.x = (4.0f * xyY.x)/(12.0f * xyY.y -2.0f * xyY.x +3.0f);
    uvY.y = (6.0f * xyY.y)/(12.0f * xyY.y -2.0f * xyY.x +3.0f);

    return uvY;
}

__DEVICE__ float3 CIE1960UCS_uvY_to_XYZ(float3 uvY){
    float3 XYZ;
    float3 xyY;

    xyY.z = uvY.z;

    xyY.x = 3.0f * uvY.x / (2.0f * uvY.x - 8.0f * uvY.y + 4.0f);
    xyY.y = 2.0f * uvY.y / (2.0f * uvY.x - 8.0f * uvY.y + 4.0f);
    
    XYZ = xyY_to_XYZ(xyY);

    return XYZ;
}

// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
// クラメルの公式より逆算
__DEVICE__ float3 BreckenridgeSchaub1939UCS_uvY_to_XYZ(float3 uvY){
    float3 XYZ;
    float3 xyY;
    xyY.z = uvY.z;

    float a11 = -0.74803f;
    float a12 = 2.1543f;
    float a13 = 0.70001f;
    float a21 = 3.19700f;
    float a22 = -1.55045f;
    float a23 = - 0.54884f;
    float a31 = 1.0f;
    float a32 = -7.05336f;
    float a33 = -1.64023f;

    float A = a11 - a31 * uvY.x;
    float B = a12 - a32 * uvY.x;
    float C = a21 - a31 * uvY.y;
    float D = a22 - a32 * uvY.y;
    float E = a33 * uvY.x - a13;
    float F = a33 * uvY.y - a23;

    xyY.x = (E*D - B*F)/(A * D - B * C);
    xyY.y = (A*F - E*C)/(A * D - B * C);

    XYZ = xyY_to_XYZ(xyY);


    return XYZ;
}

__DEVICE__ float3 XYZ_to_BreckenridgeSchaub1939UCS_uvY(float3 XYZ){
    float3 uvY;
    float3 xyY = XYZ_to_xyY(XYZ);

    uvY.z = xyY.z;

    float a11 = -0.74803f;
    float a12 = 2.1543f;
    float a13 = 0.70001f;
    float a21 = 3.19700f;
    float a22 = -1.55045f;
    float a23 = - 0.54884f;
    float a31 = 1.0f;
    float a32 = -7.05336f;
    float a33 = -1.64023f;

    uvY.x = (a11 * xyY.x + a12 * xyY.y + a13)/(a31 * xyY.x + a32 *xyY.y + a33);
    uvY.y = (a21 * xyY.x + a22 * xyY.y + a23)/(a31 * xyY.x + a32 *xyY.y + a33);


    return uvY;
}

// uvではなく、alpha, beta系と呼んでいる
// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 Hunter1941UCS_uvY_to_XYZ(float3 uvY){
   
    

    float3 XYZ;
    float3 xyY;
    xyY.z = uvY.z;

    float a11 = 2.4266f;
    float a12 = -1.3631f;
    float a13 = -0.3214f;
    float a21 = 0.5710f;
    float a22 = 1.2447f;
    float a23 = - 0.5708f;
    float a31 = 1.0f;
    float a32 = 2.2633f;
    float a33 = 1.1054f;

    float A = a11 - a31 * uvY.x;
    float B = a12 - a32 * uvY.x;
    float C = a21 - a31 * uvY.y;
    float D = a22 - a32 * uvY.y;
    float E = a33 * uvY.x - a13;
    float F = a33 * uvY.y - a23;

    xyY.x = (E*D - B*F)/(A * D - B * C);
    xyY.y = (A*F - E*C)/(A * D - B * C);

    XYZ = xyY_to_XYZ(xyY);


    return XYZ;


   
}

// uvではなく、alpha, beta系と呼んでいる
// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 XYZ_to_Hunter1941UCS_uvY(float3 XYZ){
    float3 uvY;
    float3 xyY = XYZ_to_xyY(XYZ);

    uvY.z = xyY.z;

    float a11 = 2.4266f;
    float a12 = -1.3631f;
    float a13 = -0.3214f;
    float a21 = 0.5710f;
    float a22 = 1.2447f;
    float a23 = - 0.5708f;
    float a31 = 1.0f;
    float a32 = 2.2633f;
    float a33 = 1.1054f;

    uvY.x = (a11 * xyY.x + a12 * xyY.y + a13)/(a31 * xyY.x + a32 *xyY.y + a33);
    uvY.y = (a21 * xyY.x + a22 * xyY.y + a23)/(a31 * xyY.x + a32 *xyY.y + a33);


    return uvY;

}


// Hunter1941UCSのalpha,betaを使ってdeltaEを出す。
// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
// https://www.jstage.jst.go.jp/article/jieij1917/40/2/40_2_51/_pdf/-char/ja
__DEVICE__ float NBS_DeltaE(float3 alpha_beta_Y_1, float3 alpha_beta_Y_2){
    float deltaAlpha = alpha_beta_Y_1.x - alpha_beta_Y_2.x;
    float deltaBeta = alpha_beta_Y_1.y - alpha_beta_Y_2.y;
    // Yの平均値の4乗根
    float fourth_root_Y = _powf((alpha_beta_Y_1.z + alpha_beta_Y_2.z) / 2.0f, 1.0f/4.0f);
    float delta_sqaure_root_Y = _powf(alpha_beta_Y_1.z, 1.0f/2.0f) - _powf(alpha_beta_Y_2.z, 1.0f/2.0f);
    // kは 均等明度 スケール とクロマティックネススケールの,そ れぞれの 目盛の関係を示す係数
    // 観測条件によって異なる値を用いる.非常に細い分割線によって2つの試料を分割するときはk=12,細い分割線の場合にはk=10または9,比較的広い幅の分割面によって2つの試料を分割するときはk=4または3を 用 いるとよいといわれている.
    float k = 12.0f;

    // fgは試料の光沢の影響を考慮するたあに入れられた係数であって,fg=Y/(Y+K)で 与えられ,Kの 値は,普通の視感検査室においては2.5の数値を与えるとよい
    float K = 2.5f;
    float deltaE = 221.0f * fourth_root_Y * _powf(_powf(deltaAlpha, 2.0f) + _powf(deltaBeta, 2.0f), 1.0f/2.0f) + _powf(k * delta_sqaure_root_Y, 2.0f);
    deltaE = _powf((deltaE/ (deltaE + K)), 1.0f/2.0f);

    return deltaE;
}


// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 Farnsworth1944UCS_uvY_to_XYZ(float3 uvY){
   
    

    float3 XYZ;
    float3 xyY;
    xyY.z = uvY.z;

    float a11 = 0.66f;
    float a12 = 0.0f;
    float a13 = 0.0f;
    float a21 = 0.0f;
    float a22 = 1.2666f;
    float a23 = 0.0f;
    float a31 = 0.0f;
    float a32 = 1.0f;
    float a33 = 0.2666f;

    float A = a11 - a31 * uvY.x;
    float B = a12 - a32 * uvY.x;
    float C = a21 - a31 * uvY.y;
    float D = a22 - a32 * uvY.y;
    float E = a33 * uvY.x - a13;
    float F = a33 * uvY.y - a23;

    xyY.x = (E*D - B*F)/(A * D - B * C);
    xyY.y = (A*F - E*C)/(A * D - B * C);

    XYZ = xyY_to_XYZ(xyY);


    return XYZ;


   
}

// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 XYZ_to_Farnsworth1944UCS_uvY(float3 XYZ){
    float3 uvY;
    float3 xyY = XYZ_to_xyY(XYZ);

    uvY.z = xyY.z;

    float a11 = 0.66f;
    float a12 = 0.0f;
    float a13 = 0.0f;
    float a21 = 0.0f;
    float a22 = 1.2666f;
    float a23 = 0.0f;
    float a31 = 0.0f;
    float a32 = 1.0f;
    float a33 = 0.2666f;

    uvY.x = (a11 * xyY.x + a12 * xyY.y + a13)/(a31 * xyY.x + a32 *xyY.y + a33);
    uvY.y = (a21 * xyY.x + a22 * xyY.y + a23)/(a31 * xyY.x + a32 *xyY.y + a33);


    return uvY;

}

// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 Neugebauer1949UCS_uvY_to_XYZ(float3 uvY){
   
    

    float3 XYZ;
    float3 xyY;
    xyY.z = uvY.z;

    float a11 = 4.4210f;
    float a12 = -2.5263f;
    float a13 = -0.6316f;
    float a21 = 0.6316f;
    float a22 = 2.2105f;
    float a23 = 0.9473f;
    float a31 = -2.0f;
    float a32 = 12.0f;
    float a33 = 3.0f;

    float A = a11 - a31 * uvY.x;
    float B = a12 - a32 * uvY.x;
    float C = a21 - a31 * uvY.y;
    float D = a22 - a32 * uvY.y;
    float E = a33 * uvY.x - a13;
    float F = a33 * uvY.y - a23;

    xyY.x = (E*D - B*F)/(A * D - B * C);
    xyY.y = (A*F - E*C)/(A * D - B * C);

    XYZ = xyY_to_XYZ(xyY);


    return XYZ;


   
}

// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 XYZ_to_Neugebauer1949UCS_uvY(float3 XYZ){
    float3 uvY;
    float3 xyY = XYZ_to_xyY(XYZ);

    uvY.z = xyY.z;

    float a11 = 4.4210f;
    float a12 = -2.5263f;
    float a13 = -0.6316f;
    float a21 = 0.6316f;
    float a22 = 2.2105f;
    float a23 = 0.9473f;
    float a31 = -2.0f;
    float a32 = 12.0f;
    float a33 = 3.0f;

    uvY.x = (a11 * xyY.x + a12 * xyY.y + a13)/(a31 * xyY.x + a32 *xyY.y + a33);
    uvY.y = (a21 * xyY.x + a22 * xyY.y + a23)/(a31 * xyY.x + a32 *xyY.y + a33);


    return uvY;

}


// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 OSA1953UCS_uvY_to_XYZ(float3 uvY){
   
    

    float3 XYZ;
    float3 xyY;
    xyY.z = uvY.z;

    float a11 = 0.4661f;
    float a12 = 0.1593f;
    float a13 = 0.0f;
    float a21 = 0.0f;
    float a22 = 0.6581f;
    float a23 = 0.0f;
    float a31 = -0.1574f;
    float a32 = 1.0f;
    float a33 = 0.2424f;

    float A = a11 - a31 * uvY.x;
    float B = a12 - a32 * uvY.x;
    float C = a21 - a31 * uvY.y;
    float D = a22 - a32 * uvY.y;
    float E = a33 * uvY.x - a13;
    float F = a33 * uvY.y - a23;

    xyY.x = (E*D - B*F)/(A * D - B * C);
    xyY.y = (A*F - E*C)/(A * D - B * C);

    XYZ = xyY_to_XYZ(xyY);


    return XYZ;


   
}

// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 XYZ_to_OSA1953UCS_uvY(float3 XYZ){
    float3 uvY;
    float3 xyY = XYZ_to_xyY(XYZ);

    uvY.z = xyY.z;

    float a11 = 0.4661f;
    float a12 = 0.1593f;
    float a13 = 0.0f;
    float a21 = 0.0f;
    float a22 = 0.6581f;
    float a23 = 0.0f;
    float a31 = -0.1574f;
    float a32 = 1.0f;
    float a33 = 0.2424f;

    uvY.x = (a11 * xyY.x + a12 * xyY.y + a13)/(a31 * xyY.x + a32 *xyY.y + a33);
    uvY.y = (a21 * xyY.x + a22 * xyY.y + a23)/(a31 * xyY.x + a32 *xyY.y + a33);


    return uvY;

}



// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 SugiyamaFukuda1959UCS_uvY_to_XYZ(float3 uvY){
   
    

    float3 XYZ;
    float3 xyY;
    xyY.z = uvY.z;

    float a11 = 0.23f;
    float a12 = 0.0f;
    float a13 = 0.0f;
    float a21 = 0.0f;
    float a22 = 0.6f;
    float a23 = 0.0f;
    float a31 = -0.038f;
    float a32 = 1.0f;
    float a33 = 0.163f;

    float A = a11 - a31 * uvY.x;
    float B = a12 - a32 * uvY.x;
    float C = a21 - a31 * uvY.y;
    float D = a22 - a32 * uvY.y;
    float E = a33 * uvY.x - a13;
    float F = a33 * uvY.y - a23;

    xyY.x = (E*D - B*F)/(A * D - B * C);
    xyY.y = (A*F - E*C)/(A * D - B * C);

    XYZ = xyY_to_XYZ(xyY);


    return XYZ;


   
}

// https://www.jstage.jst.go.jp/article/itej1954/24/1/24_1_51/_pdf/-char/ja
__DEVICE__ float3 XYZ_to_SugiyamaFukuda1959_uvY(float3 XYZ){
    float3 uvY;
    float3 xyY = XYZ_to_xyY(XYZ);

    uvY.z = xyY.z;

    float a11 = 0.23f;
    float a12 = 0.0f;
    float a13 = 0.0f;
    float a21 = 0.0f;
    float a22 = 0.6f;
    float a23 = 0.0f;
    float a31 = -0.038f;
    float a32 = 1.0f;
    float a33 = 0.163f;

    uvY.x = (a11 * xyY.x + a12 * xyY.y + a13)/(a31 * xyY.x + a32 *xyY.y + a33);
    uvY.y = (a21 * xyY.x + a22 * xyY.y + a23)/(a31 * xyY.x + a32 *xyY.y + a33);


    return uvY;

}

// CIE 1976 UCS 
// u'v' Eastwood
// CIE u'v' 
// これをつかってL*u*v*を作る
// https://www.ccs-inc.co.jp/guide/column/light_color/vol32.html
// https://henatips.com/page/38/
__DEVICE__ float3 XYZ_to_CIE1976UCS_uvY(float3 XYZ){
    float3 xyY = XYZ_to_xyY(XYZ);

    float3 uvY;
    uvY.z = xyY.z;

    

    //Juddが考案したものをCIE色度委員会で単純化したもの
    uvY.x = (4.0f * xyY.x)/(12.0f * xyY.y -2.0f * xyY.x +3.0f);
    uvY.y = (6.0f * xyY.y)/(12.0f * xyY.y -2.0f * xyY.x +3.0f);
    uvY.y = uvY.y * 3.0f/2.0f;

    return uvY;
}

__DEVICE__ float3 CIE1976UCS_uvY_to_XYZ(float3 uvY){
    float3 XYZ;
    float3 xyY;

    uvY.y = uvY.y * 2.0f / 3.0f;

    xyY.z = uvY.z;

    xyY.x = 3.0f * uvY.x / (2.0f * uvY.x - 8.0f * uvY.y + 4.0f);
    xyY.y = 2.0f * uvY.y / (2.0f * uvY.x - 8.0f * uvY.y + 4.0f);
    
    XYZ = xyY_to_XYZ(xyY);

    return XYZ;
}


//CIE 1964 U*V*W*
//CIE1960UCSをuvに使って計算する
// https://henatips.com/page/38/
__DEVICE__ float Wyszecki_lightness_to_luminance_function(float W){
    float Y = _powf(((W + 17.0f)/(25.0f)), 3.0f);
    return Y;
}

__DEVICE__ float3 CIE1964UVW_to_XYZ(float3 UVW, float3 illuminant_xyz){
    float3 XYZ;
    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));

    // 1960UCS uv
    float u = UVW.x / (13.0f * UVW.z) + XYZ_to_CIE1960UCS_uvY(illuminant_XYZ).x;
    float v = UVW.y / (13.0f * UVW.z) + XYZ_to_CIE1960UCS_uvY(illuminant_XYZ).y;

    // float Y = _powf(((UVW.z + 17.0f)/(25.0f)), 3.0f);
    float Y = Wyszecki_lightness_to_luminance_function(UVW.z);

    XYZ = CIE1960UCS_uvY_to_XYZ(make_float3(u,v,Y));
    return XYZ;
}

// https://henatips.com/page/38/
// マンセルの10Vになる
__DEVICE__ float luminance_to_Wyszecki_lightness_function(float Y){
    float W = 25.0f * _powf(Y, 1.0f/3.0f) -17.0f;
    return W;
}

__DEVICE__ float3 XYZ_to_CIE1964UVW(float3 XYZ, float3 illuminant_xyz){
    float3 UVW;
    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));


    // W*
    // UVW.z = 25.0f * _powf(XYZ.y, 1.0f/3.0f) -17.0f;
    UVW.z = luminance_to_Wyszecki_lightness_function(XYZ.y);
    // U*V*
    UVW.x = 13.0f * UVW.z * (XYZ_to_CIE1960UCS_uvY(XYZ).x - XYZ_to_CIE1960UCS_uvY(illuminant_XYZ).x);
    UVW.y = 13.0f * UVW.z * (XYZ_to_CIE1960UCS_uvY(XYZ).y - XYZ_to_CIE1960UCS_uvY(illuminant_XYZ).y);

    return UVW;

}

// l2ノルム
__DEVICE__ float CIE1964UVW_deltaE(float3 UVW1, float3 UVW2){
    float deltaE = _powf(UVW1.x - UVW2.x, 2.0f) + _powf(UVW1.y - UVW2.y, 2.0f) + _powf(UVW1.z - UVW2.z, 2.0f);
    deltaE = _powf(deltaE,1.0f/2.0f);
    return deltaE;

}

// Hunter 1948 L, a, b 色空間
// https://ja.wikipedia.org/wiki/Lab%E8%89%B2%E7%A9%BA%E9%96%93
__DEVICE__ float3 XYZ_to_HunterLab(float3 XYZ, float3 illuminant_xyz){
    float3 Lab;

    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));


    Lab.x = 100.0f * _powf((XYZ.y/illuminant_XYZ.y), 1.0f/2.0f);


    float Ka = 175.0f / 198.04f * (illuminant_XYZ.x + illuminant_XYZ.y);
    Lab.y = Ka * (((XYZ.x/illuminant_XYZ.x) - (XYZ.y/illuminant_XYZ.y))/(_powf(XYZ.y/illuminant_XYZ.y, 1.0f/2.0f)));

    float Kb = 70.0f / 218.11f * (illuminant_XYZ.y + illuminant_XYZ.z);
    Lab.z = Kb * (((XYZ.y/illuminant_XYZ.y) - (XYZ.z/illuminant_XYZ.z))/(_powf(XYZ.y/illuminant_XYZ.y, 1.0f/2.0f)));

    return Lab;
}

__DEVICE__ float3 HunterLab_to_XYZ(float3 Lab, float3 illuminant_xyz){
    float3 XYZ;

    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));


    // Lab.x = 100.0f * _powf((XYZ.y/illuminant_XYZ.y), 1.0f/2.0f);
    XYZ.y = illuminant_XYZ.y * _powf((Lab.x/100.0f), 2.0f);


    float Ka = 175.0f / 198.04f * (illuminant_XYZ.x + illuminant_XYZ.y);
    // Lab.y = Ka * (((XYZ.x/illuminant_XYZ.x) - (XYZ.y/illuminant_XYZ.y))/(_powf(XYZ.y/illuminant_XYZ.y, 1.0f/2.0f)));
    // XYZ.x = (((Lab.y / (Ka * _powf(XYZ.y/illuminant_XYZ.y, 1.0f/2.0f))) + 1.0f) * XYZ.y * illuminant_XYZ.x)/(illuminant_XYZ.y);
    XYZ.x = ((Lab.y/Ka) * _powf((XYZ.y/illuminant_XYZ.y), 1.0f/2.0f) + (XYZ.y/illuminant_XYZ.y)) * illuminant_XYZ.x;

    float Kb = 70.0f / 218.11f * (illuminant_XYZ.y + illuminant_XYZ.z);
    // Lab.z = Kb * (((XYZ.y/illuminant_XYZ.y) - (XYZ.z/illuminant_XYZ.z))/(_powf(XYZ.y/illuminant_XYZ.y, 1.0f/2.0f)));
    XYZ.z = ((XYZ.y / illuminant_XYZ.y) - (Lab.z/Kb) * _powf(XYZ.y/illuminant_XYZ.y, 1.0f/2.0f)) * illuminant_XYZ.z;

    return XYZ;
}


// CIE 1976 LAB
// CIE L*a*b* Colourspace
// https://github.com/colour-science/colour/blob/develop/colour/models/cie_lab.py
// https://ja.wikipedia.org/wiki/Lab%E8%89%B2%E7%A9%BA%E9%96%93
// L* 座標の範囲は0から100である。a* と b* 座標の範囲は変換元の色空間によって異なる。例えば、sRGBから変換した場合、a* 座標の範囲は [-0.86, 0.98]、b* 座標の範囲は [-1.07, 0.94] となる。
 

__DEVICE__ float intermediate_lightness_function_CIE1976(float Y_Yn){
    float result;
    float epsilon = 216.0f/24389.0f;

    // if(Y_Yn > _powf(6.0f/29.0f, 3.0f)){
    if(Y_Yn > epsilon){

        result = _powf(Y_Yn, 1.0f/3.0f);
    }
    else{

        // result = (1.0f/3.0f) * _powf(29.0f/6.0f, 2.0f) * Y_Yn + 4.0f/29.0f;

        // http://www.brucelindbloom.com/index.html?Eqn_XYZ_to_Lab.html
        float k = 24389.0f/27.0f;
        result = (k * Y_Yn + 16.0f)/(116.0f);


    }
    return result;
}

__DEVICE__ float3 XYZ_to_CIE1976LAB(float3 XYZ, float3 illuminant_xyz){

    // XYZ = mult_f_f3(10.0f, XYZ);
    float3 Lab;

    // float3 X_n, Y_n, Z_n = tsplit(xyY_to_XYZ(xy_to_xyY(illuminant_xyz)));
    // Yを1.0とする。-> Resolveの結果とは合わなかった。
    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));

   
    float L = 116.0f * intermediate_lightness_function_CIE1976(XYZ.y / illuminant_XYZ.y) - 16.0f;
    float a = 500.0f * (intermediate_lightness_function_CIE1976(XYZ.x / illuminant_XYZ.x) - intermediate_lightness_function_CIE1976(XYZ.y / illuminant_XYZ.y));
    float b = 200.0f * (intermediate_lightness_function_CIE1976(XYZ.y / illuminant_XYZ.y) - intermediate_lightness_function_CIE1976(XYZ.z / illuminant_XYZ.z));

    Lab = make_float3(L, a, b);

    return Lab;
}

__DEVICE__ float intermediate_luminance_function_CIE1976(float Y_Yn, float Yn = 1.0f){

    float result;
    float sigma = 6.0f/29.0f;

    if(Y_Yn > sigma){
        result =  Yn * _powf(Y_Yn, 3.0f);
    }
    else{
        result = (Y_Yn - 16.0f/116.0f) * (3.0f * _powf(sigma, 2.0f) * Yn);
    }
    return result;
}

__DEVICE__ float3 CIE1976LAB_to_XYZ(float3 Lab, float3 illuminant_xyz){

    float3 XYZ;
    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));

    XYZ.y = intermediate_luminance_function_CIE1976((Lab.x + 16.0f) / 116.0f, illuminant_XYZ.y);
    XYZ.x = intermediate_luminance_function_CIE1976((Lab.x + 16.0f) / 116.0f + Lab.y / 500.0f, illuminant_XYZ.x);
    XYZ.z = intermediate_luminance_function_CIE1976((Lab.x + 16.0f) / 116.0f - Lab.z / 200.0f, illuminant_XYZ.z);


    return XYZ;
}




// https://henatips.com/page/38/
// https://www.ccs-inc.co.jp/guide/column/light_color/vol32.html
__DEVICE__ float3 XYZ_to_CIE1976LUV(float3 XYZ, float3 illuminant_xyz){
    float3 LUV;

    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));

    // 1976UCSを使う
    float3 XYZ_uvY = XYZ_to_CIE1976UCS_uvY(XYZ);
    float3 illuminant_uvY = XYZ_to_CIE1976UCS_uvY(illuminant_XYZ);

    // L*
    // CIE1976L*a*b*のL*と一緒
    LUV.x = 116.0f * intermediate_lightness_function_CIE1976(XYZ.y / illuminant_XYZ.y) - 16.0f;


    LUV.y = 13.0f * LUV.x * (XYZ_uvY.x - illuminant_uvY.x);
    LUV.z = 13.0f * LUV.x * (XYZ_uvY.y - illuminant_uvY.y);

   

    return LUV;

}

__DEVICE__ float3 CIE1976LUV_to_XYZ(float3 LUV, float3 illuminant_xyz){
    float3 XYZ;

    float3 illuminant_XYZ = xyY_to_XYZ(make_float3(illuminant_xyz.x, illuminant_xyz.y, 1.0f));

    float3 illuminant_uvY = XYZ_to_CIE1976UCS_uvY(illuminant_XYZ);

    float u = LUV.y / (13.0f * LUV.x) + illuminant_uvY.x;
    float v = LUV.z / (13.0f * LUV.x) + illuminant_uvY.y;

    // L*toY
    float Y = intermediate_luminance_function_CIE1976((LUV.x + 16.0f) / 116.0f, illuminant_XYZ.y);

    XYZ = CIE1976UCS_uvY_to_XYZ(make_float3(u,v,Y));

    return XYZ;
}


// __DEVICE__ float CIE1976_deltaE(float3 LUV_LAB){
//     float deltaE = _powf(LUV_LAB.x, 2.0f) + _powf(LUV_LAB.y, 2.0f) + _powf(LUV_LAB.z, 2.0f);
//     deltaE = _powf(deltaE,1.0f/2.0f);
//     return deltaE;
// }
// U*V*W*と同じ定義l2ノルム
__DEVICE__ float CIE1976_deltaE(float3 LUV_LAB1, float3 LUV_LAB2){
    float deltaE = _powf(LUV_LAB1.x - LUV_LAB2.x, 2.0f) + _powf(LUV_LAB1.y - LUV_LAB2.y, 2.0f) + _powf(LUV_LAB1.z - LUV_LAB2.z, 2.0f);
    deltaE = _powf(deltaE,1.0f/2.0f);
    return deltaE;
}

__DEVICE__ float CIE1976_deltaL(float3 LUV_LAB1, float3 LUV_LAB2){
    float deltaL = _powf(LUV_LAB1.x - LUV_LAB2.x, 2.0f);
    deltaL = _powf(deltaL, 1.0f/2.0f);
    return deltaL;
}

// Chroma C*
// LABとLUVでどちらでも同じ式
__DEVICE__ float CIE1976_Chroma(float3 LUV_LAB){
    float chroma = _powf(LUV_LAB.y, 2.0f) + _powf(LUV_LAB.z, 2.0f);
    chroma = _powf(chroma,1.0f/2.0f);
    return chroma;

}
__DEVICE__ float CIE1976_deltaC(float3 LUV_LAB1, float3 LUV_LAB2){
    float deltaC = _powf(LUV_LAB1.y - LUV_LAB2.y, 2.0f) + _powf(LUV_LAB1.z - LUV_LAB2.z, 2.0f);
    deltaC = _powf(deltaC, 1.0f/2.0f);
    return deltaC;
}

// 色相角 h 色相角の相関量
// not=h* これは単なる角度なので、均等性はない。
__DEVICE__ float CIE1976_hue(float3 LUV_LAB){
    // arctangentの角度範囲は確認する必要がある。それによって正規化
    float hue = _atan2f(LUV_LAB.z, LUV_LAB.y);
    // radian
    return hue;
}

// H* 均等性で角度を比べたい場合
// https://note.com/yoshicolor/n/n4041a6f6403b
__DEVICE__ float CIE1976_deltaH(float3 LUV_LAB1, float3 LUV_LAB2){
    float deltaH = _powf(CIE1976_deltaE(LUV_LAB1, LUV_LAB2), 2.0f) - _powf(CIE1976_deltaL(LUV_LAB1, LUV_LAB2), 2.0f) - _powf(CIE1976_deltaC(LUV_LAB1, LUV_LAB2), 2.0f);
    deltaH = _powf(deltaH, 1.0f/2.0f);
    return deltaH;
}

// L,C,Hから逆に求める場合
// https://note.com/yoshicolor/n/n4041a6f6403b
__DEVICE__ float CIE1976_deltaE(float deltaL, float deltaC, float deltaH){
    float deltaE = _powf(deltaL, 2.0f) + _powf(deltaC, 2.0f) + _powf(deltaH, 2.0f);
    deltaE = _powf(deltaE, 1.0f/2.0f);
    return deltaE;
}

// https://jp.mathworks.com/help/images/ref/imcolordiff.html
// CIE1994 DeltaE
// CIE94
__DEVICE__ float CIE1994_deltaE(float deltaL, float deltaC, float deltaH){
    float SL = 1.0f;
    // deltaCはこれでいいのか？ C1からとっている文献もある
    float SC = 1.0f + 0.045f * deltaC;
    float SH = 1.0f + 0.015f * deltaC;
    float KL = 1.0f;
    float KC = 1.0f;
    float KH = 1.0f;

    float deltaE94 = _powf(deltaL / (SL * KL), 2.0f) + _powf(deltaC / (SC * KC), 2.0f) + _powf(deltaH / (SH * KH), 2.0f);
    deltaE94 = _powf(deltaE94, 1.0f/2.0f);
    return deltaE94;
}

// https://www.easyrgb.com/en/math.php
__DEVICE__ float3 CIE1976LABorLUV_to_CIE1976LCH(float3 LAB_LUV){
    float3 LCH;
    
    LCH.x = LAB_LUV.x;
    
    float h = CIE1976_hue(LAB_LUV);
    // 0~360に変換する
    if(h > 0.0f){//(0-180)
        LCH.z = rad2deg(h);
    }
    else{//(-180 , 0)
        LCH.z = 360.0f - rad2deg(_fabs(h));
    }
    
    LCH.y = CIE1976_Chroma(LAB_LUV);

    return LCH;
}

// https://www.easyrgb.com/en/math.php
__DEVICE__ float3 CIE1976LCH_to_CIE1976LABorLUV(float3 LCH){
    float3 LAB_LUV;

    LAB_LUV.x = LCH.x;

    LAB_LUV.y = LCH.y * _cosf(deg2rad(LCH.z));
    LAB_LUV.z = LCH.y * _sinf(deg2rad(LCH.z));


    return LAB_LUV;
}




__DEVICE__ float3 PAL_SECAM_to_YUV_f3(float3 pal_secam){
    float3 YUV;

    YUV = mult_f33_f3(PAL_SECAM_to_YUV_mat, pal_secam);

    return YUV;
}

__DEVICE__ float3 BT601_to_YUV_f3(float3 bt601){
    float3 YUV;

    YUV = mult_f33_f3(BT601_to_YUV_mat, bt601);

    return YUV;
}

__DEVICE__ float3 BT709_to_YUV_f3(float3 bt709){
    float3 YUV;

    YUV = mult_f33_f3(BT709_to_YUV_mat, bt709);

    return YUV;
}



__DEVICE__ float full_legal(float x) {
	return (0.85546875f * x + .0625f);
}


__DEVICE__ float legal_full(float x) {
	return (x - (64.0f / 1023.0f)) * (1023.0f / 876.0f);
}




// //------------------------------------------------
// // Chromaticities constant

// CIE XYZ 1931
// https://www.wikiwand.com/de/RGB-Farbraum
__CONSTANT__ Chromaticities CIEXYZ_1931_Primary = make_chromaticities(make_float2(1.0f,0.0f),make_float2(0.0f,1.0f),make_float2(0.0f,0.0f),make_float2(E_whitepoint.x,E_whitepoint.y));

// https://www.wikiwand.com/de/RGB-Farbraum
__CONSTANT__ Chromaticities CIERGB_Primary = make_chromaticities(make_float2(0.734690f,0.265310f), make_float2(0.272958f,0.718062f),make_float2(0.166446f,0.008964f),make_float2(E_whitepoint.x,E_whitepoint.y));

// ACES2065-1
// https://en.wikipedia.org/wiki/Academy_Color_Encoding_System
__CONSTANT__ Chromaticities ACES_AP0_Primary = make_chromaticities(make_float2(0.7347f,0.2653f),make_float2(0.0000f,1.0000f),make_float2(0.0001f,-0.0770f),make_float2(ACES_D60_whitepoint.x,ACES_D60_whitepoint.y));


// https://docs.acescentral.com/specifications/acescct/#color-space
//  SMPTE ST 2065-1にて
// https://en.wikipedia.org/wiki/Academy_Color_Encoding_System
__CONSTANT__ Chromaticities ACES_AP1_Primary = make_chromaticities(make_float2(0.713f,0.293f),make_float2(0.165f,0.830f), make_float2(0.128f,0.044f),make_float2(ACES_D60_whitepoint.x,ACES_D60_whitepoint.y));


// https://www.wikiwand.com/de/RGB-Farbraum
// https://download.tek.com/document/25W_15618_4.pdf
// NTSC (1953)
// [BT.470-6 System M]
__CONSTANT__ Chromaticities NTSC_Primary = make_chromaticities(make_float2(0.670f,0.33f),make_float2(0.210f,0.71f),make_float2(0.14f,0.08f),make_float2(C_whitepoint.x,C_whitepoint.y));

// BT601 625 lineと呼ばれているもの
// https://ja.wikipedia.org/wiki/Rec._601
// https://www.wikiwand.com/de/RGB-Farbraum
// EBU (ITU-R BT.470-6) PAL & (BT 601-5 625ライン PAL/SECAM)
// D65
__CONSTANT__ Chromaticities PAL_Primary = make_chromaticities(make_float2(0.640f,0.33f),make_float2(0.290f,0.60f),make_float2(0.15f,0.06f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


// // http://optical-learning-blog.realop.co.jp/?eid=39
// __CONSTANT__ float PAL_to_YUV[3][3] = {
//     {0.299f, 0.587f, 0.114f},
//     {-0.14713f, -0.28886f, 0.436f},
//     {0.615f, -0.51499f, -0.10001f},
// };

// __CONSTANT__ float YUV_to_PAL[3][3] = {
   
//     {1.0f, 0.0f, 1.13983f},
//     {1.0f, -0.39465f, -0.58060f},
//     {1.0f, 2.03211f, 0.0f},
// };


// BT601 525lineと呼ばれているもの
// https://ja.wikipedia.org/wiki/Rec._601
// Resolveと一致
// https://www.wikiwand.com/de/RGB-Farbraum
// SMPTE-C (P22, ATSC 1979)	(BT601 NTSC 525ライン) NTSC (1987) [SMPTE 170M]
// D65
__CONSTANT__ Chromaticities SMPTE_C_Primary = make_chromaticities(make_float2(0.630f,0.34f),make_float2(0.310f,0.5950f),make_float2(0.155f,0.07f),make_float2(D65_whitepoint.x,D65_whitepoint.y));

// NTSC-J NTSC-J (1987)	
// https://mntone.hateblo.jp/entry/2017/04/01/023417
__CONSTANT__ Chromaticities NTSC_J_Primary = make_chromaticities(make_float2(0.630f,0.34f),make_float2(0.310f,0.5950f),make_float2(0.155f,0.07f),make_float2(D93_whitepoint.x,D93_whitepoint.y));



// https://technorgb.blogspot.com/2015/08/rgb-xyz.html?m=1
// Rx,Ry,Gx,Gy,Bx,By,Wx,Wy = 0.64,0.33,0.30,0.60,0.15,0.06,0.3127,0.3290    #sRGB
__CONSTANT__ Chromaticities BT709_Primary = make_chromaticities(make_float2(0.64f,0.33f),make_float2(0.30f,0.60f),make_float2(0.15f,0.06f),make_float2(D65_whitepoint.x,D65_whitepoint.y));



// Adobe Systems. Adobe RGB (1998) Color Image Encoding. 2005.
// https://www.adobe.com/digitalimag/pdfs/AdobeRGB1998.pdf
// Red x=0.6400, y=0.3300
// Green x=0.2100, y=0.7100
// Blue x=0.1500, y=0.0600
// White x=0.3127, y=0.3290

// https://technorgb.blogspot.com/2015/08/rgb-xyz.html?m=1
__CONSTANT__ Chromaticities AdobeRGB1998_Primary = make_chromaticities(make_float2(0.64f,0.33f),make_float2(0.21f,0.71f),make_float2(0.15f,0.06f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


// https://www.wikiwand.com/de/RGB-Farbraum
__CONSTANT__ Chromaticities AdobeWideGamutRGB_Primary = make_chromaticities(make_float2(0.734690f,0.265310f),make_float2(0.114161f,0.826207f),make_float2(0.156641f,0.017705f),make_float2(D50_whitepoint.x,D50_whitepoint.y));


// European Color Initiative ECI
// https://www.wikiwand.com/de/RGB-Farbraum
__CONSTANT__ Chromaticities ECI_Primary = make_chromaticities(make_float2(0.6699997f,0.3300003f),make_float2(0.2099732f,0.7100362f),make_float2(0.1399915f,0.0800176f),make_float2(D50_whitepoint.x,D50_whitepoint.y));



// ProPhoto-RGB
// https://www.wikiwand.com/de/RGB-Farbraum
__CONSTANT__ Chromaticities ProPhoto_RGB_Primary = make_chromaticities(make_float2(0.7347f,0.2653f),make_float2(0.1596f,0.8404f),make_float2(0.0366f,0.0001f),make_float2(D50_whitepoint.x,D50_whitepoint.y));

// https://ja.wikipedia.org/wiki/Rec._601
// どこから拾ってきた数値？
// __CONSTANT__ Chromaticities BT601_Primary = make_chromaticities(make_float2(0.640f,0.292f),make_float2(0.170f,0.797f),make_float2(0.131f,0.046f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


// BT2020
// https://www.wikiwand.com/de/RGB-Farbraum
// BT2100
// https://www.itu.int/dms_pubrec/itu-r/rec/bt/R-REC-BT.2100-3-202502-I!!PDF-E.pdf
__CONSTANT__ Chromaticities BT2020_Primary = make_chromaticities(make_float2(0.708f,0.292f),make_float2(0.170f,0.797f),make_float2(0.131f,0.046f),make_float2(D65_whitepoint.x,D65_whitepoint.y));

// P3D60
__CONSTANT__ Chromaticities DCI_P3_D60_Primary = make_chromaticities(make_float2(0.68f,0.32f),make_float2(0.265f,0.69f),make_float2(0.15f,0.06f),make_float2(D60_whitepoint.x,D60_whitepoint.y));


// https://technorgb.blogspot.com/2015/08/rgb-xyz.html?m=1
__CONSTANT__ Chromaticities DCI_P3_D65_Primary = make_chromaticities(make_float2(0.68f,0.32f),make_float2(0.265f,0.69f),make_float2(0.15f,0.06f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


//DCI p3 DCI
// https://www.wikiwand.com/de/RGB-Farbraum
__CONSTANT__ Chromaticities DCI_P3_DCI_Primary = make_chromaticities(make_float2(0.68f,0.32f),make_float2(0.265f,0.69f),make_float2(0.15f,0.06f),make_float2(DCI_white_whitepoint.x, DCI_white_whitepoint.y));


__CONSTANT__ Chromaticities AWG3_Primary = make_chromaticities(make_float2(0.6840f,0.3130f),make_float2(0.2210f,0.8480f),make_float2(0.0861f,-0.1020f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


__CONSTANT__ Chromaticities AWG4_Primary = make_chromaticities(make_float2(0.7347f,0.2653f),make_float2(0.1424f,0.8576f),make_float2(0.0991f,-0.0308f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


__CONSTANT__ Chromaticities SGamut_Primary = make_chromaticities(make_float2(0.7300f,0.28000f),make_float2(0.14000f,0.855f),make_float2(0.100f,-0.05f),make_float2(D65_whitepoint.x,D65_whitepoint.y));



// https://www.sony.jp/ls-camera/knowledge/pdf/TechnicalSummary_for_S-Gamut3Cine_S-Gamut3_S-Log3_V1_00.pdf?srsltid=AfmBOoqUpSh-KZei7AhbCVro1p3QYRXc3uVnMeTRwN63f7XaDFBqr7FQ
__CONSTANT__ Chromaticities SGamut3_Primary = make_chromaticities(make_float2(0.7300f,0.28000f),make_float2(0.14000f,0.855f),make_float2(0.100f,-0.05f),make_float2(D65_whitepoint.x,D65_whitepoint.y));

// https://www.sony.jp/ls-camera/knowledge/pdf/TechnicalSummary_for_S-Gamut3Cine_S-Gamut3_S-Log3_V1_00.pdf?srsltid=AfmBOoqUpSh-KZei7AhbCVro1p3QYRXc3uVnMeTRwN63f7XaDFBqr7FQ
__CONSTANT__ Chromaticities SGamut3Cine_Primary = make_chromaticities(make_float2(0.766f,0.275f),make_float2(0.225f,0.80f),make_float2(0.089f,-0.0870f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


// ACESが測った2018のVENICEのGamut実質的にほぼ変わらない
// Note: No official published primaries exist as of this day for the
// Sony VENICE SGamut3 and Sony VENICE SGamut3.Cine colorspaces. The primaries
// have thus been derived from the IDT matrices.
// https://github.com/aces-aswf/aces-input-and-colorspaces/tree/main/archive/sony
__CONSTANT__ Chromaticities SGamut3_VENICE_Primary = make_chromaticities(make_float2(0.740464264304292f,0.279364374750660f),make_float2(0.089241145423286f,0.893809528608105f),make_float2(0.110488236673827f, -0.052579333080476f),make_float2(D65_whitepoint.x,D65_whitepoint.y));

__CONSTANT__ Chromaticities SGamut3Cine_VENICE_Primary = make_chromaticities(make_float2(0.775901871567345f,0.274502392854799f),make_float2(0.188682902773355f,0.828684937020288f),make_float2(0.101337382499301f,-0.089187517306263f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


// Kazuki 調査
__CONSTANT__ Chromaticities RED_DragonColor_Primary = make_chromaticities(make_float2(0.7585828906f,0.3304355769f),make_float2(0.2949944232f, 0.7079883057f),make_float2(0.08594844261f,-0.04587140666f),make_float2(D65_whitepoint.x,D65_whitepoint.y));
__CONSTANT__ Chromaticities RED_DragonColor2_Primary = make_chromaticities(make_float2(0.7586815468f,0.3303399948f),make_float2(0.2949401246f, 0.7080368375f),make_float2(0.1441893881f,0.05034055771f),make_float2(D65_whitepoint.x,D65_whitepoint.y));
__CONSTANT__ Chromaticities RED_Color2_Primary = make_chromaticities(make_float2(0.8972869378f, 0.3309376934f),make_float2(0.2960585237f,0.6846026424f),make_float2(0.09981515712f,-0.02301920486f),make_float2(D65_whitepoint.x,D65_whitepoint.y));
__CONSTANT__ Chromaticities RED_Color3_Primary = make_chromaticities(make_float2(0.7025863331f,0.3301895082f),make_float2(0.2958288373f,0.6897012259f),make_float2(0.111150093f,-0.004340589406f),make_float2(D65_whitepoint.x,D65_whitepoint.y));
__CONSTANT__ Chromaticities RED_Color4_Primary = make_chromaticities(make_float2(0.7026693656f,0.3300967803f),make_float2(0.2957072444f, 0.6898307351f),make_float2(0.1444638014f, 0.05083026441f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


__CONSTANT__ Chromaticities RED_WideGamutRGB_Primary = make_chromaticities(make_float2(0.780308f,0.304253f),make_float2(0.121595f,1.493994f),make_float2(0.095612f,-0.02),make_float2(D65_whitepoint.x,D65_whitepoint.y));

// https://dl.djicdn.com/downloads/zenmuse+x7/20171010/D-Log_D-Gamut_Whitepaper.pdf
__CONSTANT__ Chromaticities DJI_DGamut_Primary = make_chromaticities(make_float2(0.71,0.31),make_float2(0.21,0.88),make_float2(0.09,-0.08),make_float2(D65_whitepoint.x,D65_whitepoint.y));
// どっから引っ張ってきた数字?
// __CONSTANT__ Chromaticities DJI_DGamut_Primary = make_chromaticities(make_float2(0.780308f,0.304253f),make_float2(0.121595f,1.493994f),make_float2(0.095612f,-0.084589f),make_float2(D65_whitepoint.x,D65_whitepoint.y));


// Rec2020と一緒の定義
// https://dl.fujifilm-x.com/support/lut/F-Log_DataSheet_E_Ver.1.0.pdf
// https://dl.fujifilm-x.com/support/lut/F-Log2_DataSheet_J_Ver.1.0.pdf?_ga=2.26727349.947485877.1719817742-1578171485.1719817742
__CONSTANT__ Chromaticities Fujifilm_FLog_Gamut_Primary = make_chromaticities(make_float2(0.70800f, 0.29200f), make_float2(0.17000f, 0.79700f), make_float2(0.13100f, 0.04600f), make_float2(D65_whitepoint.x,D65_whitepoint.y));


// https://dl.fujifilm-x.com/support/lut/F-Log2C_DataSheet_J_Ver.1.0.pdf?_ga=2.180910183.1999159741.1732685574-501139770.1732685574
__CONSTANT__ Chromaticities Fujifilm_FGamutC_Primary = make_chromaticities(make_float2(0.73470f, 0.26530f),make_float2(0.02630f, 0.97370f),make_float2(0.11730f, -0.02240f), make_float2(D65_whitepoint.x,D65_whitepoint.y));


__CONSTANT__ Chromaticities DaVinci_WideGamut_Primary = make_chromaticities(make_float2(0.8000f,0.3130f),make_float2(0.1682f,0.9877f),make_float2(0.0790f,-0.1155f), make_float2(D65_whitepoint.x,D65_whitepoint.y));


// https://pro-av.panasonic.net/en/cinema_camera_varicam_eva/support/pdf/VARICAM_V-Log_V-Gamut.pdf
__CONSTANT__ Chromaticities Panasonic_VGamut_Primary = make_chromaticities(make_float2(0.730f,0.280f),make_float2(0.165f,0.840f),make_float2(0.1f,-0.03f), make_float2(D65_whitepoint.x,D65_whitepoint.y));

// https://download.developer.apple.com/Developer_Tools/Apple_Log_2/Apple_Log_2_White_Paper.pdf
__CONSTANT__ Chromaticities Apple_WideGamut_Primary = make_chromaticities(make_float2(0.725f,0.301f),make_float2(0.221f,0.8140f),make_float2(0.068f,-0.076f), make_float2(D65_whitepoint.x,D65_whitepoint.y));


// https://antlerpost.com/colour-spaces/FilmLight.html
__CONSTANT__ Chromaticities EGamut_Primary = make_chromaticities(make_float2(0.8f,0.3177f),make_float2(0.18f,0.9f),make_float2(0.065f,-0.0805f), make_float2(D65_whitepoint.x,D65_whitepoint.y));

// Kazuki 調査
__CONSTANT__ Chromaticities EGamut2_Primary = make_chromaticities(make_float2(0.83f,0.31f),make_float2(0.15f,0.95f),make_float2(0.065f,-0.0805f), make_float2(D65_whitepoint.x,D65_whitepoint.y));


// //------------------------------------------------
// // OETF, EOTF



__DEVICE__ float Acescc_to_Lin(float aces_cc){
    float a = 9.72f;
    float b = 17.52f;
    float c = 65504.0f;

    float compare_a = (a - 15.0f)/(b); 
    float compare_b = (_log2f(c) + a)/(b);

    float lin;

    if(aces_cc <= compare_a){
        lin = (_powf(2.0f, aces_cc * b - a) - _powf(2.0f, -16.0f)) * 2.0f;
    }
    else if(compare_a < aces_cc < compare_b){
        lin = _powf(2.0f, aces_cc * b - a);

    }
    else{
        lin = c;
    }

    return lin;
    
}

__DEVICE__ float3 Acescc_to_Lin_f3(float3 acescc){
    float3 lin;

    lin.x = Acescc_to_Lin(acescc.x);
    lin.y = Acescc_to_Lin(acescc.y);
    lin.z = Acescc_to_Lin(acescc.z);

    return lin;
}

// https://my.smpte.org/s/product-details?id=a1BVR0000007NdE
// https://docs.acescentral.com/specifications/acescc/#color-space
__DEVICE__ float Lin_to_Acescc(float lin){

    float acescc;

    // float a = 9.72f;
    float b = 17.52f;
    // float c = 65504.0f;

    // float compare_a = (a -15.0f)/(b); 
    // float compare_b = (_log2f(c) + a)/(b);

    if(lin <= 0.0f){
        acescc = (_log2f(_powf(2.0f, -16.0f)) + 9.72f)/(b);
    }
    else if(lin < _powf(2.0f, -15.0f)){
        acescc = (_log2f(_powf(2.0f, -16.0f) + lin * 0.5f) + 9.72f)/(b);

    }
    else{
        acescc = (_log2f(lin) + 9.72f)/(b);
    }

    return acescc;
    
}

__DEVICE__ float3 Lin_to_Acescc_f3(float3 lin){
    float3 acescc;

    acescc.x = Lin_to_Acescc(lin.x);
    acescc.y = Lin_to_Acescc(lin.y);
    acescc.z = Lin_to_Acescc(lin.z);
    return acescc;
}

            




// https://docs.acescentral.com/specifications/acescct/#acescct
__DEVICE__ float Acescct_to_Lin(float aces_cct){


    float lin;

    float compare_a = 0.155251141552511f;
    float compare_b = (_log2f(65504.0f) + 9.72f) / (17.52f);
    float a = 10.5402377416545f;
    float b = 0.0729055341958355f;

    if(aces_cct <= compare_a){
        lin = (aces_cct - b) / (a);
    }
    else if(compare_a < aces_cct < compare_b){
        lin = _powf(2.0f , aces_cct * 17.52f - 9.72f);
    }
    else{
        lin = 65504.0f;
    }



    // float X_BRK = 0.0078125f;
    // float Y_BRK = 0.155251141552511f;
    // float A = 10.5402377416545f;
    // float B = 0.0729055341958355f;

    // if (aces_cct > Y_BRK){
    //     lin = _powf(2.0f, aces_cct * 17.52f - 9.72f);
    // }
    // else{
    //     lin = (aces_cct - B) / A;
    // }


    return lin;
 
}

__DEVICE__ float3 Acescct_to_Lin_f3(float3 aces_cct){
    float3 lin;

    lin.x = Acescct_to_Lin(aces_cct.x);
    lin.y = Acescct_to_Lin(aces_cct.y);
    lin.z = Acescct_to_Lin(aces_cct.z);
    return lin;
}

// https://docs.acescentral.com/specifications/acescct/#color-space
__DEVICE__ float Lin_to_Acescct(float lin){

    float acescct;
        
    float a = 10.5402377416545f;
    float b = 0.0729055341958355f;
    

    float compare_a = 0.0078125f;

    if(lin <= compare_a){
        acescct = a * lin + b;
    }
    else{
        acescct= (_log2f(lin) + 9.72f)/(17.52f);
    }

    return acescct;
   
}


__DEVICE__ float3 Lin_to_Acescct_f3(float3 lin){
    float3 acescct;
    acescct.x = Lin_to_Acescct(lin.x);
    acescct.y = Lin_to_Acescct(lin.y);
    acescct.z = Lin_to_Acescct(lin.z);
    return acescct;
}





// https://github.com/ampas/aces-input-and-colorspaces/blob/main/ADX/CSC.Academy.ADX10_to_ACES.ctl
__DEVICE__ float3 ADX10_to_Lin_f3(float3 adx10){
    // float3 lin;

    int LUT_SIZE = 11;
    // ここの配列のsizeは変数だとerrorになった。
    float LUT_1D[11][2] = {
        {-0.190000000000000f, -6.000000000000000f},
        {0.010000000000000f, -2.721718645000000f},
        {0.028000000000000f, -2.521718645000000f},
        {0.054000000000000f, -2.321718645000000f},
        {0.095000000000000f, -2.121718645000000f},
        {0.145000000000000f, -1.921718645000000f},
        {0.220000000000000f, -1.721718645000000f},
        {0.300000000000000f, -1.521718645000000f},
        {0.400000000000000f, -1.321718645000000f},
        {0.500000000000000f, -1.121718645000000f},
        {0.600000000000000f, -0.926545676714876f}
    };

    const float REF_PT = (7120.0f - 1520.0f) / 8000.0f * (100.0f / 55.0f) - _log10f(0.18f);


    // Prepare input values based on application bit depth handling
    // 0-1 to 0-1023の10bitに変更
    float3 adx_10bit;
    adx_10bit.x = 1023.0f * adx10.x;
    adx_10bit.y = 1023.0f * adx10.y;
    adx_10bit.z = 1023.0f * adx10.z;



    // Convert ADX10 values to Channel Dependent Density values
    //Dmin = 95.0f //Minimum Density
    //Dmax = 550.0f // Maxmimum Density
    float3 cdd;
    cdd.x = (adx_10bit.x - 95.0f) / 500.0f;
    cdd.y = (adx_10bit.y - 95.0f) / 500.0f;
    cdd.z = (adx_10bit.z - 95.0f) / 500.0f;


    // cross talkしているチャンネルを独立に治すための行列
    // Convert Channel Dependent Density values into Channel Independent Density values
    float3 cid = mult_f3_f33(cdd, CDD_TO_CID_mat);
    // float3 cid = cdd;

    // Convert Channel Independent Density values to Relative Log Exposure values
    // CID ≤ 0.6: 1D LUTで補間（フィルムのトーカーブをモデル化）
    float3 logE;
    if (cid.x <= 0.6f){
        logE.x = interpolate1D(LUT_1D, LUT_SIZE, cid.x);
    }
    if (cid.y <= 0.6f){
        logE.y = interpolate1D(LUT_1D, LUT_SIZE, cid.y);
    }
    if (cid.z <= 0.6f){
        logE.z = interpolate1D(LUT_1D, LUT_SIZE, cid.z);
    }

    // CID > 0.6: 線形外挿
    if (cid.x > 0.6f){
        logE.x = (100.0f / 55.0f) * cid.x - REF_PT;
    }
    if (cid.y > 0.6f){
        logE.y = (100.0f / 55.0f) * cid.y - REF_PT;
    }
    if (cid.z > 0.6f){
        logE.z = (100.0f / 55.0f) * cid.z - REF_PT;
    }

    float3 exp;
    exp.x = _powf(10.0f, logE.x);
    exp.y = _powf(10.0f, logE.y);
    exp.z = _powf(10.0f, logE.z);
    // exp = logE;

    return exp;
    // return lin;
}


__DEVICE__ float3 Lin_to_ADX10_f3(float3 lin){
    
    int LUT_SIZE = 11;
    // ここの配列のsizeは変数だとerrorになった。
    float LUT_1D[11][2] = {
        {-6.000000000000000f, -0.190000000000000f},
        {-2.721718645000000f, 0.010000000000000f},
        {-2.521718645000000f, 0.028000000000000f},
        {-2.321718645000000f, 0.054000000000000f},
        {-2.121718645000000f, 0.095000000000000f},
        {-1.921718645000000f, 0.145000000000000f},
        {-1.721718645000000f, 0.220000000000000f},
        {-1.521718645000000f, 0.300000000000000f},
        {-1.321718645000000f, 0.400000000000000f},
        {-1.121718645000000f, 0.500000000000000f},
        {-0.926545676714876f, 0.600000000000000f}
    };

    const float REF_PT = (7120.0f - 1520.0f) / 8000.0f * (100.0f / 55.0f) - _log10f(0.18f);

    
    // 暗部の保護
    //結果これがResolveでのACES Trasformと同じ実装になった。
    // 問題点は_log10f()に0の値が入った場合定義できないので、結果がぶれておかしくなる。x < 0の時全て定義できない
    // ResolveのACES Transformの行ってこいのADX10は結果が一致しない。
    // 対数関数のせい
    const float MIN_LIN = 1e-10f;
    float3 lin_safe;
    lin_safe.x = _fmaxf(lin.x, MIN_LIN);
    lin_safe.y = _fmaxf(lin.y, MIN_LIN);
    lin_safe.z = _fmaxf(lin.z, MIN_LIN);
    
    float3 logE;
    logE.x = _log10f(lin_safe.x);
    logE.y = _log10f(lin_safe.y);
    logE.z = _log10f(lin_safe.z);

    // logE.x = _log10f(lin.x);
    // logE.y = _log10f(lin.y);
    // logE.z = _log10f(lin.z);
    // logE = lin;

    float3 cid;
    if (logE.x <= -0.926545676714876f){
        cid.x = interpolate1D(LUT_1D, LUT_SIZE, logE.x);
    }
    if (logE.y <= -0.926545676714876f){
        cid.y = interpolate1D(LUT_1D, LUT_SIZE, logE.y);
    }
    if (logE.z <= -0.926545676714876f){
        cid.z = interpolate1D(LUT_1D, LUT_SIZE, logE.z);
    }

    // CID > 0.6: 線形外挿
    if(logE.x > -0.926545676714876f){
        cid.x = (REF_PT + logE.x) * (55.0f / 100.0f);
    }
    if(logE.y > -0.926545676714876f){
        cid.y = (REF_PT + logE.y) * (55.0f / 100.0f);
    }
    if(logE.z > -0.926545676714876f){
        cid.z = (REF_PT + logE.z) * (55.0f / 100.0f);
    }

    float3 cdd = mult_f3_f33(cid, invert_f33(CDD_TO_CID_mat));
    // float3 cdd = cid;

    float3 adx_10bit;
    adx_10bit.x = cdd.x * 500.0f + 95.0f;
    adx_10bit.y = cdd.y * 500.0f + 95.0f;
    adx_10bit.z = cdd.z * 500.0f + 95.0f;

    float3 adx10;
    adx10.x = adx_10bit.x / 1023.0f;
    adx10.y = adx_10bit.y / 1023.0f;
    adx10.z = adx_10bit.z / 1023.0f;

    return adx10;


}


// https://github.com/aces-aswf/aces-input-and-colorspaces/blob/main/ADX/CSC.Academy.ADX16_to_ACES.ctl
__DEVICE__ float3 ADX16_to_Lin_f3(float3 adx16){

    // float3 lin;

    int LUT_SIZE = 11;
    // ここの配列のsizeは変数だとerrorになった。
    float LUT_1D[11][2] = {
        {-0.190000000000000f, -6.000000000000000f},
        {0.010000000000000f, -2.721718645000000f},
        {0.028000000000000f, -2.521718645000000f},
        {0.054000000000000f, -2.321718645000000f},
        {0.095000000000000f, -2.121718645000000f},
        {0.145000000000000f, -1.921718645000000f},
        {0.220000000000000f, -1.721718645000000f},
        {0.300000000000000f, -1.521718645000000f},
        {0.400000000000000f, -1.321718645000000f},
        {0.500000000000000f, -1.121718645000000f},
        {0.600000000000000f, -0.926545676714876f}
        
    };

    const float REF_PT = (7120.0f - 1520.0f) / 8000.0f * (100.0f / 55.0f) - _log10f(0.18f);


    // Prepare input values based on application bit depth handling
    // 0-1 to 0-65535の16bitに変更
    float3 adx_16bit;

    adx_16bit.x = 65535.0f * adx16.x;
    adx_16bit.y = 65535.0f * adx16.y;
    adx_16bit.z = 65535.0f * adx16.z;

    // Convert ADX16 values to Channel Dependent Density values
    // ADX10と比べて、バランスが変わっている
    // 同じ比率ではない。
    float3 cdd;
    cdd.x = (adx_16bit.x - 1520.0f) / 8000.0f;
    cdd.y = (adx_16bit.y - 1520.0f) / 8000.0f;
    cdd.z = (adx_16bit.z - 1520.0f) / 8000.0f;


    // cross talkしているチャンネルを独立に治すための行列
    // Convert Channel Dependent Density values into Channel Independent Density values
    float3 cid = mult_f3_f33(cdd, CDD_TO_CID_mat);
    // float3 cid = cdd;

    // Convert Channel Independent Density values to Relative Log Exposure values
    // CID ≤ 0.6: 1D LUTで補間（フィルムのトーカーブをモデル化）
    float3 logE;
    if (cid.x <= 0.6f){
        logE.x = interpolate1D(LUT_1D, LUT_SIZE, cid.x);
    }
    if (cid.y <= 0.6f){
        logE.y = interpolate1D(LUT_1D, LUT_SIZE, cid.y);
    }
    if (cid.z <= 0.6f){
        logE.z = interpolate1D(LUT_1D, LUT_SIZE, cid.z);
    }

    // CID > 0.6: 線形外挿
    if (cid.x > 0.6f){
        logE.x = (100.0f / 55.0f) * cid.x - REF_PT;
    }
    if (cid.y > 0.6f){
        logE.y = (100.0f / 55.0f) * cid.y - REF_PT;
    }
    if (cid.z > 0.6f){
        logE.z = (100.0f / 55.0f) * cid.z - REF_PT;
    }

    float3 exp;
    exp.x = _powf(10.0f, logE.x);
    exp.y = _powf(10.0f, logE.y);
    exp.z = _powf(10.0f, logE.z);
    // exp = logE;

    // exp が極端に小さい場合は 0 にスナップ（オプション）
    // const float MIN_LIN = 1e-10f;
    // if (exp.x < MIN_LIN) exp.x = 0.0f;
    // if (exp.y < MIN_LIN) exp.y = 0.0f;
    // if (exp.z < MIN_LIN) exp.z = 0.0f;

    return exp;
    // return lin;
}


__DEVICE__ float3 Lin_to_ADX16_f3(float3 lin){
    
    int LUT_SIZE = 11;
    // ここの配列のsizeは変数だとerrorになった。
    float LUT_1D[11][2] = {
        {-6.000000000000000f, -0.190000000000000f},
        {-2.721718645000000f, 0.010000000000000f},
        {-2.521718645000000f, 0.028000000000000f},
        {-2.321718645000000f, 0.054000000000000f},
        {-2.121718645000000f, 0.095000000000000f},
        {-1.921718645000000f, 0.145000000000000f},
        {-1.721718645000000f, 0.220000000000000f},
        {-1.521718645000000f, 0.300000000000000f},
        {-1.321718645000000f, 0.400000000000000f},
        {-1.121718645000000f, 0.500000000000000f},
        {-0.926545676714876f, 0.600000000000000f}
    };

    const float REF_PT = (7120.0f - 1520.0f) / 8000.0f * (100.0f / 55.0f) - _log10f(0.18f);

    
    // 暗部の保護
    //結果これがResolveでのACES Trasformと同じ実装になった。
    // 問題点は_log10f()に0の値が入った場合定義できないので、結果がぶれておかしくなる。x < 0の時全て定義できない
    // ResolveのACES Transformの行ってこいのADX10は結果が一致しない。
    // 対数関数のせい
    const float MIN_LIN = 1e-10f;
    float3 lin_safe;
    lin_safe.x = _fmaxf(lin.x, MIN_LIN);
    lin_safe.y = _fmaxf(lin.y, MIN_LIN);
    lin_safe.z = _fmaxf(lin.z, MIN_LIN);
    
    float3 logE;
    logE.x = _log10f(lin_safe.x);
    logE.y = _log10f(lin_safe.y);
    logE.z = _log10f(lin_safe.z);

    // logE.x = _log10f(lin.x);
    // logE.y = _log10f(lin.y);
    // logE.z = _log10f(lin.z);
    // logE = lin;

    float3 cid;
    if (logE.x <= -0.926545676714876f){
        cid.x = interpolate1D(LUT_1D, LUT_SIZE, logE.x);
    }
    if (logE.y <= -0.926545676714876f){
        cid.y = interpolate1D(LUT_1D, LUT_SIZE, logE.y);
    }
    if (logE.z <= -0.926545676714876f){
        cid.z = interpolate1D(LUT_1D, LUT_SIZE, logE.z);
    }

    // CID > 0.6: 線形外挿
    if(logE.x > -0.926545676714876f){
        cid.x = (REF_PT + logE.x) * (55.0f / 100.0f);
    }
    if(logE.y > -0.926545676714876f){
        cid.y = (REF_PT + logE.y) * (55.0f / 100.0f);
    }
    if(logE.z > -0.926545676714876f){
        cid.z = (REF_PT + logE.z) * (55.0f / 100.0f);
    }

    float3 cdd = mult_f3_f33(cid, invert_f33(CDD_TO_CID_mat));
    // float3 cdd = cid;

    float3 adx_16bit;
    adx_16bit.x = cdd.x * 8000.0f + 1520.0f;
    adx_16bit.y = cdd.y * 8000.0f + 1520.0f;
    adx_16bit.z = cdd.z * 8000.0f + 1520.0f;

    float3 adx16;
    adx16.x = adx_16bit.x / 65535.0f;
    adx16.y = adx_16bit.y / 65535.0f;
    adx16.z = adx_16bit.z / 65535.0f;

    return adx16;

}


// https://www.scribd.com/document/695704838/Apple-Log-Profile-White-Paper
__DEVICE__ float AppleLog_to_Lin(float applelog){
    float lin;

    
    float Rzero = -0.05641088f;
    float Rt = 0.01f;
    float c = 47.28711236f;
    float beta = 0.00964052f;
    float gamma =  0.08550479f;
    float sigma = 0.69336945f;


    float Pt = c * _powf(Rt - Rzero, 2.0f);

    if(applelog >= Pt){
        lin = _powf(2.0f, (applelog - sigma)/ gamma) - beta;
        // lin = _exp2f((applelog - sigma)/ gamma) - beta;

    }
    else if(0.0f < applelog){
        lin = _sqrtf(applelog / c) + Rzero;
    }
    else if(applelog < 0.0f){
        lin = Rzero;
    }
    else{
        lin = Rzero;
    }


    return lin;
}

__DEVICE__ float3 AppleLog_to_Lin_f3(float3 applelog){
    float3 lin;
    lin.x = AppleLog_to_Lin(applelog.x);
    lin.y = AppleLog_to_Lin(applelog.y);
    lin.z = AppleLog_to_Lin(applelog.z);
    return lin;
}




__DEVICE__ float Lin_to_AppleLog(float lin){
    float applelog;
    
   float Rzero = -0.05641088f;
    float Rt = 0.01f;
    float c = 47.28711236f;
    float beta = 0.00964052f;
    float gamma =  0.08550479f;
    float sigma = 0.69336945f;


    if(lin >= Rt){
        applelog = gamma * _log2f(lin + beta) + sigma;
    }
    else if(Rzero < lin){
        applelog =  c * _powf(lin - Rzero, 2.0f);
    }
    else if(lin < Rzero){
        applelog = 0.0f;
    }
    else {
        applelog = 0.0f;
    }
    
    return applelog;

}

__DEVICE__ float3 Lin_to_AppleLog_f3(float3 lin){
    float3 applelog;
    applelog.x = Lin_to_AppleLog(lin.x);
    applelog.y = Lin_to_AppleLog(lin.y);
    applelog.z = Lin_to_AppleLog(lin.z);
    return applelog;
}



// https://download.developer.apple.com/Developer_Tools/Apple_Log_2/Apple_Log_2_White_Paper.pdf
__DEVICE__ float AppleLog2_to_Lin(float applelog2){
    float lin;

    float R0 = -0.05641088f;
    float Rt = 0.01f;
    float c = 47.28711236f;
    float beta = 0.00964052f;
    float gamma = 0.08550479f;
    float sigma = 0.69336945f;

    float Pt = c * _powf((Rt - R0), 2.0f);
    if(applelog2 >= Pt){
       lin = _powf(2.0f, (applelog2 - sigma)/(gamma)) - beta;
    }
    else if(0.0f <= applelog2){
        lin = _sqrtf((applelog2)/(c)) + R0;
    }
    else{
        lin = R0;
    }

    return lin;
}

__DEVICE__ float3 AppleLog2_to_Lin_f3(float3 applelog2){
    float3 lin;
    lin.x = AppleLog2_to_Lin(applelog2.x);
    lin.y = AppleLog2_to_Lin(applelog2.y);
    lin.z = AppleLog2_to_Lin(applelog2.z);
    return lin;
}

__DEVICE__ float Lin_to_AppleLog2(float lin){
    float applelog2;

    float R0 = -0.05641088f;
    float Rt = 0.01f;
    float c = 47.28711236f;
    float beta = 0.00964052f;
    float gamma = 0.08550479f;
    float sigma = 0.69336945f;

    // float Pt = c * _powf((Rt - R0), 2.0f);

    if(lin >= Rt){
        applelog2 = gamma * _log2f(lin + beta) + sigma;
    }
    else if(R0 <= lin){
        applelog2 = c * _powf(lin - R0, 2.0f);
    }
    else{
        applelog2 = 0.0f;
    }

    return applelog2;
}

__DEVICE__ float3 Lin_to_AppleLog2_f3(float3 lin){
    float3 applelog2;
    applelog2.x = Lin_to_AppleLog2(lin.x);
    applelog2.y = Lin_to_AppleLog2(lin.y);
    applelog2.z = Lin_to_AppleLog2(lin.z);
    return applelog2;
}


// EI800の場合
// https://www.arri.com/resource/blob/31918/66f56e6abb6e5b6553929edf9aa7483e/2017-03-alexa-logc-curve-in-vfx-data.pdf
__DEVICE__ float LogC3_to_Lin(float logc3){
    // exposure value to logc3
    float cut = 0.010591f;
    float a = 5.555556f;
    float b = 0.052272f;
    float c = 0.247190;
    float d = 0.385537f;
    float e = 5.367655f;
    float f = 0.092809f;

    float lin;

    if((logc3 > e * cut + f)){
        lin =   (_powf(10.0f, (logc3 - d) / c) - b) / a;
    }
    else{
        lin = (logc3 - f) / e;
    }

    return lin;
}

__DEVICE__ float3 LogC3_to_Lin_f3(float3 logc3){
    float3 lin;
    lin.x = LogC3_to_Lin(logc3.x);
    lin.y = LogC3_to_Lin(logc3.y);
    lin.z = LogC3_to_Lin(logc3.z);
    return lin;
}



__DEVICE__ float Lin_to_LogC3(float lin){

    float logc3;

     // exposure value to logc3
    float cut = 0.010591f;
    float a = 5.555556f;
    float b = 0.052272f;
    float c = 0.247190;
    float d = 0.385537f;
    float e = 5.367655f;
    float f = 0.092809f;

    //sensor value to logC3
    // float cut = 0.004201f;
    // float a = 200.06f;
    // float b = -0.729169f;
    // float c = 0.2471900f;
    // float d = 0.385537f;
    // float e = 193.235573f;
    // float f = -0.662201f;

    if(lin > cut){
        logc3 =  c * _log10f(a * lin + b) + d;
    }
    else{
        logc3 = e * lin + f;
    }

    return logc3;
    
}


__DEVICE__ float3 Lin_to_LogC3_f3(float3 lin){
    float3 logc3;
    logc3.x = Lin_to_LogC3(lin.x);
    logc3.y = Lin_to_LogC3(lin.y);
    logc3.z = Lin_to_LogC3(lin.z);
    return logc3;
}





// normalizedLogC4ToRelativeSceneLinear
// https://www.arri.com/resource/blob/278790/dc29f7399c1dc9553d329e27f1409a89/2022-05-arri-logc4-specification-data.pdf
__DEVICE__ float LogC4_to_Lin(float logc4){
    float a = (_powf(2.0f,18.0f)-16.0f) / 117.45f;
    float b = (1023.0f-95.0f)/(1023.0f);
    float c = 95.0f/1023.0f;

    float s = 7.0f * _logf(2.0f) * _powf(2.0f,(7.0f - 14.0f*c/b)) / (a*b);
    float t = (_powf(2.0f, 14.0f * ((-c) / b) + 6.0f) - 64.0f) / (a);
    
    float lin;

    if(logc4 < 0.0f){
        lin = logc4 * s + t;
    }
    else{
        float p = 14.0f * (logc4 - c) / b + 6.0f;
        
        lin = (_powf(2.0f, p) - 64.0f) / a;
    }
    
    
    return lin;
}

__DEVICE__ float3 LogC4_to_Lin_f3(float3 logc4){
    float3 lin;
    lin.x = LogC4_to_Lin(logc4.x);
    lin.y = LogC4_to_Lin(logc4.y);
    lin.z = LogC4_to_Lin(logc4.z);
    return lin;
}

// relativeSceneLinearToNormalizedLogC4
// https://www.arri.com/resource/blob/278790/dc29f7399c1dc9553d329e27f1409a89/2022-05-arri-logc4-specification-data.pdf
__DEVICE__ float Lin_to_LogC4(float lin){
    
    float logc4;

    float a = (_powf(2.0f,18.0f)-16.0f) / 117.45f;
    float b = (1023.0f-95.0f)/(1023.0f);
    float c = 95.0f/1023.0f;

    float s = 7.0f * _logf(2.0f) * _powf(2.0f,(7.0f - 14.0f*c/b)) / (a*b);
    float t = (_powf(2.0f, 14.0f * ((-c) / b) + 6.0f) - 64.0f) / (a);
    
    if(lin < t){
        logc4 = (lin -t) / s;
    }
    else{
        logc4 = (_log2f(a * lin + 64.0f) - 6.0f) / 14.0f * b + c;
    }

    return logc4;

}

__DEVICE__ float3 Lin_to_LogC4_f3(float3 lin){
    float3 logc4;
    logc4.x = Lin_to_LogC4(lin.x);
    logc4.y = Lin_to_LogC4(lin.y);
    logc4.z = Lin_to_LogC4(lin.z);
    return logc4;
}



// white paper
// https://www.theodoropoulos.info/attachments/076_on%20S-Log.pdf

// https://www.sony.jp/products/Professional/c_c/hdcam_sr/whats/pdf/SonyLogWhitepaperJpn1110.pdf?srsltid=AfmBOooXfjgCmlI4nxFm06vSZk4WDXCOTaQ1MOaoccR5vhCt03-QoSI_
// https://github.com/ampas/aces-input-and-colorspaces/blob/main/sony/CSC.Sony.SLog1_SGamut_10i_to_ACES.ctl
__DEVICE__ float SLog1_to_Lin(float SLog, float b, float ab, float w){
    float lin = 0.0f;

    if (SLog >= ab){
        lin = (_powf(10.0f, (((SLog - b) / (w - b) - 0.616596f - 0.03f) / 0.432699f)) - 0.037584f) * 0.9f;
    }
    else if(SLog < ab){
        lin = (((SLog - b) / (w - b) - 0.03000122285188930f) / 5.0f) * 0.9f;
    }

    return lin;

}

__DEVICE__ float3 SLog1_to_Lin_f3(float3 SLog, float b, float ab, float w){
    float3 lin;
    lin.x = SLog1_to_Lin(SLog.x, b, ab, w);
    lin.y = SLog1_to_Lin(SLog.y, b, ab, w);
    lin.z = SLog1_to_Lin(SLog.z, b, ab, w);
    return lin;
}




__DEVICE__ float Lin_to_SLog1(float lin, float b, float ab, float w){
    float slog1 = 0.0f;;

    float c = 0.616596f;
    float d = 0.03f;
    float e = 0.432699f;
    float f = 0.037584f;
    float g = 0.9f;
    float h = 0.03000122285188930f;
    float i = 5.0f;

    float j = (_powf(10.0f, (((ab - b) / (w - b) - c - d) / f)) - f) * g;

    if(lin >= j){
        slog1 = (e * _log10f((lin/g) + f) + c + d) * (w-b) + b;
    }
    else if(lin < j){
        slog1 = (((lin/g) * i) + h) * (w-b) + b;
    }
    else{
        slog1 = 0.0f;
    }


    return slog1;
}

__DEVICE__ float3 Lin_to_SLog1_f3(float3 lin, float b, float ab, float w){
    float3 slog1;
    slog1.x = Lin_to_SLog1(lin.x, b, ab, w);
    slog1.y = Lin_to_SLog1(lin.y, b, ab, w);
    slog1.z = Lin_to_SLog1(lin.z, b, ab, w);
    return slog1;
}

// __DEVICE__ float Lin_to_SLog1(float lin){
//     float slog1;

//     // Example for 14bit Input, 10bit Output;
//     // INPUT
//     // Bit Depth: 14bit
//     // Gamma: 1.0 (linear light)
//     // Black Level: 128
//     // Reference White Level: 1880
//     // OUTPUT
//     // Bit Depth: 10bit
//     // Gamma: S-Log A
//     // Black Level: 90
//     // Reference White Level: 636
//     // Min. Output Value: 4
//     // Max. Output Value: 1019

//     // S-Log Formula
//     // Y = 379.044 * LOG10(((X - 128) / 1752) + 0.037584) + 630 

//     // reference white levelが1880になるように変換(1.0がreference white)
//     // float black_level = 128.0f;
//     // float reference_white_level = 1880.0f;

//     // //lerp
//     // lin = black_level + (reference_white_level - black_level) * lin;

//     // slog1 = 379.044f * _log10f(((lin - 128.0f) / 1752.0f) + 0.037584f) + 630.0f;

//     // //lerp 0to1に
//     // black_level = 90.0f;
//     // reference_white_level = 636.0f;

//     // slog1 = (slog1 - black_level) / (reference_white_level - black_level);

//     return slog1;

// }

// https://github.com/ampas/aces-core/blob/v1.3/transforms/ctl/idt/vendorSupplied/sony/IDT.Sony.SLog2_SGamut_Daylight_10i.ctl
__DEVICE__ float SLog2_to_Lin(float slog2, float b, float ab, float w){
    float lin;

    if (slog2 >= ab){
        lin = ( 219.0f * ( _powf(10.0f, ( ( ( slog2 - b) / ( w - b) - 0.616596f - 0.03f) / 0.432699f)) - 0.037584f) / 155.0f) * 0.9f;
    }
    else if (slog2 < ab){
        lin = ( ( ( slog2 - b) / ( w - b) - 0.030001222851889303f) / 3.53881278538813f) * 0.9f;
    }
    else{
        lin = 0.0f;
    }
    return lin;
}


__DEVICE__ float3 SLog2_to_Lin_f3(float3 slog2, float b, float ab, float w){
    float3 lin;
    lin.x = SLog2_to_Lin(slog2.x, b, ab, w);
    lin.y = SLog2_to_Lin(slog2.y, b, ab, w);
    lin.z = SLog2_to_Lin(slog2.z, b, ab, w);
    return lin;
}

__DEVICE__ float Lin_to_SLog2(float lin, float b, float ab, float w){
    float slog2;

    float j = ( 219.0f * ( _powf(10.0f, ( ( ( ab - b) / ( w - b) - 0.616596f - 0.03f) / 0.432699f)) - 0.037584f) / 155.0f) * 0.9f;

    if (lin >= j){
        slog2 = (((_log10f(((lin / 0.9f) * 155.0f / 219.0f) + 0.037584f) * 0.432699f) + 0.616596f + 0.03f) * ( w - b)) + b;
    }
    else if (lin < j){
        
        slog2 = (((lin / 0.9f) * 3.53881278538813f) + 0.030001222851889303f) * (( w - b)) + b;

    }
    else{
        slog2 = 0.0f;
    }    
    return slog2;
}

__DEVICE__ float3 Lin_to_SLog2_f3(float3 lin, float b, float ab, float w){
    float3 slog2;
    slog2.x = Lin_to_SLog2(lin.x,  b, ab, w);
    slog2.y = Lin_to_SLog2(lin.y,  b, ab, w);
    slog2.z = Lin_to_SLog2(lin.z,  b, ab, w);
    return slog2;
}


__DEVICE__ float SLog3_to_Lin(float slog3){
    // S-Log3 to Scene Linear Reflection
    // If in >= 171.2102946929 / 1023.0
    // out = (10.0 ^ ((in * 1023.0 - 420.0) / 261.5)) * (0.18 + 0.01) - 0.01
    // else
    // out + (in * 1023.0 – 95.0) * 0.01125000 / (171.2102946929 – 95.0)
    // in 0.0 - 1.0
    // out = reflection
    // reflection = IRE * 0.9
    // if you use 10bit code for “in”
    // in = S-Log3 10bit Code / 1023.0
    float lin;

    if(slog3 >= 171.2102946929f / 1023.0f){
        lin = _powf(10.0f, ((slog3 * 1023.0f - 420.0f) / 261.5f)) * (0.18f + 0.01f) - 0.01f;
    }
    else{
        lin = (slog3 * 1023.0f - 95.0f) * 0.01125000f / (171.2102946929f - 95.0f);
    }

    return lin;

}

__DEVICE__ float3 SLog3_to_Lin_f3(float3 slog3){
    float3 lin;
    lin.x = SLog3_to_Lin(slog3.x);
    lin.y = SLog3_to_Lin(slog3.y);
    lin.z = SLog3_to_Lin(slog3.z);
    return lin;
}



__DEVICE__ float Lin_to_SLog3(float lin){
    // Scene Linear Reflection to S-Log3
    // If in >= 0.01125000
    // out = (420.0 + log10((in + 0.01) / (0.18 + 0.01)) * 261.5) / 1023.0
    // else
    // out = (in * (171.2102946929 – 95.0)/0.01125000 + 95.0) / 1023.0
    // in = reflection
    // reflection = IRE * 0.9
    // out 0.0 - 1.0
    // if you need 10bit code for “out”.
    // 10bit code = Round(out * 1023.0)


    float slog3;

    if(lin >= 0.01125000f){
        slog3 = (420.0f + _log10f((lin + 0.01f) / (0.18f + 0.01f)) * 261.5f) / 1023.0f;
    }
    else{
        slog3 = (lin * (171.2102946929f - 95.0f) / 0.01125000f + 95.0f) / 1023.0f;
    }

    return slog3;

}

__DEVICE__ float3 Lin_to_SLog3_f3(float3 lin){
    float3 slog3;
    slog3.x = Lin_to_SLog3(lin.x);
    slog3.y = Lin_to_SLog3(lin.y);
    slog3.z = Lin_to_SLog3(lin.z);
    return slog3;
}

// https://github.com/colour-science/colour/blob/develop/colour/models/rgb/transfer_functions/red.py
__DEVICE__ float REDLog_to_Lin(float redlog){
    float lin;

    float black_offset = _powf(10.0f, ((0.0f - 1023.0f) / 511.0f));

    // x = ((10 ** ((1023 * y - 1023) / 511)) - black_offset) / (1 - black_offset)
    lin = ((_exp10f((1023.0f * redlog - 1023.0f) / 511.0f)) - black_offset) / (1.0f - black_offset);

    return lin;
}

__DEVICE__ float3 REDLog_to_Lin_f3(float3 redlog){
    float3 lin;
    lin.x = REDLog_to_Lin(redlog.x);
    lin.y = REDLog_to_Lin(redlog.y);
    lin.z = REDLog_to_Lin(redlog.z);
    return lin;
}

// https://github.com/colour-science/colour/blob/develop/colour/models/rgb/transfer_functions/red.py
__DEVICE__ float Lin_to_REDLog(float lin){
    float redlog;

    // black_offset: ArrayLike = 10 ** ((0 - 1023) / 511)
    float black_offset = _powf(10.0f, ((0.0f - 1023.0f) / 511.0f));

    // y = (1023 + 511 * np.log10(x * (1 - black_offset) + black_offset)) / 1023
    redlog = (1023.0f + 511.0f * _log10f(lin * (1.0 - black_offset) + black_offset)) / 1023.0f;

    return redlog;
}



__DEVICE__ float3 Lin_to_REDLog_f3(float3 lin){
    float3 redlog;
    
    redlog.x = Lin_to_REDLog(lin.x);
    redlog.y = Lin_to_REDLog(lin.y);
    redlog.z = Lin_to_REDLog(lin.z);


    return redlog;
}


// https://github.com/colour-science/colour/blob/develop/colour/models/rgb/transfer_functions/red.py
__DEVICE__ float REDLogFilm_to_Lin(float redlogfilm){
    float lin;

    float black_offset = _powf(10.0f, ((95.0f - 685.0f) / 300.0f));


    // x = (10 ** ((1023 * y - 685) / 300) - black_offset) / (1 - black_offset)
    lin = (_exp10f((1023 * redlogfilm - 685.0f) / 300.0f) - black_offset) / (1.0f - black_offset);

    return lin;
}

__DEVICE__ float3 REDLogFilm_to_Lin_f3(float3 redlogfilm){
    float3 lin;
    lin.x = REDLogFilm_to_Lin(redlogfilm.x);
    lin.y = REDLogFilm_to_Lin(redlogfilm.y);
    lin.z = REDLogFilm_to_Lin(redlogfilm.z);
    return lin;
}

// https://github.com/colour-science/colour/blob/develop/colour/models/rgb/transfer_functions/red.py
__DEVICE__ float Lin_to_REDLogFilm(float lin){
    float redlogfilm;

    // black_offset: ArrayLike = 10 ** ((95 - 685) / 300),
    float black_offset = _powf(10.0f, ((95.0f - 685.0f) / 300.0f));

    // log_encoding_Cineon(x, black_offset)
    // y = (685 + 300 * np.log10(x * (1 - black_offset) + black_offset)) / 1023

    redlogfilm = (685.0f + 300.0f * _log10f(lin * (1.0f - black_offset) + black_offset)) / 1023.0f;

    return redlogfilm;
}

__DEVICE__ float3 Lin_to_REDLogFilm_f3(float3 lin){
    float3 redlogfilm;
    
    redlogfilm.x = Lin_to_REDLogFilm(lin.x);
    redlogfilm.y = Lin_to_REDLogFilm(lin.y);
    redlogfilm.z = Lin_to_REDLogFilm(lin.z);


    return redlogfilm;
}


// https://s3.amazonaws.com/red_3/downloads/other/white-papers/REDWIDEGAMUTRGB%20AND%20LOG3G10%20Rev-B.pdf
__DEVICE__ float Log3G10_to_Lin(float log3g10){
            
    float a = 0.224282f;
    float b = 155.975327f;
    float c = 0.01f;
    float g = 15.1927f;

    float lin;


    if (log3g10 < 0.0f) {
        lin = (log3g10 / g)-c;
    }
    else{
        lin = ((_powf(10.0f,log3g10 / a) - 1.0f) / b) - c;
    }
    
    return lin;

}

__DEVICE__ float3 Log3G10_to_Lin_f3(float3 log3g10){
    float3 lin;
    lin.x = Log3G10_to_Lin(log3g10.x);
    lin.y = Log3G10_to_Lin(log3g10.y);
    lin.z = Log3G10_to_Lin(log3g10.z);
    return lin;
}


__DEVICE__ float Lin_to_Log3G10(float lin){

    float log3g10;

    float a = 0.224282f;
    float b = 155.975327f;
    float c = 0.01f;
    float g = 15.1927f;

    log3g10 = lin+ c;
   

    if (log3g10 < 0.0f) {
        log3g10 = log3g10 * g;
    }
    else{
        log3g10 =  a * _log10f((log3g10 * b) + 1.0f);
    }

    return log3g10;
            
}

__DEVICE__ float3 Lin_to_Log3G10_f3(float3 lin){
    float3 log3g10;
    log3g10.x = Lin_to_Log3G10(lin.x);
    log3g10.y = Lin_to_Log3G10(lin.y);
    log3g10.z = Lin_to_Log3G10(lin.z);
    return log3g10;
}




// https://dl.djicdn.com/downloads/zenmuse+x7/20171010/D-Log_D-Gamut_Whitepaper.pdf
__DEVICE__ float DLog_to_Lin(float dlog){

    float lin;

    if(dlog <= 0.14){
        lin = (dlog - 0.0929f) / 6.025f;
    }
    else{
        lin = (_powf(10.0f, (3.89616f * dlog - 2.27752f)) - 0.0108f) / 0.9892f;
    }

    return lin;

}

__DEVICE__ float3 DLog_to_Lin_f3(float3 dlog){
    float3 lin;
    lin.x = DLog_to_Lin(dlog.x);
    lin.y = DLog_to_Lin(dlog.y);
    lin.z = DLog_to_Lin(dlog.z);
    return lin;
}

__DEVICE__ float Lin_to_DLog(float lin){
    float dlog;

    if(lin <= 0.0078f){
        dlog = 6.025f * lin + 0.0929f;
    }
    else{
        dlog = (_log10f(lin * 0.9892f + 0.0108f)) * 0.256663f + 0.584555f;
    }

   return dlog;
}

__DEVICE__ float3 Lin_to_DLog_f3(float3 lin){
    float3 dlog;
    dlog.x = Lin_to_DLog(lin.x);
    dlog.y = Lin_to_DLog(lin.y);
    dlog.z = Lin_to_DLog(lin.z);
    return dlog;
}




// https://dl.fujifilm-x.com/support/lut/F-Log_DataSheet_E_Ver.1.0.pdf
__DEVICE__ float FLog_to_Lin(float flog){
    float lin;
    // out = (10^((in - d) / c)) / a - b / a ( in >= cut2)
    //  out = (in - f) / e ( in < cut2)
    //  0.0 <= in <= 1.0
    //  out = reflection 

    float a = 0.555556f;
    float b = 0.009468f;
    float c = 0.344676f;
    float d = 0.790453f;
    float e = 8.735631f;
    float f = 0.092864f;
    // float cut1 = 0.00089f;
    float cut2 = 0.100537775223865f;    

    if(flog >= cut2){
        lin = _powf(10.0f, (flog - d) / c) / a - b/a;
    }
    else{
        lin = (flog - f) / e;
    }


    return lin;
}

__DEVICE__ float3 FLog_to_Lin_f3(float3 flog){
    float3 lin;
    lin.x = FLog_to_Lin(flog.x);
    lin.y = FLog_to_Lin(flog.y);
    lin.z = FLog_to_Lin(flog.z);
    return lin;
}


__DEVICE__ float Lin_to_FLog(float lin){
    float flog;

    // out = c * Log10(a * in + b) + d ( in >= cut1 )
    // out = e * in + f ( in < cut1 )
    // in = reflection
    // 0.0 <= out <= 1.0 

    float a = 0.555556f;
    float b = 0.009468f;
    float c = 0.344676f;
    float d = 0.790453f;
    float e = 8.735631f;
    float f = 0.092864f;
    float cut1 = 0.00089f;
    // float cut2 = 0.100537775223865f; 

    if(lin >= cut1){
        flog = c * _log10f(a * lin + b) + d;
    }
    else{
        flog = e * lin + f;
    }

    return flog;
}

__DEVICE__ float3 Lin_to_FLog_f3(float3 lin){
    float3 flog;
    flog.x = Lin_to_FLog(lin.x);
    flog.y = Lin_to_FLog(lin.y);
    flog.z = Lin_to_FLog(lin.z);
    return flog;
}


// https://dl.fujifilm-x.com/support/lut/F-Log2_DataSheet_J_Ver.1.0.pdf?_ga=2.26727349.947485877.1719817742-1578171485.1719817742
__DEVICE__ float FLog2_to_Lin(float flog2){

    float lin;

    float a = 5.555556f;
    float b = 0.064829f;
    float c = 0.245281f;
    float d = 0.384316f;
    float e = 8.799461f;
    float f = 0.092864f;
    // float cut1 = 0.000889f;
    float cut2 = 0.100686685370811f;

    // out = (10^((in - d) / c)) / a - b / a ( in >= cut2)
    // out = (in - f) / e ( in < cut2)
    // 0.0 <= in <= 1.0
    // out = reflection

    if(flog2 >= cut2){
        lin = _powf(10.0f, (flog2 - d) /c) / a - b / a;
    }
    else{
        lin = (flog2 - f) / e;
    }

    return lin;

}


__DEVICE__ float3 FLog2_to_Lin_f3(float3 flog2){
    float3 lin;
    lin.x = FLog2_to_Lin(flog2.x);
    lin.y = FLog2_to_Lin(flog2.y);
    lin.z = FLog2_to_Lin(flog2.z);
    return lin;
}


__DEVICE__ float Lin_to_FLog2(float lin){
    float flog2;

    float a = 5.555556f;
    float b = 0.064829f;
    float c = 0.245281f;
    float d = 0.384316f;
    float e = 8.799461f;
    float f = 0.092864f;
    float cut1 = 0.000889f;
    // float cut2 = 0.100686685370811f;


    // out = c * Log10(a * in + b) + d ( in >= cut1 )
    // out = e * in + f ( in < cut1 )
    // in = reflection
    // 0.0 <= out <= 1.0 

    if(lin >= cut1){
        flog2 = c * _log10f(a * lin + b) + d;
    }
    else{
        flog2 = e * lin + f;
    }

    return flog2;
}

__DEVICE__ float3 Lin_to_FLog2_f3(float3 lin){
    float3 flog2;
    flog2.x = Lin_to_FLog2(lin.x);
    flog2.y = Lin_to_FLog2(lin.y);
    flog2.z = Lin_to_FLog2(lin.z);
    return flog2;
}



// https://dl.fujifilm-x.com/support/lut/F-Log2C_DataSheet_J_Ver.1.0.pdf?_ga=2.180910183.1999159741.1732685574-501139770.1732685574
__DEVICE__ float FLog2C_to_Lin(float flog2c){
    float lin;

    float a = 5.555556f;
    float b = 0.064829f;
    float c = 0.245281f;
    float d = 0.384316f;
    float e = 8.799461f;
    float f = 0.092864f;
    // float cut1 = 0.000889f;
    float cut2 = 0.100686685370811f;

    // out = (10^((in - d) / c)) / a - b / a ( in >= cut2)
    // out = (in - f) / e ( in < cut2)
    // 0.0 <= in <= 1.0
    // out = reflection 

    if(flog2c >= cut2){
        lin = _powf(10.0f, (flog2c - d) / c) / a - b/a;
    } 
    else{
        lin = (flog2c - f) / e;
    }

    return lin;
}

__DEVICE__ float3 FLog2C_to_Lin_f3(float3 flog2c){
    float3 lin;
    lin.x = FLog2C_to_Lin(flog2c.x);
    lin.y = FLog2C_to_Lin(flog2c.y);
    lin.z = FLog2C_to_Lin(flog2c.z);
    return lin;
}



// flog2と一緒
__DEVICE__ float Lin_to_FLog2C(float lin){
    float flog2c;

    float a = 5.555556f;
    float b = 0.064829f;
    float c = 0.245281f;
    float d = 0.384316f;
    float e = 8.799461f;
    float f = 0.092864f;
    float cut1 = 0.000889f;
    // float cut2 = 0.100686685370811f;

    // out = c * Log10(a * in + b) + d ( in >= cut1 )
    // out =ut e * in + f ( in < cut1 )
    // in = reflection
    // 0.0 <= o <= 1.0

    if(lin >= cut1){
        flog2c = c * _log10f(a * lin + b) + d;
    }
    else{
        flog2c = e * lin + f;
    }

    return flog2c;
}

__DEVICE__ float3 Lin_to_FLog2C_f3(float3 lin){
    float3 flog2c;
    flog2c.x = Lin_to_FLog2C(lin.x);
    flog2c.y = Lin_to_FLog2C(lin.y);
    flog2c.z = Lin_to_FLog2C(lin.z);
    return flog2c;
}


__DEVICE__ float Leica_LLog_to_Lin(float llog){
    float lin;

    float a = 8.0f;
    float b = 0.09f;
    float c = 0.27f;
    float d = 1.3f;
    float e = 0.0115f;
    float f = 0.6f;

    if(llog <= 0.138f){
        lin = (llog - b)/a;
    }
    else{
        lin = (_exp10f((llog - f)/(c)) - e)/(d);
    }

    return lin;
}


__DEVICE__ float3 Leica_LLog_to_Lin_f3(float3 llog){
    float3 lin;
    lin.x = Leica_LLog_to_Lin(llog.x);
    lin.y = Leica_LLog_to_Lin(llog.y);
    lin.z = Leica_LLog_to_Lin(llog.z);
    return lin;
}

__DEVICE__ float Lin_to_Leica_LLog(float lin){
    float llog;
    float a = 8.0f;
    float b = 0.09f;
    float c = 0.27f;
    float d = 1.3f;
    float e = 0.0115f;
    float f = 0.6f;

    if(lin <= 0.006f){
        llog = a * lin +b;
    }
    else{
        llog = c * _log10f(d * lin + e) + f;
    }
    
    return llog;
}

__DEVICE__ float3 Lin_to_Leica_LLog_f3(float3 lin){
    float3 llog;
    llog.x = Lin_to_Leica_LLog(lin.x);
    llog.y = Lin_to_Leica_LLog(lin.y);
    llog.z = Lin_to_Leica_LLog(lin.z);
    return llog;
}


__DEVICE__ float Lin_to_BlackmagicFilmGeration5(float lin){
    float blackmagicfilmgen5;

    float A =  0.08692876065491224;
    float B =  0.005494072432257808;
    float C = 0.5300133392291939;
    float D = 8.283605932402494;
    float E = 0.09246575342465753;
    float LIN_CUT =  0.005;

    if(lin < LIN_CUT){
        blackmagicfilmgen5 = D * lin + E;
    }
    else if(lin >= LIN_CUT){
        blackmagicfilmgen5 = A * _logf(lin + B) + C;

    }
    else{
        blackmagicfilmgen5 = 0.0f;

    }

    return blackmagicfilmgen5;
}

__DEVICE__ float3 Lin_to_BlackmagicFilmGeration5_f3(float3 lin){
    float3 blackmagicfilmgen5;
    blackmagicfilmgen5.x = Lin_to_BlackmagicFilmGeration5(lin.x);
    blackmagicfilmgen5.y = Lin_to_BlackmagicFilmGeration5(lin.y);
    blackmagicfilmgen5.z = Lin_to_BlackmagicFilmGeration5(lin.z);
    return blackmagicfilmgen5;
}

__DEVICE__ float BlackmagicFilmGeration5_to_Lin(float blackmagicfilmgen5){
    float lin;

    float A =  0.08692876065491224;
    float B =  0.005494072432257808;
    float C = 0.5300133392291939;
    float D = 8.283605932402494;
    float E = 0.09246575342465753;
    float LIN_CUT =  0.005;
    
    float LOG_CUT = D * LIN_CUT + E;

    if(blackmagicfilmgen5 < LOG_CUT){
        lin = (blackmagicfilmgen5 - E)/D;
    }
    else if(blackmagicfilmgen5 >= LOG_CUT){
        lin = _expf((blackmagicfilmgen5 - C) / A) - B;
    }
    else{
        lin = 0.0f;
    }

    return lin;
}

__DEVICE__ float3 BlackmagicFilmGeration5_to_Lin_f3(float3 blackmagicfilmgen5){
    float3 lin;
    lin.x = BlackmagicFilmGeration5_to_Lin(blackmagicfilmgen5.x);
    lin.y = BlackmagicFilmGeration5_to_Lin(blackmagicfilmgen5.y);
    lin.z = BlackmagicFilmGeration5_to_Lin(blackmagicfilmgen5.z);
    return lin;
}


//  https://documents.blackmagicdesign.com/InformationNotes/DaVinci_Resolve_17_Wide_Gamut_Intermediate.pdf?_v=1628751610000
__DEVICE__ float DaVinciIntermediate_to_Lin(float di){


    float DI_A = 0.0075f;
    float DI_B = 7.0f;
    float DI_C = 0.07329248f;
    float DI_M = 10.44426855f;
    // float DI_LIN_CUT = 0.00262409f;
    float DI_LOG_CUT = 0.02740668f;

    float lin;

    if(di > DI_LOG_CUT){
        lin = _powf(2.0f, (di / DI_C) - DI_B)-DI_A;
    }
    else{
        lin = di / DI_M;
    }

    return lin;
}

__DEVICE__ float3 DaVinciIntermediate_to_Lin_f3(float3 di){
    float3 lin;
    lin.x = DaVinciIntermediate_to_Lin(di.x);
    lin.y = DaVinciIntermediate_to_Lin(di.y);
    lin.z = DaVinciIntermediate_to_Lin(di.z);
    return lin;
}




__DEVICE__ float Lin_to_DaVinciIntermediate(float lin){
    float di;

    float DI_A = 0.0075f;
    float DI_B = 7.0f;
    float DI_C = 0.07329248f;
    float DI_M = 10.44426855f;
    float DI_LIN_CUT = 0.00262409f;
    // float DI_LOG_CUT = 0.02740668f;

    if(DI_LIN_CUT < lin){
        di = (_log2f(lin + DI_A) + DI_B)*DI_C;
    }
    else{
        di = lin * DI_M ;
    }

    return di;
}

__DEVICE__ float3 Lin_to_DaVinciIntermediate_f3(float3 lin){
    float3 di;
    di.x = Lin_to_DaVinciIntermediate(lin.x);
    di.y = Lin_to_DaVinciIntermediate(lin.y);
    di.z = Lin_to_DaVinciIntermediate(lin.z);
    return di;
}



// // On Apple devices, dynamic tone mapping can make strict linearization challenging. Assuming typical conditions, LogV3 can be converted to an approximation of Hybrid Log Gamma (HLG) with a function derived from the following pseudocode:
__DEVICE__ float3 FilMicV3_to_HLG(float3 filmicv3){
    float3 hlg;
    
    // vec3 w = vec3(0.2126, 0.7152, 0.0722) 
    // vec3 l = vec3(dot(inVec, w))
    // float s = mix(l, inVec, t: 1.25)
    // vec3 g = vec3(1.48)
    // vec3 outVec = pow(s,g)

    float3 w = {.2126f, .7152f, .0722f};
	float l = filmicv3.x * w.x + filmicv3.y * w.y + filmicv3.z * w.z;
	float s_r = l * (1.0f - 1.25f) + filmicv3.x * 1.25f;
    float s_g = l * (1.0f - 1.25f) + filmicv3.y * 1.25f;
    float s_b = l * (1.0f - 1.25f) + filmicv3.z * 1.25f;
	float g = 1.48f;
    hlg = make_float3(_powf(s_r, g), _powf(s_g, g), _powf(s_b, g));


	return hlg;
}


// // https://community.acescentral.com/t/filmic-pro-log-v3-idt/4334/11
// // FilMicV3_to_Lin
__DEVICE__ float Lin_to_FilMicV3(float filmicv3){
    float lin;

    // vec3 u = exp2((inVec / 0.125) - 8.f)
    // vec3 x = vec3(1.1612159730893894) 
    // vec3 y = vec3(0.6090138106343165) 
    // vec3 outVec = pow(u, mix(x, y, t: inVec))


    float u = _powf(2.0f, filmicv3/0.125f) - 8.0f;
    float x = 1.1612159730893894f;
    float y = 0.6090138106343165f;
    // lin = _powf(u, _mix(x,y, filmicv3));
    lin = _powf(u, x * (1.0f - filmicv3) + y);


    return lin;


}

__DEVICE__ float3 Lin_to_FilMicV3_f3(float3 lin){
    float3 filmicv3;
    filmicv3.x = Lin_to_FilMicV3(lin.x);
    filmicv3.y = Lin_to_FilMicV3(lin.y);
    filmicv3.z = Lin_to_FilMicV3(lin.z);
    return filmicv3;
}


// // Lin_to_FilMicV3
// // // LogV3 linearly blends a binary logarithm with a gamma function of 3.45. This is rendered in the following pseudocode where a linear input is assumed:
__DEVICE__ float FilMicV3_to_Lin(float lin){
    float filmicv3;

    // vec3 l = (log2(inVec) + 8.f) * 0.125
    // vec3 x = mix(max(vec3(0.f), l), inVec, t: 0.1267)
    // vec3 y = vec3(0.28985507246)
    // vec3 outVec = max(vec3(0.f), mix(x, pow(inVec, y), t: inVec))
    

    float l = (_log2f(lin) + 8.0f) * 0.125f;
    // float x = _mix(_fmaxf(0.0f, l), lin, 0.1267f);
    // mix is linearr iter polation x × (1 − a) + y * a.
    float x = _fmaxf(0.0f, l) * (1.0f - 0.1267f) + lin ;

    float y = 0.28985507246f;
    // filmicv3 = _fmaxf(0.0f, _mix(x, _powf(lin, y), lin));
    filmicv3 = _fmaxf(0.0f, x * (1.0f - lin) + _powf(lin, y) );

    return filmicv3;
}


__DEVICE__ float3 FilMicV3_to_Lin_f3(float3 filmicv3){
    float3 lin;
    lin.x = FilMicV3_to_Lin(filmicv3.x);
    lin.y = FilMicV3_to_Lin(filmicv3.y);
    lin.z = FilMicV3_to_Lin(filmicv3.z);
    return lin;
}





// // ResolveのCSTのinput gamma "rec709"と最暗部の傾きだけ違う。
// // 0.0f <=で打ち止めにしなければ一致した
// // https://ja.wikipedia.org/wiki/Rec._709#cite_ref-14
__DEVICE__ float Rec709oetf_to_Lin(float rec709oetf){

    float alpha = 1.09929682680944f;
    float beta = 0.018053968510807f;


    float lin;

    if(rec709oetf < 4.5f * beta){
        lin = rec709oetf / 4.5f;
    }
    else{
        lin = _powf(((rec709oetf + (alpha - 1.0f)) / alpha), (1.0f/0.45f));
    }


    return lin;

}

__DEVICE__ float3 Rec709oetf_to_Lin_f3(float3 rec709oetf){
    float3 lin;
    lin.x = Rec709oetf_to_Lin(rec709oetf.x);
    lin.y = Rec709oetf_to_Lin(rec709oetf.y);
    lin.z = Rec709oetf_to_Lin(rec709oetf.z);
    return lin;
}


__DEVICE__ float Rec709oetf_to_Lin_spow(float rec709oetf){

    float alpha = 1.09929682680944f;
    float beta = 0.018053968510807f;


    float lin;

    if(rec709oetf < 4.5f * beta){
        lin = rec709oetf / 4.5f;
    }
    else{
        lin = spow(((rec709oetf + (alpha - 1.0f)) / alpha), (1.0f/0.45f));
    }


    return lin;

}

__DEVICE__ float3 Rec709oetf_to_Lin_spow_f3(float3 rec709oetf){
    float3 lin;
    lin.x = Rec709oetf_to_Lin_spow(rec709oetf.x);
    lin.y = Rec709oetf_to_Lin_spow(rec709oetf.y);
    lin.z = Rec709oetf_to_Lin_spow(rec709oetf.z);
    return lin;
}


__DEVICE__ float Lin_to_Rec709oetf(float lin){
    // OETF
    // https://ja.wikipedia.org/wiki/Rec._709#cite_ref-14
    // https://qiita.com/ieno98/items/97ccd5553126d37eec22#iec-61966-2-1-srgb

    float rec709oetf;

    float alpha = 1.09929682680944f;
    float beta = 0.018053968510807f;


    if(lin < beta){
        rec709oetf = lin * 4.5f;
    }
    else{
        rec709oetf = alpha * _powf(lin, 0.45f) - (alpha - 1.0f);
    }

    return rec709oetf;

}

__DEVICE__ float3 Lin_to_Rec709oetf_f3(float3 lin){
    float3 rec709oetf;
    rec709oetf.x = Lin_to_Rec709oetf(lin.x);
    rec709oetf.y = Lin_to_Rec709oetf(lin.y);
    rec709oetf.z = Lin_to_Rec709oetf(lin.z);
    return rec709oetf;
}

__DEVICE__ float Lin_to_Rec709oetf_spow(float lin){
    float rec709oetf;

    float alpha = 1.09929682680944f;
    float beta = 0.018053968510807f;


    if(lin < beta){
        rec709oetf = lin * 4.5f;
    }
    else{
        rec709oetf = alpha * spow(lin, 0.45f) - (alpha - 1.0f);
    }

    return rec709oetf;
}

__DEVICE__ float3 Lin_to_Rec709oetf_spow_f3(float3 lin){
    float3 rec709oetf;
    rec709oetf.x = Lin_to_Rec709oetf_spow(lin.x);
    rec709oetf.y = Lin_to_Rec709oetf_spow(lin.y);
    rec709oetf.z = Lin_to_Rec709oetf_spow(lin.z);
    return rec709oetf;
}




// https://en.wikipedia.org/wiki/Rec._709
__DEVICE__ float Rec709A_to_Lin(float rec709a){

    // 微妙に数値が異なってくる数パターンの計算が存在している


    // float system_gamma = 1.2f;
    // float old_eotf_gamma = 2.35f;

    // https://mixinglight.com/color-grading-tutorials/gamma-2-2-vs-gamma-2-4-davinci-resolve/
    //0.51の導出 = 1.2/2.35 = 0.5106383.....
    //2.35/1.2 == 1.958333333



    // float system_gamma = 1.25f;
    // float old_eotf_gamma = 2.45f;
    //  X (desired encoding gamma) = 1.25 (desired system gamma with contrast boost) / 2.45 (average CRT gamma)
    // X = 1.25 / 2.45
    // X = .51020408....
    //2.45/1.25 == 1.96
    // https://www.cined.com/quicktime-gamma-shift-bug-what-is-it-and-how-to-combat-it/


    // https://x.com/toru_ver15/status/1849808861022257474?ref_src=twsrc%5Etfw%7Ctwcamp%5Etweetembed%7Ctwterm%5E1849808861022257474%7Ctwgr%5E63341934a046bf0aa69d0f5eb68fdacc3876b4fd%7Ctwcon%5Es1_&ref_url=https%3A%2F%2Fwww.notion.so%2F4eb1d21f2677442a850cd6b981ff28a863422c4070514bdeadd13547d107666a
   
    // https://mixinglight.com/color-grading-tutorials/gamma-2-2-vs-gamma-2-4-davinci-resolve/
    //0.51の導出 = 1.2/2.35
    // この四捨五入した0.51の逆数ということで1/0.51 = 1.96079431を算出した説
    // 厳密解の2.35/1.2 = 1.95833333とは異なってくる。


    float lin;

    if(rec709a >= 0.0f){
        // lin = _powf(rec709a, (1.0f/(system_gamma/old_eotf_gamma)));
        // lin = _powf(rec709a, (1.96f));
        lin = _powf(rec709a, (1.961f));//パカパカチェック的にはぴったりきた。
        // lin = _powf(rec709a, (1.96079431f));//ぱkぱかチェックてきには相対的にこれが近そうだが、ちょっと違う

    }
    // 一応、マイナスの値が入った時は一律で0にしておく。
    else{
        lin = 0.0f;
    }

    return lin;
}


__DEVICE__ float3 Rec709A_to_Lin_f3(float3 rec709a){
    float3 lin;
    lin.x = Rec709A_to_Lin(rec709a.x);
    lin.y = Rec709A_to_Lin(rec709a.y);
    lin.z = Rec709A_to_Lin(rec709a.z);
    return lin;
}

// mac Color LCDのicc profileのパラメトリックカーブの定義式
// 違うみたい。
// {
//     float g = 2.4;
//     float a = 0.948;
//     float b = 0.052;
//     float c = 0.077;
//     float d = 0.04;

//     // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
//     if(p_rgb.x >= d){
//         p_rgb.x = _powf(((a * p_rgb.x) + b), g);
//     }
//     else{
//         p_rgb.x = c * p_rgb.x;

//     }
//     if(p_rgb.y >= d){
//         p_rgb.y = _powf(((a * p_rgb.y) + b), g);
//     }
//     else{
//         p_rgb.y = c * p_rgb.y;

//     }
//     if(p_rgb.z >= d){
//         p_rgb.z = _powf(((a * p_rgb.z) + b), g);
//     }
//     else{
//         p_rgb.z = c * p_rgb.z;

//     }
//     break;

// }  

__DEVICE__ float Lin_to_Rec709A(float lin){

    float rec709a;

    // OETF
    // https://ja.wikipedia.org/wiki/Rec._709#cite_ref-14
    // https://qiita.com/ieno98/items/97ccd5553126d37eec22#iec-61966-2-1-srgb
    // {
    //     float g = 2.4;
    //     float a = 0.948;
    //     float b = 0.052;
    //     float c = 0.077;
    //     float d = 0.04;

    //     // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
    //     if(res_rgb.x >= d){
    //         res_rgb.x = _powf(((a * res_rgb.x) + b), g);
    //     }
    //     else{
    //         res_rgb.x = c * res_rgb.x;

    //     }
    //     if(res_rgb.y >= d){
    //         res_rgb.y = _powf(((a * res_rgb.y) + b), g);
    //     }
    //     else{
    //         res_rgb.y = c * res_rgb.y;

    //     }
    //     if(res_rgb.z >= d){
    //         res_rgb.z = _powf(((a * res_rgb.z) + b), g);
    //     }
    //     else{
    //         res_rgb.z = c * res_rgb.z;

    //     }
    //     break;
        

    // }   

    // i_gamma_709_aの逆にしただけ。
    


    // float system_gamma = 1.2f;
    // float old_eotf_gamma = 2.35f;
    // https://mixinglight.com/color-grading-tutorials/gamma-2-2-vs-gamma-2-4-davinci-resolve/
    //0.51の導出 = 1.2/2.35



    if(lin > 0.0f){
        // rec709a = _powf(lin, (system_gamma/old_eotf_gamma));
        rec709a = _powf(lin, (1.0f/1.961f));//パカパカチェック的にはぴったりきた。


    }
    // 一応、マイナスの値が入った時は一律で0にしておく。
    else{
        rec709a = 0.0f;
    }

    return rec709a;
       
}


__DEVICE__ float3 Lin_to_Rec709A_f3(float3 lin){
    float3 rec709a;
    rec709a.x = Lin_to_Rec709A(lin.x);
    rec709a.y = Lin_to_Rec709A(lin.y);
    rec709a.z = Lin_to_Rec709A(lin.z);
    return rec709a;
}




// // https://qiita.com/ieno98/items/97ccd5553126d37eec22#iec-61966-2-1-srgb
__DEVICE__ float Srgb_to_Lin(float srgb){
    float alpha = 1.055010718947587f;
    float beta = 0.003041282560128f;

    float lin;

    if(srgb >= 12.92f * beta){
        lin = _powf(((srgb + (alpha - 1.0f)) / alpha) , 2.4f);

    }
    else{
        lin = srgb / 12.92f;

    }

    return lin;

}


__DEVICE__ float3 Srgb_to_Lin_f3(float3 srgb){
    float3 lin;
    lin.x = Srgb_to_Lin(srgb.x);
    lin.y = Srgb_to_Lin(srgb.y);
    lin.z = Srgb_to_Lin(srgb.z);
    return lin;
}

__DEVICE__ float Lin_to_Srgb(float lin){
    float srgb;

    float alpha = 1.055010718947587f;
    float beta = 0.003041282560128f;

    if(lin >= beta){
        srgb = alpha * _powf(lin, (1.0f/2.4f)) - (alpha - 1.0f);
    }
    else{
        srgb = lin * 12.92f;
    }

    return srgb;
        
}


__DEVICE__ float3 Lin_to_Srgb_f3(float3 lin){
    float3 srgb;
    srgb.x = Lin_to_Srgb(lin.x);
    srgb.y = Lin_to_Srgb(lin.y);
    srgb.z = Lin_to_Srgb(lin.z);
    return srgb;
}



// BT1886
__DEVICE__ float Gamma24_to_Lin(float gamma24){
    
    float lin;
    if(gamma24 >= 0.0f){
        lin = _powf(gamma24, (2.4f));

    }
    // 一応、マイナスの値が入った時は一律で0にしておく。
    else{
        lin = 0.0f;
    }
    
    return lin;

}

__DEVICE__ float3 Gamma24_to_Lin_f3(float3 gamma24){
    float3 lin;
    lin.x = Gamma24_to_Lin(gamma24.x);
    lin.y = Gamma24_to_Lin(gamma24.y);
    lin.z = Gamma24_to_Lin(gamma24.z);
    return lin;
}

__DEVICE__ float3 Gamma24_to_Lin_spow_f3(float3 gamma24){
    float3 lin;

    lin = spow_f3(gamma24, 2.4f);

    return lin;
}

__DEVICE__ float Lin_to_Gamma24(float lin){
    float gamma24;

    // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
    if(lin < 0.0f){
        gamma24 = 0.0f;
    }
    else{
        gamma24 = _powf(lin, (1.0f/2.4f));

    }

    return gamma24;
            
}

__DEVICE__ float3 Lin_to_Gamma24_f3(float3 lin){
    float3 gamma24;
    gamma24.x = Lin_to_Gamma24(lin.x);
    gamma24.y = Lin_to_Gamma24(lin.y);
    gamma24.z = Lin_to_Gamma24(lin.z);
    return gamma24;
}

__DEVICE__ float3 Lin_to_Gamma24_spow_f3(float3 lin){
    float3 gamma24;

    gamma24 = spow_f3(lin, (1.0f/2.4f));

    return gamma24;
}



__DEVICE__ float Gamma22_to_Lin(float gamma22){
    
    float lin;
    if(gamma22 >= 0.0f){
        lin = _powf(gamma22, (2.2f));

    }
    else{
        lin = 0.0f;
    }
    
    return lin;
}


__DEVICE__ float3 Gamma22_to_Lin_f3(float3 gamma22){
    float3 lin;
    lin.x = Gamma22_to_Lin(gamma22.x);
    lin.y = Gamma22_to_Lin(gamma22.y);
    lin.z = Gamma22_to_Lin(gamma22.z);
    return lin;
}

__DEVICE__ float3 Gamma22_to_Lin_spow_f3(float3 gamma22){
    float3 lin;

    lin = spow_f3(gamma22, 2.2f);

    return lin;
}

__DEVICE__ float Lin_to_Gamma22(float lin){
    float gamma22;

    // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
    if(lin < 0.0f){
        gamma22 = 0.0f;
    }
    else{
        gamma22 = _powf(lin, (1.0f/2.2f));

    }

    return gamma22;
}

__DEVICE__ float3 Lin_to_Gamma22_f3(float3 lin){
    float3 gamma22;
    gamma22.x = Lin_to_Gamma22(lin.x);
    gamma22.y = Lin_to_Gamma22(lin.y);
    gamma22.z = Lin_to_Gamma22(lin.z);
    return gamma22;
}

__DEVICE__ float3 Lin_to_Gamma22_spow_f3(float3 lin){
    float3 gamma22;

    gamma22 = spow_f3(lin, (1.0f/2.2f));

    return gamma22;
}


__DEVICE__ float Gamma25_to_Lin(float gamma25){
    float lin;

    if(gamma25 >= 0.0f){
    lin = _powf(gamma25, (2.5f));

    }
    else{
        lin = 0.0f;
    }
    
    return lin;

}

__DEVICE__ float3 Gamma25_to_Lin_f3(float3 gamma25){
    float3 lin;
    lin.x = Gamma25_to_Lin(gamma25.x);
    lin.y = Gamma25_to_Lin(gamma25.y);
    lin.z = Gamma25_to_Lin(gamma25.z);
    return lin;
}

__DEVICE__ float3 Gamma25_to_Lin_spow_f3(float3 gamma25){
    float3 lin;

    lin = spow_f3(gamma25, 2.5f);

    return lin;
}

__DEVICE__ float Lin_to_Gamma25(float lin){
    float gamma25;

    // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
    if(lin < 0.0f){
        gamma25 = 0.0f;
    }
    else{
        gamma25 = _powf(lin, (1.0f/2.5f));

    }    

    return gamma25;
}

__DEVICE__ float3 Lin_to_Gamma25_f3(float3 lin){
    float3 gamma25;
    gamma25.x = Lin_to_Gamma25(lin.x);
    gamma25.y = Lin_to_Gamma25(lin.y);
    gamma25.z = Lin_to_Gamma25(lin.z);
    return gamma25;
}

__DEVICE__ float3 Lin_to_Gamma25_spow_f3(float3 lin){
    float3 gamma25;

    gamma25 = spow_f3(lin, (1.0f/2.5f));

    return gamma25;
}

__DEVICE__ float Gamma26_to_Lin(float gamma26){
    float lin;
    if(gamma26 >= 0.0f){
        lin = _powf(gamma26, (2.6f));

    }
    else{
        lin = 0.0f;
    }
    

    return lin;
}

__DEVICE__ float3 Gamma26_to_Lin_f3(float3 gamma26){
    float3 lin;
    lin.x = Gamma26_to_Lin(gamma26.x);
    lin.y = Gamma26_to_Lin(gamma26.y);
    lin.z = Gamma26_to_Lin(gamma26.z);
    return lin;
}

__DEVICE__ float3 Gamma26_to_Lin_spow_f3(float3 gamma26){
    float3 lin;

    lin = spow_f3(gamma26, 2.6f);

    return lin;
}

__DEVICE__ float Lin_to_Gamma26(float lin){
    float gamma26;

    // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
    if(lin < 0.0f){
        gamma26 = 0.0f;
    }
    else{
        gamma26 = _powf(lin, (1.0f/2.6f));

    }

    return gamma26;
}

__DEVICE__ float3 Lin_to_Gamma26_f3(float3 lin){
    float3 gamma26;
    gamma26.x = Lin_to_Gamma26(lin.x);
    gamma26.y = Lin_to_Gamma26(lin.y);
    gamma26.z = Lin_to_Gamma26(lin.z);
    return gamma26;
}

__DEVICE__ float3 Lin_to_Gamma26_spow_f3(float3 lin){
    float3 gamma26;

    gamma26 = spow_f3(lin, (1.0f/2.6f));

    return gamma26;
}


__DEVICE__ float Gamma28_to_Lin(float gamma28){
    float lin;
    if(gamma28 >= 0.0f){
        lin = _powf(gamma28, (2.8f));

    }
    else{
        lin = 0.0f;
    }
    

    return lin;
}

__DEVICE__ float3 Gamma28_to_Lin_f3(float3 gamma28){
    float3 lin;
    lin.x = Gamma28_to_Lin(gamma28.x);
    lin.y = Gamma28_to_Lin(gamma28.y);
    lin.z = Gamma28_to_Lin(gamma28.z);
    return lin;
}

__DEVICE__ float3 Gamma28_to_Lin_spow_f3(float3 gamma28){
    float3 lin;

    lin = spow_f3(gamma28, 2.8f);

    return lin;
}

__DEVICE__ float Lin_to_Gamma28(float lin){
    float gamma28;

    // マイナスの値のres_rgb.xになった時に定義が壊れるので抑えておく。
    if(lin < 0.0f){
        gamma28 = 0.0f;
    }
    else{
        gamma28 = _powf(lin, (1.0f/2.8f));

    }

    return gamma28;
}

__DEVICE__ float3 Lin_to_Gamma28_f3(float3 lin){
    float3 gamma28;
    gamma28.x = Lin_to_Gamma28(lin.x);
    gamma28.y = Lin_to_Gamma28(lin.y);
    gamma28.z = Lin_to_Gamma28(lin.z);
    return gamma28;
}

__DEVICE__ float3 Lin_to_Gamma28_spow_f3(float3 lin){
    float3 gamma28;

    gamma28 = spow_f3(lin, (1.0f/2.8f));

    return gamma28;
}

// https://www.adobe.com/digitalimag/pdfs/AdobeRGB1998.pdf
// https://en.wikipedia.org/wiki/Adobe_RGB_color_space
__DEVICE__ float AdobeRGB1998_to_Lin(float adobergb1998){
    float lin;
    if(adobergb1998 >= 0.0f){
        lin = _powf(adobergb1998, (2.19921875f));

    }
    else{
        lin = 0.0f;
    }
    return lin;
}

__DEVICE__ float3 AdobeRGB1998_to_Lin_f3(float3 adobergb1998){
    float3 lin;
    lin.x = AdobeRGB1998_to_Lin(adobergb1998.x);
    lin.y = AdobeRGB1998_to_Lin(adobergb1998.y);
    lin.z = AdobeRGB1998_to_Lin(adobergb1998.z);
    return lin;
}

__DEVICE__ float Lin_to_AdobeRGB1998(float lin){
    float adobergb1998;
    if(lin < 0.0f){
        adobergb1998 = 0.0f;
    }
    else{
        adobergb1998 = _powf(lin, (1.0f/2.19921875f));

    }


    return adobergb1998;
}


__DEVICE__ float3 Lin_to_AdobeRGB1998_f3(float3 lin){
    float3 adobergb1998;
    adobergb1998.x = Lin_to_AdobeRGB1998(lin.x);
    adobergb1998.y = Lin_to_AdobeRGB1998(lin.y);
    adobergb1998.z = Lin_to_AdobeRGB1998(lin.z);
    return adobergb1998;
}




// Yはnits単位のもの[0-10000]
// ST2084はCurveの総称
// CVは0~1.0(reference_white)~上限なしになるような値でEOTFに入力する値いわゆるlinearの値
// PQは[0-1]のEOTFとして出力した値


// // https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.DisplayEncoding.ctl

// // EOTF;
// // https://www.itu.int/dms_pubrec/itu-r/rec/bt/R-REC-BT.2100-3-202502-I!!PDF-E.pdf
// // Converts from the non-linear perceptually quantized space to linear cd/m^2
// // Note that this is in float, and assumes normalization from 0 - 1
// // (0 - pq_C for linear) and does not handle the integer coding in the Annex
// // sections of SMPTE ST 2084-2014
__DEVICE__ float ST2084_to_Y(float pq){

    

    // where:
    // E' denotes a non-linear colour value {R', G', B'} or { L', M', S'} in PQ space
    // in the range [0:1]
    // FD is the luminance of a displayed linear component {RD, GD, BD} or YD or
    // ID, in cd/m2
    // .
    // 4b
    // Y denotes the normalized linear colour value, in the range [0:1]
    // m1 = 2610/16384 = 0.1593017578125
    // m2 = 2523/4096  128 = 78.84375
    // c1 = 3424/4096 =0.8359375 = c3 − c2 + 1
    // c2 = 2413/4096  32 = 18.8515625
    // c3 = 2392/4096  32 = 18.6875 

    float m1 =  2610.0f / 16384.0f; // ( 2610.0 / 4096.0 ) / 4.0;
    float m2 = 2523.0f / 4096.0f * 128.0f;
    float c2 = 2413.0f / 4096.0f * 32.0f;
    float c3 = 2392.0f / 4096.0f* 32.0f;
    float c1 = c3 - c2 +1.0f; // 3424.0 / 4096.0 or pq_c3 - pq_c2 + 1.0;
    float C = 10000.0f;

    float Np = _powf( pq, 1.0f/m2 );
    float L = Np - c1;
    L = _fmaxf(0.0f, L);
    L = L / (c2 - c3 * Np);
    L = _powf( L, 1.0f/m1 );
    float Y = L * C; // returns cd/m^2

    return Y;
}

__DEVICE__ float3 ST2084_to_Y_f3(float3 pq){
    float3 y;


    y.x = ST2084_to_Y(pq.x);
    y.y = ST2084_to_Y(pq.y);
    y.z = ST2084_to_Y(pq.z);

    return y;
}


// // EOTF-1
// // https://github.com/ampas/aces-core/blob/dev/lib/Lib.Academy.DisplayEncoding.ctl
// // https://www.itu.int/dms_pubrec/itu-r/rec/bt/R-REC-BT.2100-3-202502-I!!PDF-E.pdf
__DEVICE__ float Y_to_ST2084(float Y)
{

    // AWG4 LogC4 to P3 D65 ST2084のときにマイナスの値がResolveと一致しないため
    if(Y < 0){
        return 0.0f;
    }

    // E′ is the resulting non-linear signal (R', G', B') in the range [0:1]
    // FD, E, are as specified in the opto-optical transfer function
    // m1, m2, c1, c2, c3 are as specified in the electro-optical transfer function.


    float m1 =  2610.0f / 16384.0f; // ( 2610.0 / 4096.0 ) / 4.0;
    float m2 = 2523.0f / 4096.0f * 128.0f;
    float c2 = 2413.0f / 4096.0f * 32.0f;
    float c3 = 2392.0f / 4096.0f* 32.0f;
    float c1 = c3 - c2 +1.0f; // 3424.0 / 4096.0 or pq_c3 - pq_c2 + 1.0;
    float C = 10000.0f;

    // Note that this does NOT handle any of the signal range
    // considerations from 2084 - this returns full range (0 - 1)
    float L = Y / C;
    float Lm = _powf(L, m1);
    float N = (c1 + c2 * Lm) / (1.0f + c3 * Lm);
    float PQ = _powf(N, m2);
    return PQ;
}

__DEVICE__ float3 Y_to_ST2084_f3(float3 y){
    float3 pq;
    pq.x = Y_to_ST2084(y.x);
    pq.y = Y_to_ST2084(y.y);
    pq.z = Y_to_ST2084(y.z);

    return pq;
}


__DEVICE__ float ST2048_to_CV(float pq, float ref_luminance){
    float cv;
    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    // 10000nitsで割る = 10000nitsが1.0fになる。
    cv = ST2084_to_Y(pq) / ref_luminance;
    return cv;
}

__DEVICE__ float3 ST2048_to_CV_f3(float3 pq, float ref_luminance){
    float3 cv;
    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    
    // Rersolveの実装と合う
    cv.x = (ST2084_to_Y(_clampf(pq.x, 0.0f, 1.0f))) / ref_luminance;
    cv.y = (ST2084_to_Y(_clampf(pq.y, 0.0f, 1.0f))) / ref_luminance;
    cv.z = (ST2084_to_Y(_clampf(pq.z, 0.0f, 1.0f))) / ref_luminance;

    return cv;
}

// overload
__DEVICE__ float3 ST2048_to_CV_f3(float3 pq, float ref_luminance, float out_nits){
    float3 cv;


    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    cv.x = _fminf(ST2084_to_Y(_clampf(pq.x, 0.0f, 1.0f)),  out_nits) / ref_luminance;
    cv.y = _fminf(ST2084_to_Y(_clampf(pq.y, 0.0f, 1.0f)),  out_nits) / ref_luminance;
    cv.z = _fminf(ST2084_to_Y(_clampf(pq.z, 0.0f, 1.0f)),  out_nits) / ref_luminance;

    return cv;
}

__DEVICE__ float3 ST2048_to_CV_abs_f3(float3 pq, float ref_luminance){
    float3 cv;
    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    
    // Rersolveの実装と合う
    cv.x = (ST2084_to_Y(_fabs(_fminf(pq.x, 1.0f)))) / ref_luminance;
    cv.y = (ST2084_to_Y(_fabs(_fminf(pq.y, 1.0f)))) / ref_luminance;
    cv.z = (ST2084_to_Y(_fabs(_fminf(pq.z, 1.0f)))) / ref_luminance;

    return cv;
}


// EOTF
__DEVICE__ float CV_to_ST2048(float cv, float ref_luminance){
    float pq;
    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    pq = Y_to_ST2084(cv * ref_luminance);
    return pq;
}

__DEVICE__ float3 CV_to_ST2048_f3(float3 cv, float ref_luminance){
    float3 pq;
    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    pq.x = Y_to_ST2084(cv.x * ref_luminance) ;
    pq.y = Y_to_ST2084(cv.y * ref_luminance) ;
    pq.z = Y_to_ST2084(cv.z * ref_luminance) ;

    return pq;
}

// overload
__DEVICE__ float3 CV_to_ST2048_f3(float3 cv, float ref_luminance, float out_nits){
    float3 pq;
    // 

    // out_nitsの場合のST2084 pq値
    // ref_luminanceが100nitsだったら1.0fが 100nitsになるので
    float max_st2084 = Y_to_ST2084(out_nits);
    
    // out_nits pq値でclamp
    pq.x = _fminf(Y_to_ST2084(cv.x * ref_luminance), max_st2084) ;
    pq.y = _fminf(Y_to_ST2084(cv.y * ref_luminance), max_st2084) ;
    pq.z = _fminf(Y_to_ST2084(cv.z * ref_luminance), max_st2084) ;


    return pq;
}

__DEVICE__ float3 CV_to_ST2048_abs_f3(float3 cv, float ref_luminance){
    float3 pq;
    // 帰ってきたYのvalueを100nitsで割る = 100nitsが1.0fになる。
    pq.x = _fabs(Y_to_ST2084(cv.x * ref_luminance));
    pq.y = _fabs(Y_to_ST2084(cv.y * ref_luminance));
    pq.z = _fabs(Y_to_ST2084(cv.z * ref_luminance));

    return pq;
}





// https://www.itu.int/dms_pub/itu-r/opb/rep/R-REP-BT.2390-12-2025-PDF-E.pdf
// Conversion of PQ signal to HLG, as detailed in Section 7 of ITU-R BT.2390-0
__DEVICE__ float3 ST2084_to_HLG_1000nits_f3( float3 PQ, float ref_luminance, float system_gamma = 1.2f) 
{
    // ST.2084 EOTF (non-linear PQ to display light)
    float3 displayLinear = ST2084_to_Y_f3(PQ);

    // HLG Inverse EOTF (i.e. HLG inverse OOTF followed by the HLG OETF)
    // HLG Inverse OOTF (display linear to scene linear)
    float Y_d = 0.2627f *displayLinear.x + 0.6780f*displayLinear.y + 0.0593f*displayLinear.z;
    const float L_w = 1000.0f; //white point
    const float L_b = 0.0f; //black point
    const float alpha = (L_w-L_b);
    const float beta = L_b;
    // const float gamma = 1.2f; //system gamma
    const float gamma = system_gamma; //system gamma

    float3 sceneLinear;
    if (Y_d == 0.0f) { 
        /* This case is to protect against pow(0,-N)=Inf error. The ITU document
        does not offer a recommendation for this corner case. There may be a 
        better way to handle this, but for now, this works. 
        */ 
        sceneLinear.x = 0.0f;
        sceneLinear.y = 0.0f;
        sceneLinear.z = 0.0f;        
    } else {
        sceneLinear.x = _powf( (Y_d-beta)/alpha, (1.0f-gamma)/gamma) * ((displayLinear.x-beta)/alpha);
        sceneLinear.y = _powf( (Y_d-beta)/alpha, (1.0f-gamma)/gamma) * ((displayLinear.y-beta)/alpha);
        sceneLinear.z = _powf( (Y_d-beta)/alpha, (1.0f-gamma)/gamma) * ((displayLinear.z-beta)/alpha);
    }

    // HLG OETF (scene linear to non-linear signal value)
    const float a = 0.17883277f;
    const float b = 0.28466892f; // 1.-4.*a;
    const float c = 0.55991073f; // 0.5-a*log(4.*a);

    float3 HLG;
    if (sceneLinear.x <= 1.0f/12.0f) {
        HLG.x = _sqrtf(3.0f*sceneLinear.x);
    } else {
        HLG.x = a*_logf(12.0f*sceneLinear.x-b)+c;
    }
    if (sceneLinear.y <= 1.0f/12.0f) {
        HLG.y = _sqrtf(3.*sceneLinear.y);
    } else {
        HLG.y = a*_logf(12.0f*sceneLinear.y-b)+c;
    }
    if (sceneLinear.z <= 1.0f/12.0f) {
        HLG.z = _sqrtf(3.0f*sceneLinear.z);
    } else {
        HLG.z = a*_logf(12.0f*sceneLinear.z-b)+c;
    }

    return HLG;
}

// https://www.itu.int/dms_pub/itu-r/opb/rep/R-REP-BT.2390-12-2025-PDF-E.pdf
// Conversion of HLG to PQ signal, as detailed in Section 7 of ITU-R BT.2390-0
float3 HLG_to_ST2084_1000nits_f3( float3 HLG, float system_gamma = 1.2f) 
{
    const float a = 0.17883277;
    const float b = 0.28466892; // 1.-4.*a;
    const float c = 0.55991073; // 0.5-a*log(4.*a);

    const float L_w = 1000.;
    const float L_b = 0.;
    const float alpha = (L_w-L_b);
    const float beta = L_b;
    // const float gamma = 1.2;
    const float gamma = system_gamma;


    // HLG EOTF (non-linear signal value to display linear)
    // HLG to scene-linear
    float3 sceneLinear;
    if ( HLG.x >= 0.0f && HLG.x <= 0.5f) {
        sceneLinear.x = _powf(HLG.x,2.0f)/3.0f;
    } else {
        sceneLinear.x = (_expf((HLG.x-c)/a)+b)/12.0f;
    }        
    if ( HLG.y >= 0.0f && HLG.y <= 0.5f) {
        sceneLinear.y = _powf(HLG.y,2.0f)/3.0f;
    } else {
        sceneLinear.y = (_expf((HLG.y-c)/a)+b)/12.0f;
    }        
    if ( HLG.z >= 0.0f && HLG.z <= 0.5f) {
        sceneLinear.z = _powf(HLG.z,2.0f)/3.0f;
    } else {
        sceneLinear.z = (_expf((HLG.z-c)/a)+b)/12.0f;
    }        
    
    float Y_s = 0.2627f*sceneLinear.x + 0.6780f*sceneLinear.y + 0.0593f*sceneLinear.z;

    // Scene-linear to display-linear
    float3 displayLinear;
    displayLinear.x = alpha * _powf( Y_s, gamma-1.0f) * sceneLinear.x + beta;
    displayLinear.y = alpha * _powf( Y_s, gamma-1.0f) * sceneLinear.y + beta;
    displayLinear.z = alpha * _powf( Y_s, gamma-1.0f) * sceneLinear.z + beta;
        
    // ST.2084 Inverse EOTF
    float3 PQ = Y_to_ST2084_f3( displayLinear);

    return PQ;
}


__DEVICE__ float3 CV_to_HLG_f3(float3 cv, float ref_luminance, float system_gamma){

    float3 pq = CV_to_ST2048_f3(cv, ref_luminance);

    float3 HLG = ST2084_to_HLG_1000nits_f3(pq, ref_luminance, system_gamma);
    return HLG;
}


// わずかに暗部がまだ違う。
__DEVICE__ float3 DCDM_to_Lin_f3( float3 XYZp) {
    float3 XYZ;
    XYZ.x = Gamma26_to_Lin(XYZp.x) * (52.37f/48.0f);
    XYZ.y = Gamma26_to_Lin(XYZp.y) * (52.37f/48.0f);
    XYZ.z = Gamma26_to_Lin(XYZp.z) * (52.37f/48.0f);
    // XYZ.x = _powf(XYZp.x, 2.6f) * (52.37f/48.0f);
    // XYZ.y = _powf(XYZp.y, 2.6f) * (52.37f/48.0f);
    // XYZ.z = _powf(XYZp.z, 2.6f) * (52.37f/48.0f);
    return XYZ;
}


__DEVICE__ float3 Lin_to_DCDM_f3( float3 XYZ) {
    float3 XYZp;
    XYZp.x = Lin_to_Gamma26( (48.0f/52.37f) * XYZ.x);
    XYZp.y = Lin_to_Gamma26( (48.0f/52.37f) * XYZ.y);
    XYZp.z = Lin_to_Gamma26( (48.0f/52.37f) * XYZ.z);
    return XYZp;
}



    
// https://www.dropbox.com/scl/fi/n4ytf9y8lniuzn7lnpg91/logandtoe.pdf?rlkey=8oezdlcti1s9qz7ng1tbgjmjs&e=2&dl=0
__DEVICE__ float PhantomLog1_to_Lin(float PhantomLog1){

    float a = 0.182f;
    float b = 30.0f;
    float d = 0.0f;
    float s = 16.0f;

    // float c = 0.011375f;
    float c = a / s - d / b;

    // float e = 0.377675f;
    float e = s * c - a * _logf(b * c + d);
    // 0.3776754677119001


    float lin;

    // float PhantomLog1_EI = 1.8f;

    if(PhantomLog1 <= c * s){
        lin = PhantomLog1 *(1.0f/ s);
    }
    else{
        lin = (_expf((PhantomLog1 - e)/(a)) - d)/(b);
    }
    // lin = lin *_powf(2.0f, PhantomLog1_EI);
    return lin;
}

__DEVICE__ float3 PhantomLog1_to_Lin_f3(float3 PhantomLog1){
    float3 lin;
    lin.x = PhantomLog1_to_Lin(PhantomLog1.x);
    lin.y = PhantomLog1_to_Lin(PhantomLog1.y);
    lin.z = PhantomLog1_to_Lin(PhantomLog1.z);
    return lin;
}





// https://www.dropbox.com/scl/fi/n4ytf9y8lniuzn7lnpg91/logandtoe.pdf?rlkey=8oezdlcti1s9qz7ng1tbgjmjs&e=2&dl=0
__DEVICE__ float Lin_to_PhantomLog1(float lin){
    // abcdes
    // Log1 0.182 30.0 0.011375 0.0 0.377675 16.0

    float a = 0.182f;
    float b = 30.0f;
    float d = 0.0f;
    float s = 16.0f;

    // float c = 0.011375f;
    float c = a / s - d / b;

    // float e = 0.377675f;
    float e = s * c - a * _logf(b * c + d);

    float PhantomLog1;
    // float log1_EI = 1.8;
    if(lin <= c){
        PhantomLog1 = (lin) * s;

    }
    else{
        PhantomLog1 = a * _logf(b * lin + d) + e;
    }
    

    return PhantomLog1;
}

__DEVICE__ float3 Lin_to_PhantomLog1_f3(float3 lin){
    float3 PhantomLog1;
    PhantomLog1.x = Lin_to_PhantomLog1(lin.x);
    PhantomLog1.y = Lin_to_PhantomLog1(lin.y);
    PhantomLog1.z = Lin_to_PhantomLog1(lin.z);
    return PhantomLog1;
}

__DEVICE__ float PhantomLog2_to_Lin(float PhantomLog2){

    // Log2 0.158 30.0 0.004938 0.0 0.459732 32.0
    float a = 0.158f;
    float b = 30.0f;
    float d = 0.0f;
    float s = 32.0f;

    // float c = 0.004938f;
    float c = a / s - d / b;

    // float e = 0.459732f;
    float e = s * c - a * _logf(b * c + d);


    float lin;
    if(PhantomLog2 <= c * s){
        lin = PhantomLog2 *(1.0f/ s);
    }
    else{
        lin = (_expf((PhantomLog2 - e)/(a)) - d)/(b);
    }
    return lin;
}

__DEVICE__ float3 PhantomLog2_to_Lin_f3(float3 PhantomLog2){
    float3 lin;
    lin.x = PhantomLog2_to_Lin(PhantomLog2.x);
    lin.y = PhantomLog2_to_Lin(PhantomLog2.y);
    lin.z = PhantomLog2_to_Lin(PhantomLog2.z);
    return lin;
}

// https://www.dropbox.com/scl/fi/n4ytf9y8lniuzn7lnpg91/logandtoe.pdf?rlkey=8oezdlcti1s9qz7ng1tbgjmjs&e=2&dl=0
__DEVICE__ float Lin_to_PhantomLog2(float lin){
    
    float a = 0.158f;
    float b = 30.0f;
    float d = 0.0f;
    float s = 32.0f;

    // float c = 0.004938f;
    float c = a / s - d / b;

    // float e = 0.459732f;
    float e = s * c - a * _logf(b * c + d);
    
    float PhantomLog2;
    // float log1_EI = 1.8;
    if(lin <= c){
        PhantomLog2 = (lin) * s;
    }
    else{
        PhantomLog2 = a * _logf(b * lin + d) + e;
    }
    

    return PhantomLog2;
}

__DEVICE__ float3 Lin_to_PhantomLog2_f3(float3 lin){
    float3 PhantomLog2;
    PhantomLog2.x = Lin_to_PhantomLog2(lin.x);
    PhantomLog2.y = Lin_to_PhantomLog2(lin.y);
    PhantomLog2.z = Lin_to_PhantomLog2(lin.z);
    return PhantomLog2;
}

__DEVICE__ float PhantomGamma22_to_Lin(float PhantomGamma22){
    
    float G = 2.2f;
    float T = 1.0f;
    float gamma = (1.0f)/(1.0f + 1.19f * (G - 1.0f));
    float epsilon = 0.02f * T;
    
    float lin;

    lin = (_powf(PhantomGamma22 * (_powf(1.0f + epsilon, gamma) - _powf(epsilon, gamma)) + _powf(epsilon, gamma), (1/gamma))) - epsilon;

    return lin;
}

__DEVICE__ float3 PhantomGamma22_to_Lin_f3(float3 PhantomGamma22){
    float3 lin;
    lin.x = PhantomGamma22_to_Lin(PhantomGamma22.x);
    lin.y = PhantomGamma22_to_Lin(PhantomGamma22.y);
    lin.z = PhantomGamma22_to_Lin(PhantomGamma22.z);
    return lin;
}

// https://www.dropbox.com/scl/fi/n4ytf9y8lniuzn7lnpg91/logandtoe.pdf?rlkey=8oezdlcti1s9qz7ng1tbgjmjs&e=2&dl=0
__DEVICE__ float Lin_to_PhantomGamma22(float lin){
    
    float G = 2.2f;
    float T = 1.0f;
    float gamma = (1.0f)/(1.0f + 1.19f * (G - 1.0f));
    float epsilon = 0.02f * T;
    
    float PhantomGamma22;

    PhantomGamma22 = (_powf(lin + epsilon, gamma) - _powf(epsilon, gamma))/(_powf(1+epsilon, gamma) - _powf(epsilon, gamma));
    

    return PhantomGamma22;
}

__DEVICE__ float3 Lin_to_PhantomGamma22_f3(float3 lin){
    float3 PhantomGamma22;
    PhantomGamma22.x = Lin_to_PhantomGamma22(lin.x);
    PhantomGamma22.y = Lin_to_PhantomGamma22(lin.y);
    PhantomGamma22.z = Lin_to_PhantomGamma22(lin.z);
    return PhantomGamma22;
}


// https://pro-av.panasonic.net/en/cinema_camera_varicam_eva/support/pdf/VARICAM_V-Log_V-Gamut.pdf
__DEVICE__ float VLog_to_Lin(float vlog){
    float lin;

    float cut2 = 0.181f;

    float b = 0.00873f;
    float c = 0.241514f;
    float d = 0.598206f;



    if(vlog < cut2){
        lin = (vlog - 0.125f) / 5.6f;
    }
    else{
        lin = _powf(10.0f, ((vlog - d) / c)) - b;
    }

    return lin;
}

__DEVICE__ float3 VLog_to_Lin_f3(float3 vlog){
    float3 lin;
    lin.x = VLog_to_Lin(vlog.x);
    lin.y = VLog_to_Lin(vlog.y);
    lin.z = VLog_to_Lin(vlog.z);
    return lin;

}


// https://pro-av.panasonic.net/en/cinema_camera_varicam_eva/support/pdf/VARICAM_V-Log_V-Gamut.pdf
__DEVICE__ float Lin_to_VLog(float lin){
    float vlog;

    float cut1 = 0.01f;
    float b = 0.00873f;
    float c = 0.241514f;
    float d = 0.598206f;

    if(lin < cut1){
        vlog = 5.6f * lin + 0.125f;
    }else{
        vlog = c * _log10f(lin + b) + d;
    }

   return vlog;
}

__DEVICE__ float3 Lin_to_VLog_f3(float3 lin){
    float3 vlog;
    
    vlog.x = Lin_to_VLog(lin.x);
    vlog.y = Lin_to_VLog(lin.y);
    vlog.z = Lin_to_VLog(lin.z);
    return vlog;

}


// https://github.com/imageworks/OpenColorIO-Configs/blob/master//nuke-default/make.py
// https://docs.acescentral.com/clf/specification/#appendix-cineon-style
__DEVICE__ float CineonFilmLog_to_Lin(float cineonfilmlog){

    float lin;

    // https://community.acescentral.com/t/cineon-film-scans/4058/4
    //   - !<NamedTransform>
    // name: Cineon Log to Lin
    // aliases: [ Cineon ]
    // family: Input/File-io
    // description: |
    //   Traditional Cineon-style log-to-lin with RefWhite=695, RefBlack=95, Gamma=0.6
    // transform: !<LogAffineTransform>
    //   log_side_slope:  0.293255131965
    //   log_side_offset: 0.669599217986
    //   lin_side_slope:  0.989202248377
    //   lin_side_offset: 0.010797751623
    //   base: 10
    //   direction: inverse


    float cineonBlackOffset = _exp10f((95.0f - 685.0f)/300.0f);

    lin = (_exp10f((1023.0f * cineonfilmlog - 685.0f) / 300.0f) - cineonBlackOffset) / (1.0f - cineonBlackOffset);

    return lin;
   

}
__DEVICE__ float3 CineonFilmLog_to_Lin_f3(float3 cineonfilmlog){
    float3 lin;
    lin.x = CineonFilmLog_to_Lin(cineonfilmlog.x);
    lin.y = CineonFilmLog_to_Lin(cineonfilmlog.y);
    lin.z = CineonFilmLog_to_Lin(cineonfilmlog.z);

    return lin;
}

// https://github.com/colour-science/colour/blob/develop/colour/models/rgb/transfer_functions/cineon.py
__DEVICE__ float Lin_to_CineonFilmLog(float lin){

    float cineonfilmlog;

    float cineonBlackOffset = _exp10f((95.0f - 685.0f)/300.0f);

    cineonfilmlog = (685.0f + 300.0f * _log10f(lin * (1.0f - cineonBlackOffset) + cineonBlackOffset)) / 1023.0f;

    return cineonfilmlog;
   

}

__DEVICE__ float3 Lin_to_CineonFilmLog_f3(float3 lin){
    float3 cineonfilmlog;
    
    cineonfilmlog.x = Lin_to_CineonFilmLog(lin.x);
    cineonfilmlog.y = Lin_to_CineonFilmLog(lin.y);
    cineonfilmlog.z = Lin_to_CineonFilmLog(lin.z);
    return cineonfilmlog;

}

//ACES_cinlog.flspace
__DEVICE__ float Baselight_CineonFilmLog_to_Lin(float baselight_cineonfilmlog){
    float lin;
     // val.r = val.r < 0.0926837 ? (val.r-0.0926837)/11.68432 : exp(min((val.r-0.6682185)/0.1273591,86.4))-0.0109;

    if(baselight_cineonfilmlog < 0.0926837f){
        lin = (baselight_cineonfilmlog - 0.0926837f) / 11.68432f;

    }
    else{
        lin = _expf(min((baselight_cineonfilmlog - 0.6682185f) / 0.1273591f, 86.4f))-0.0109f;
    }
    
    return lin;
}

__DEVICE__ float3 Baselight_CineonFilmLog_to_Lin_f3(float3 baselight_cineonfilmlog){
    float3 lin;
    lin.x = Baselight_CineonFilmLog_to_Lin(baselight_cineonfilmlog.x);
    lin.y = Baselight_CineonFilmLog_to_Lin(baselight_cineonfilmlog.y);
    lin.z = Baselight_CineonFilmLog_to_Lin(baselight_cineonfilmlog.z);

    return lin;
}

__DEVICE__ float Lin_to_Baselight_CineonFilmLog(float lin){
    float baselight_cineonfilmlog;
    // val.r = val.r < 0.0 ? val.r*11.68432+0.0926837 : 0.6682185+0.1273591*log(val.r+0.0109);

    if(lin < 0.0f){
        baselight_cineonfilmlog = lin * 11.68432f + 0.0926837f;
    }
    else{
        baselight_cineonfilmlog = 0.6682185f + 0.1273591f * _logf(lin + 0.0109f);
    }

    return baselight_cineonfilmlog;
}

__DEVICE__ float3 Lin_to_Baselight_CineonFilmLog_f3(float3 lin){
    float3 baselight_cineonfilmlog;
    
    baselight_cineonfilmlog.x = Lin_to_Baselight_CineonFilmLog(lin.x);
    baselight_cineonfilmlog.y = Lin_to_Baselight_CineonFilmLog(lin.y);
    baselight_cineonfilmlog.z = Lin_to_Baselight_CineonFilmLog(lin.z);

    return baselight_cineonfilmlog;

}


// __DEVICE__ float Lin_to_CineonFilmLog(float lin, float refwhite_10bit = 695.0f, float refblack_10bit = 95.0f, float gamma=0.6f){
//     float cineonfilmlog;

//     // float range = 0.002f * 1023.0f;
//     // float multFactor = range / gamma;
//     // float gain = ()/();

    

// }


// https://antlerpost.com/colour-spaces/FilmLight.html

__DEVICE__ float Lin_to_TLog(float lin){
    float TLog;

    // float y = A + B * _logf(x + C);

    float w = 128.0f;//the value x at y = 1
    float g = 16.0f;//the gradient at x = 0
    float o = 0.075f;//the yvalue at x = 0

    float b = 1.0f / (0.7107f + 1.2359f * _logf(w * g));
    float gs = g / (1.0 - o);
    float C = b/gs;
    float a = 1.0f - b * _logf(w + C);
    float y0 = a + b * _logf(C);
    float s = (1.0f - o)/(1.0f - y0);
    float A = 1.0f + (a - 1.0f) * s;
    float B = b * s;
    float G = gs * s;


    if(lin < 0.0f){
        TLog = G * lin + o;

    }
    else{
        TLog = _logf(lin + C) * B + A;
    }
    
    return TLog;
}

__DEVICE__ float3 Lin_to_TLog_f3(float3 lin){
    float3 TLog;
    
    TLog.x = Lin_to_TLog(lin.x);
    TLog.y = Lin_to_TLog(lin.y);
    TLog.z = Lin_to_TLog(lin.z);

    return TLog;

}

// https://antlerpost.com/colour-spaces/FilmLight.html
__DEVICE__ float TLog_to_Lin(float TLog){
    float lin;

    // float y = A + B * _logf(x + C);

    float w = 128.0f;//the value x at y = 1
    float g = 16.0f;//the gradient at x = 0
    float o = 0.075f;//the yvalue at x = 0
    
    float b = 1.0f / (0.7107f + 1.2359f * _logf(w * g));
    float gs = g / (1.0 - o);
    float C = b/gs;
    float a = 1.0f - b * _logf(w + C);
    float y0 = a + b * _logf(C);
    float s = (1.0f - o)/(1.0f - y0);
    float A = 1.0f + (a - 1.0f) * s;
    float B = b * s;
    float G = gs * s;


    if(TLog < o){
        lin = (TLog - o)/(G);

    }
    else{
        lin = _expf((TLog-A)/(B)) - C;
    }
    
    return lin;
}

__DEVICE__ float3 TLog_to_Lin_f3(float3 TLog){
    float3 lin;
    
    lin.x = TLog_to_Lin(TLog.x);
    lin.y = TLog_to_Lin(TLog.y);
    lin.z = TLog_to_Lin(TLog.z);

    return lin;

}


// https://www.mi.com/global/product/aces/
__DEVICE__ float Lin_to_Mi_Log(float lin){
    float Mi_Log;

    float R0 = -0.09023729f;
    float Rt = 0.01974185f;
    float c = 18.10531998f;
    float gamma = 0.09271529f;
    float beta = 0.01384578f;
    float sigma = 0.67291850f;

    if(lin >= Rt){
        Mi_Log = gamma * _log2f(lin + beta) + sigma;
    }
    else if(R0 <= lin && lin < Rt){
        Mi_Log = c * _powf(lin - R0,2.0f);
    }
    else{
        Mi_Log = 0.0f;
    }


    return Mi_Log;
}

__DEVICE__ float3 Lin_to_Mi_Log_f3(float3 lin){
    float3 Mi_Log;
    
    Mi_Log.x = Lin_to_Mi_Log(lin.x);
    Mi_Log.y = Lin_to_Mi_Log(lin.y);
    Mi_Log.z = Lin_to_Mi_Log(lin.z);

    return Mi_Log;

}

// https://www.mi.com/global/product/aces/
__DEVICE__ float Mi_Log_to_Lin(float Mi_Log){
    float lin;

    float R0 = -0.09023729f;
    float Rt = 0.01974185f;
    float c = 18.10531998f;
    float gamma = 0.09271529f;
    float beta = 0.01384578f;
    float sigma = 0.67291850f;

    float Pt = c * _powf(Rt - R0,2.0f);

    if(Mi_Log >= Pt){
        lin = _powf(2.0f,(Mi_Log - sigma) / gamma) - beta;
    }
    else if(0.0f <= Mi_Log && Mi_Log < Pt){
        lin = _sqrtf(Mi_Log / c) + R0;
    }
    else{
        lin = R0;
    }

    return lin;
}


__DEVICE__ float3 Mi_Log_to_Lin_f3(float3 Mi_Log){
    float3 lin;
    
    lin.x = Mi_Log_to_Lin(Mi_Log.x);
    lin.y = Mi_Log_to_Lin(Mi_Log.y);
    lin.z = Mi_Log_to_Lin(Mi_Log.z);

    return lin;

}




// //------------------------------------------------





// //------------------------------------------------


#endif	// _KO_CST_
