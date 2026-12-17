#ifndef BASE_MATH_H
#define BASE_MATH_H


// Constants

#define PiF32                       (3.1415926535897f)
#define OneOverSquareRootOfTwoPiF32 (0.3989422804f)
#define EulersNumberF32             (2.7182818284590452353602874713527f)

#define PiF64                       (3.1415926535897)
#define OneOverSquareRootOfTwoPiF64 (0.3989422804)
#define EulersNumberF64             (2.7182818284590452353602874713527)

//~ Vector Types

typedef union Vec2F32 Vec2F32;
union Vec2F32
{
	struct
	{
		F32 x;
		F32 y;
	};
  struct
  {
    F32 s;
    F32 t;
  };
	F32 v[2];
  
	/* #if LANG_CPP */
	/* 	inline F32 &operator[](S32 index) { return v[index]; } */
	/* 	inline const F32 &operator[](S32 index) const { return v[index]; } */
  
	/* 	inline Vec2F32 &operator*=(F32 a); */
	/* 	inline Vec2F32 &operator+=(Vec2F32 a); */
	/* #endif */
  
};

typedef union Vec2S64 Vec2S64;
union Vec2S64
{
	struct
	{
		S64 x;
		S64 y;
	};
	S64 v[2];
};


typedef union Vec2S32 Vec2S32;
union Vec2S32
{
	struct
	{
		S32 x;
		S32 y;
	};
	S32 v[2];
};

typedef union Vec2S16 Vec2S16;
union Vec2S16
{
	struct
	{
		S16 x;
		S16 y;
	};
	S16 v[2];
};


// 3-Vectors

typedef union Vec3F32 Vec3F32;
union Vec3F32
{
	struct
	{
		F32 x;
		F32 y;
		F32 z;
	};
	struct
	{
		F32 r;
		F32 g;
		F32 b;
	};
	struct
	{
		Vec2F32 xy;
		F32 _z0;
	};
	struct
	{
		F32 _x0;
		Vec2F32 yz;
    
	};
	F32 v[3];
  
	/* #if LANG_CPP */
	/* 	inline F32 &operator[](S32 index) { return v[index]; } */
	/* 	inline const F32 &operator[](S32 index) const { return v[index]; } */
	/* #endif */
};

typedef union Vec3S32 Vec3S32;
union Vec3S32
{
	struct
	{
		S32 x;
		S32 y;
		S32 z;
	};
	struct
	{
		Vec2S32 xy;
		S32 _z0;
	};
	S32 v[3];
};



// 4-Vectors

typedef union Vec4F32 Vec4F32;
union Vec4F32
{
	struct
	{
		F32 x;
		F32 y;
		F32 z;
		F32 w;
	};
	struct
	{
		Vec2F32 xy;
		Vec2F32 zw;
	};
	struct
	{
		Vec3F32 xyz;
		F32 _z0;
	};
	struct
	{
		F32 _x0;
		Vec3F32 yzw;
	};
	F32 v[4];
  F32 elements[4];
};

typedef union Vec4S32 Vec4S32;
union Vec4S32
{
	struct
	{
		S32 x;
		S32 y;
		S32 z;
		S32 w;
	};
	struct
	{
		Vec2S32 xy;
		Vec2S32 zw;
	};
	struct
	{
		Vec3S32 xyz;
		S32 _w0;
	};
	struct
	{
		S32 _x0;
		Vec3S32 yzw;
	};
	S32 v[4];
};



//~ Matrix Types

typedef struct Mat3x3F32 Mat3x3F32;
struct Mat3x3F32
{
	F32 elements[3][3];
};

typedef struct Mat4x4F32 Mat4x4F32;
struct Mat4x4F32
{
	F32 elements[4][4];
};


//~ Quaternion Types
typedef union QuatF32 QuatF32;
union QuatF32
{
  Vec4F32 xyzw;
  struct
  {
    Vec3F32 xyz;
    F32 w;
  };
  struct
  {
    Vec2F32 xy;
    Vec2F32 zw;
  };
  struct
  {
    F32 x;
    F32 yzw;
  };
  struct
  {
    F32 _x;
    F32 y;
    F32 z;
    F32 _w;
  };
  F32 elements[4];
};



//~ Matrix Constructors
internal Mat3x3F32 MakeMat3x3F32(F32 d);
internal Mat3x3F32 MakeTranslate3x3F32(Vec2F32 translation);
internal Mat3x3F32 MakeScale3x3F32(Vec2F32 scale);
internal Mat3x3F32 MakeRotate3x3F32(F32 turns);


internal Mat4x4F32 MakeMat4x4F32(F32 d);
internal Mat4x4F32 MakeTranslate4x4F32(Vec3F32 translation);
internal Mat4x4F32 MakeScale4x4F32(Vec3F32 scale);
internal Mat4x4F32 MakePerspective4x4F32(F32 fov, F32 aspect_ratio, F32 near_z, F32 far_z);
internal Mat4x4F32 MakeOrthographic4x4F32(F32 left, F32 right, F32 bottom, F32 top, F32 near_z, F32 far_z);
internal Mat4x4F32 MakeLookAt4x4F32(Vec3F32 eye, Vec3F32 center, Vec3F32 up);
internal Mat4x4F32 MakeRotate4x4F32(Vec3F32 axis, F32 turns);


// Matrix Ops

internal Mat3x3F32 Mul3x3F32(Mat3x3F32 a, Mat3x3F32 b);
internal Mat3x3F32 Scale3x3F32(Mat3x3F32 m, F32 scale);
internal Mat4x4F32 Mul4x4F32(Mat4x4F32 a, Mat4x4F32 b);
internal Mat4x4F32 Scale4x4F32(Mat4x4F32 m, F32 scale);
internal Mat4x4F32 Inverse4x4F32(Mat4x4F32 m);

//- Quaternion Constructors 
internal QuatF32 MakeQuatF32(F32 x, F32 y, F32 z, F32 w);
internal QuatF32 QuatFromAxisAngleF32(Vec3F32 axis, F32 angle);

//- Quaternion Ops 

internal QuatF32 AddQF32(QuatF32 a, QuatF32 b);
internal QuatF32 SubQF32(QuatF32 a, QuatF32 b);
internal QuatF32 MulQF32(QuatF32 a, QuatF32 b);
internal QuatF32 ScaleQF32(QuatF32 a, F32 scale);
internal QuatF32 NormalizeQF32(QuatF32 q);
internal QuatF32 MixQF32(QuatF32 a, QuatF32 b, F32 t);
internal F32     DotQF32(QuatF32 a, QuatF32 b);
internal Mat4x4F32 Mat4x4FromQuatF32(QuatF32 q);


//~ Range Types

// Range1 Types
typedef union Range1U8 Range1U8;
union Range1U8
{
	struct
	{
		U8 min;
		U8 max;
	};
	U8 v[2];
};


typedef union Range1U16 Range1U16;
union Range1U16
{
	struct
	{
		U16 min;
		U16 max;
	};
	U16 v[2];
};


typedef union Range1U32 Range1U32;
union Range1U32
{
	struct
	{
		U32 min;
		U32 max;
	};
	U32 v[2];
};


typedef union Range1U64 Range1U64;
union Range1U64
{
	struct
	{
		U64 min;
		U64 max;
	};
	U64 v[2];
};

typedef union Range1S32 Range1S32;
union Range1S32
{
	struct
	{
		S32 min;
		S32 max;
	};
	S32 v[2];
};


typedef union Range1S64 Range1S64;
union Range1S64
{
	struct
	{
		S64 min;
		S64 max;
	};
	S64 v[2];
};



typedef union Range1F32 Range1F32;
union Range1F32
{
	struct
	{
		F32 min;
		F32 max;
	};
	F32 v[2];
};


typedef union Range1F64 Range1F64;
union Range1F64
{
	struct
	{
		F64 min;
		F64 max;
	};
	F64 v[2];
};

// Range2 Types

typedef union Range2S16 Range2S16;
union Range2S16
{
	struct
	{
		S16 x0;
		S16 y0;
		S16 x1;
		S16 y1;
	};
	struct
	{
		Vec2S16 min;
		Vec2S16 max;
	};
};


typedef union Range2S32 Range2S32;
union Range2S32
{
	struct
	{
		S32 x0;
		S32 y0;
		S32 x1;
		S32 y1;
	};
	struct
	{
		Vec2S32 min;
		Vec2S32 max;
	};
};

typedef union Range2F32 Range2F32;
union Range2F32
{
	struct
	{
		Vec2F32 min;
		Vec2F32 max;
	};
	struct
	{
		Vec2F32 p0;
		Vec2F32 p1;
	};
	struct
	{
		F32 x0;
		F32 y0;
		F32 x1;
		F32 y1;
	};
	Vec2F32 v[2];
};


//~ Base Math Ops

#define RadFromTurnsF32(v)	((v) * (2*PiF32))
#define TurnsFromRadF32(v)	((v) / (2*PiF32))
#define TurnsFromDegF32(v)  ((v) / (360.0f))
#define RadFromDegF32(v)    (RadFromTurnsF32(TurnsFromDegF32(v)))

#define SqrtF32(v)		sqrtf(v)

#define SinF32(v)			sinf(v)
#define CosF32(v)			cosf(v)
#define TanF32(v)			tanf(v)
#define ArcSinF32(v)	asinf(v)
#define ArcCosF32(v)	acosf(v)
#define ArcTanF32(v)	atanf(v)
#define ArcTan2F32(y, x) atan2f((y), (x))

#define CbrtF32(v)		cbrtf(v)
#define PowF32(b, e)	powf((b), (e))
#define CeilF32(v)		ceilf(v)
#define FloorF32(v)		floorf(v)
#define RoundF32(v)		roundf(v)
#define SqrtF64(v)		sqrt(v)
#define CbrtF64(v)		cbrt(v)
#define PowF64(b, e)	pow((b), (e))
#define CeilF64(v)		ceil(v)
#define FloorF64(v)		floor(v)
#define RoundF64(v)		round(v)
#define ModF32(x, y)	fmodf(x, y)

#define ABS(a) ((a) > 0 ? (a) : -(a))
#define MOD(a, m) (((a) % (m)) >= 0 ? ((a) % (m)) : (((a) % (m)) + (m)))
#define SQUARE(x) ((x) * (x))


internal F32 Mix1F32(F32 a, F32 b, F32 t);

//~ Inline Funcions
internal inline F32 InvSqrtF32(F32 value);
internal inline F32 AbsF32(F32 f);

//~ Vector Ops


//~ VECTOR 2

//- F32
internal Vec2F32 	V2F32(F32 x, F32 y);
internal Vec2F32 	Add2F32(Vec2F32 a, Vec2F32 b);
internal Vec2F32 	Sub2F32(Vec2F32 a, Vec2F32 b);
internal Vec2F32 	Mul2F32(Vec2F32 a, Vec2F32 b);
internal Vec2F32 	Div2F32(Vec2F32 a, Vec2F32 b);
internal Vec2F32 	Scale2F32(Vec2F32 a, F32 b);
internal F32			Dot2F32(Vec2F32 a, Vec2F32 b);
internal F32 			LengthSquared2F32(Vec2F32 v);
internal F32 			Length2F32(Vec2F32 v);
internal Vec2F32	Normalized2F32(Vec2F32 v);
internal Vec2F32	Mix2F32(Vec2F32 a, Vec2F32 b, F32 t);

internal Vec2F32 Div2F32_F32(Vec2F32 a, F32 b);

//- F64 TODO:
//- S16 TODO:
//- S32 TODO:
//- S64 TODO:

//~ VECTOR 3

//- F32
internal Vec3F32 	V3F32(F32 x, F32 y, F32 z);
internal Vec3F32 	Add3F32(Vec3F32 a, Vec3F32 b);
internal Vec3F32 	Sub3F32(Vec3F32 a, Vec3F32 b);
internal Vec3F32	Mul3F32(Vec3F32 a, Vec3F32 b);
internal Vec3F32	Div3F32(Vec3F32 a, Vec3F32 b);
internal Vec3F32 	Scale3F32(Vec3F32 a, F32 b);
internal F32 			Dot3F32(Vec3F32 a, Vec3F32 b);
internal F32 			LengthSquared3F32(Vec3F32 v);
internal F32 			Length3F32(Vec3F32 v);
internal Vec3F32 	Normalized3F32(Vec3F32 v);
internal Vec3F32 Cross3F32(Vec3F32 a, Vec3F32 b);

internal Vec3F32 Div3F32_F32(Vec3F32 a, F32 b);

//- F64 TODO:
//- S16 TODO:
//- S32 TODO:
//- S64 TODO:

//~ VECTOR 4

//- F32
internal Vec4F32 	V4F32(F32 x, F32 y, F32 z, F32 w);
internal Vec4F32 	Add4F32(Vec4F32 a, Vec4F32 b);
internal Vec4F32 	Sub4F32(Vec4F32 a, Vec4F32 b);
internal Vec4F32 	Mul4F32(Vec4F32 a, Vec4F32 b);
internal Vec4F32 	Div4F32(Vec4F32 a, Vec4F32 b);
internal Vec4F32 	Scale4F32(Vec4F32 a, F32 b);
internal F32 			Dot4F32(Vec4F32 a, Vec4F32 b);
internal F32 			LengthSquared4F32(Vec4F32 v);
internal F32 			Length4F32(Vec4F32 v);
internal Vec4F32 	Normalized4F32(Vec4F32 v);


internal Vec4F32 Div4F32_F32(Vec4F32 a, F32 b);

//- F64 TODO:
//- S16 TODO:
//- S32 TODO:
//- S64 TODO:


internal B8 EqualV2(Vec2F32 a, Vec2F32 b);
internal B8 EqualV3(Vec3F32 a, Vec3F32 b);
internal B8 EqualV4(Vec4F32 a, Vec4F32 b);




// Range Ops

// Range1 U8
internal Range1U8 range_1u8(U8 min, U8 max);
internal U8 dim_1u8(Range1U8 r);

// Range1 U16
internal Range1U16 range_1u16(U16 min, U16 max);
internal U16 dim_1u16(Range1U16 r);

// Range1 U32
internal Range1U32 range_1u32(U32 min, U32 max);
internal U32 dim_1u32(Range1U32 r);

// Range1 U64
internal Range1U64 range_1u64(U64 min, U64 max);
internal U64 dim_1u64(Range1U64 r);

#define r1u8(min, max)	range_1u8((min), (max))
#define r1u16(min, max) range_1u16((min), (max))
#define r1u32(min, max) range_1u32((min), (max))
#define r1u64(min, max) range_1u64((min), (max))


//- @Range1F32 
internal Range1F32 R1F32(F32 min, F32 max);
internal F32       Dim1F32(Range1F32 r);
internal F32       Center1F32(Range1F32 r);
internal B32       Contains1F32(Range1F32 r, F32 v);

//- @Range2F32 
internal Range2F32 R2F32(Vec2F32 min, Vec2F32 max);
internal Vec2F32   Dim2F32(Range2F32 r);
internal Vec2F32   Center2F32(Range2F32 r);
internal B32       Contains2F32(Range2F32 r, Vec2F32 v);
internal Range2F32 Shift2F32(Range2F32 r, Vec2F32 v);
internal Range2F32 Pad2F32(Range2F32 r, F32 p);

#define R2F32P(x0 ,y0, x1, y1) R2F32(V2F32((x0), (y0)), V2F32((x1), (y1)))
#define R2F32Rect(x, y, w, h) R2F32P((x), (y), ((x)+(w)), ((y)+(h)))  


// Color Operations TODO(seppo) Impl:

// hsv <-> rgb
internal Vec3F32 HSVFromRGB(Vec3F32 rgb);
internal Vec3F32 RGBFromHSV(Vec3F32 hsv);
internal Vec4F32 HSVAFromRGBA(Vec4F32 rgba);
internal Vec4F32 RGBAFromHSVA(Vec3F32 hsva);

// srgb <-> linear
internal Vec3F32 linear_from_srgb(Vec3F32 srgb);
internal Vec3F32 srgb_from_linear(Vec3F32 linear);
internal Vec4F32 linear_from_srgba(Vec4F32 srgba);
internal Vec4F32 srgba_from_linear(Vec4F32 linear);

// oklab <-> linear

internal Vec3F32 oklab_from_linear(Vec3F32 linear);
internal Vec3F32 linear_from_oklab(Vec3F32 oklab);
internal Vec4F32 oklab_from_lineara(Vec4F32 lineara);
internal Vec4F32 lineara_from_oklab(Vec4F32 oklab);

// rgba <-> u32
internal U32			HexU32FromRGBA(Vec4F32 rgba);
internal Vec4F32	RGBAFromHexU32(U32 hex);


#define RGBAFromU32_LitComp(h) { (((h)&0xff000000)>>24)/255.f, (((h)&0x00ff0000)>>16)/255.f, (((h)&0x0000ff00)>> 8)/255.f, (((h)&0x000000ff)>> 0)/255.f }

#if !BASE_DISABLE_OMITTED_BASE_TYPES


// types
typedef Vec2F32 Vec2;
typedef Vec3F32 Vec3;
typedef Vec4F32 Vec4;

typedef Mat3x3F32 Mat3x3;
typedef Mat4x4F32 Mat4x4;


// constructors 

#define V2(x, y)					V2F32((x), (y))
#define V3(x, y, z)  			V3F32((x), (y), (z))
#define V4(x, y, z, w)  	V4F32((x), (y), (z), (w))


// 2d vector ops
#define Add2(a, b) 					Add2F32((a), (b))
#define Sub2(a, b) 					Sub2F32((a), (b))
#define Mul2(a, b) 					Mul2F32((a), (b))
#define Div2(a, b) 					Div2F32((a), (b))
#define Scale2(a, s) 				Scale2F32((a), (s))
#define Dot2(a, b)					Dot2F32((a), (b))
#define LengthSquared2(v)		LengthSquared2F32(v)
#define Length2(v)					Length2F32(v)
#define Normalized2(v)			Normalized2F32(v)
#define Mix2(a, b, t)				Mix2F32((a), (b), (t))

// 3d vector ops

// 4d vector ops


#endif // BASE_DISABLE_OMMITED_BASE_TYPES

#endif // BASE_MATH_H
