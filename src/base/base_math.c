

internal F32
Mix1F32(F32 a, F32 b, F32 t)
{
	return a*(1-t) + b*t;
}



//~ Inline Funcions
internal inline F32
InvSqrtF32(F32 v)
{
	F32 result = 0;;
	result = 1.0f/SqrtF32(v);
	return result;
}

internal inline F32
AbsF32(F32 f)
{
  union {U32 u; F32 f;} x;
  x.f = f;
  x.u = x.u & ~sign32;
  return x.f;
}


//~ VECTOR 2

//- F32
internal Vec2F32
V2F32(F32 x, F32 y)
{
	Vec2F32 result;
  
	result.x = x;
	result.y = y;
  
	return result;
}

internal Vec2F32
Add2F32(Vec2F32 a, Vec2F32 b)
{
	Vec2F32 result;
  
	result.x = a.x + b.x;
	result.y = a.y + b.y;
  
	return result;
}


internal Vec2F32
Sub2F32(Vec2F32 a, Vec2F32 b)
{
	Vec2F32 result;
  
	result.x = a.x - b.x;
	result.y = a.y - b.y;
  
	return result;
}



internal Vec2F32
Mul2F32(Vec2F32 a, Vec2F32 b)
{
	Vec2F32 result;
  
	result.x = a.x * b.x;
	result.y = a.y * b.y;
  
	return result;
}


internal Vec2F32
Div2F32(Vec2F32 a, Vec2F32 b)
{
	Vec2F32 result;
  
	result.x = a.x / b.x;
	result.y = a.y / b.y;
  
	return result;
}


internal Vec2F32
Scale2F32 (Vec2F32 a, F32 b)
{
	Vec2F32 result;
  
	result.x = a.x * b;
	result.y = a.y * b;
  
	return result;
}


internal F32
Dot2F32(Vec2F32 a, Vec2F32 b)
{
	return (a.x*b.x + a.y*b.y);
}

internal F32
LengthSquared2F32(Vec2F32 v)
{
	return Dot2F32(v, v);
}


internal F32
Length2F32(Vec2F32 v)
{
	return SqrtF32(LengthSquared2F32(v));
}

internal Vec2F32
Normalize2F32(Vec2F32 v)
{
  return Scale2F32(v, 1.f/Length2F32(v));
}

internal Vec2F32
Normalized2F32(Vec2F32 v)
{
  
	return Scale2F32(v, InvSqrtF32(Dot2F32(v, v)));
}


internal Vec2F32
Mix2F32(Vec2F32 a, Vec2F32 b, F32 t)
{
	Vec2F32 result;
	result.x = a.x*(1-t) + b.x*t;
	result.y = a.y*(1-t) + b.y*t;
	return result;
}

internal Vec2F32
Div2F32_F32(Vec2F32 a, F32 b)
{
	Vec2F32 result;
  
	result.x = a.x / b;
	result.y = a.y / b;
  
	return result;
}


//- F64 TODO:
//- S16 TODO:
//- S32 TODO:
//- S64 TODO:


//~ VECTOR 3

//- F32

internal Vec3F32
V3F32(F32 x, F32 y, F32 z)
{
	Vec3F32 result;
  
	result.x = x;
	result.y = y;
	result.z = z;
  
	return result;
}




internal Vec3F32
Add3F32(Vec3F32 a, Vec3F32 b)
{
	Vec3F32 result;
  
	result.x = a.x + b.x;
	result.y = a.y + b.y;
	result.z = a.z + b.z;
  
	return result;
}

internal Vec3F32
Sub3F32(Vec3F32 a, Vec3F32 b)
{
	Vec3F32 result;
  
	result.x = a.x - b.x;
	result.y = a.y - b.y;
	result.z = a.z - b.z;
  
	return result;
}

internal Vec3F32
Mul3F32 (Vec3F32 a, Vec3F32 b)
{
	Vec3F32 result;
  
	result.x = a.x * b.x;
	result.y = a.y * b.y;
	result.z = a.z * b.z;
  
	return result;
}

internal Vec3F32
Div3F32(Vec3F32 a, Vec3F32 b)
{
	Vec3F32 result;
  
	result.x = a.x / b.x;
	result.y = a.y / b.y;
	result.z = a.z / b.z;
  
	return result;
}


internal Vec3F32
Scale3F32(Vec3F32 a, F32 b)
{
	Vec3F32 result;
  
	result.x = a.x * b;
	result.y = a.y * b;
	result.z = a.z * b;
  
	return result;
}



internal F32
Dot3F32(Vec3F32 a, Vec3F32 b)
{
	return((a.x * b.x) +
         (a.y * b.y)  +
         (a.z * b.z));
}



internal F32
LengthSquared3F32(Vec3F32 v)
{
	return Dot3F32(v, v);
}


internal F32
Length3F32(Vec3F32 v)
{
	return SqrtF32(LengthSquared3F32(v));
}


internal Vec3F32
Normalized3F32(Vec3F32 v)
{
	return Scale3F32(v, InvSqrtF32(Dot3F32(v, v)));
}

internal Vec3F32
Cross3F32(Vec3F32 a, Vec3F32 b)
{
	Vec3F32 result;
  
	result.x = (a.y * b.z) - (a.z * b.y);
	result.y = (a.z * b.x) - (a.x * b.z);
	result.z = (a.x * b.y) - (a.y * b.x);
  
	return result;
}



internal Vec3F32
Div3F32_F32(Vec3F32 a, F32 b)
{
	Vec3F32 result;
  
	result.x = a.x / b;
	result.y = a.y / b;
	result.z = a.z / b;
  
	return result;
}

//- F64 TODO:
//- S16 TODO:
//- S32 TODO:
//- S64 TODO:


//~ VECTOR 4

internal Vec4F32
V4F32(F32 x, F32 y, F32 z, F32 w)
{
	Vec4F32 result;
  
	result.x = x;
	result.y = y;
	result.z = z;
	result.w = w;
  
	return result;
}

internal Vec4F32
Add4F32(Vec4F32 a, Vec4F32 b)
{
	Vec4F32 result;
  
	result.x = a.x + b.x;
	result.y = a.y + b.y;
	result.z = a.z + b.z;
	result.w = a.w + b.w;
  
	return result;
}

internal Vec4F32
Sub4F32(Vec4F32 a, Vec4F32 b)
{
	Vec4F32 result;
  
	result.x = a.x - b.x;
	result.y = a.y - b.y;
	result.z = a.z - b.z;
	result.w = a.w - b.w;
  
	return result;
}


internal Vec4F32
Mul4F32(Vec4F32 a, Vec4F32 b)
{
	Vec4F32 result;
  
	result.x = a.x * b.x;
	result.y = a.y * b.y;
	result.z = a.z * b.z;
	result.w = a.w * b.w;
  
	return result;
}

internal Vec4F32
Div4F32(Vec4F32 a, Vec4F32 b)
{
	Vec4F32 result;
  
	result.x = a.x / b.x;
	result.y = a.y / b.y;
	result.z = a.z / b.z;
	result.w = a.w / b.w;
  
	return result;
}


internal Vec4F32
Scale4F32(Vec4F32 a, F32 b)
{
	Vec4F32 result;
  
	result.x = a.x * b;
	result.y = a.y * b;
	result.z = a.z * b;
	result.w = a.w * b;
  
	return result;
}

internal F32
Dot4F32(Vec4F32 a, Vec4F32 b)
{
	F32 result;
	result = ((a.x * b.x) +
						(a.y * b.y) +
						(a.z * b.z) +
						(a.w * b.z));
  
	return result;
}


internal F32
LengthSquared4F32(Vec4F32 v)
{
	return Dot4F32(v, v);
}

internal F32
Length4F32(Vec4F32 v)
{
	return SqrtF32(LengthSquared4F32(v));
}

internal Vec4F32
Div4F32_F32(Vec4F32 a, F32 b)
{
	Vec4F32 result;
  
	result.x = a.x / b;
	result.y = a.y / b;
	result.z = a.z / b;
	result.w = a.w / b;
  
	return result;
}
internal Vec4F32 Mix4F32(Vec4F32 a, Vec4F32 b, F32 t)
{
  Vec4F32 result = {0};
  result.x = Mix1F32(a.x, b.x, t);
  result.y = Mix1F32(a.y, b.y, t);
  result.z = Mix1F32(a.z, b.z, t);
  result.w = Mix1F32(a.w, b.w, t);
  return result;
}

//- F64 TODO:
//- S16 TODO:
//- S32 TODO:
//- S64 TODO:




//- Matrix Constructors

//- 3x3 
internal Mat3x3F32
MakeMat3x3F32(F32 d)
{
	Mat3x3F32 result = {0};
	result.elements[0][0] = d;
	result.elements[1][1] = d;
	result.elements[2][2] = d;
  
	return result;
}

internal Mat3x3F32
MakeTranslate3x3F32(Vec2F32 translation)
{
	Mat3x3F32 result = MakeMat3x3F32(1.0f);
	result.elements[2][0] = translation.x;
	result.elements[2][1] = translation.y;
	return result;
}

internal Mat3x3F32
MakeScale3x3F32(Vec2F32 scale)
{
	Mat3x3F32 result = MakeMat3x3F32(1.0f);
	result.elements[0][0] = scale.x;
	result.elements[1][1] = scale.y;
	return result;
}

internal Mat3x3F32
MakeRotate3x3F32(F32 turns)
{
	Mat3x3F32 result = MakeMat3x3F32(1.0f);
	result.elements[0][0] = +CosF32(RadFromTurnsF32(turns));
	result.elements[1][0] = -SinF32(RadFromTurnsF32(turns));
	result.elements[0][1] = +SinF32(RadFromTurnsF32(turns));
	result.elements[1][1] = +CosF32(RadFromTurnsF32(turns));
	return result;
}




//- 4x4
internal Mat4x4F32
MakeMat4x4F32(F32 d)
{
	Mat4x4F32 result = {0};
	result.elements[0][0] = d;
	result.elements[1][1] = d;
	result.elements[2][2] = d;
	result.elements[3][3] = d;
  
	return result;
}


internal Mat4x4F32
MakeTranslate4x4F32(Vec3F32 translation)
{
	Mat4x4F32 result = MakeMat4x4F32(1.0f);
	result.elements[3][0] = translation.x;
	result.elements[3][1] = translation.y;
	result.elements[3][2] = translation.z;
	return result;
}

internal Mat4x4F32
MakeScale4x4F32(Vec3F32 scale)
{
	Mat4x4F32 result = MakeMat4x4F32(1.0f);
	result.elements[0][0] = scale.x;
	result.elements[1][1] = scale.y;
	result.elements[2][2] = scale.z;
	return result;
}

internal Mat4x4F32
MakePerspective4x4F32(F32 fov, F32 aspect_ratio, F32 near_z, F32 far_z)
{
	Mat4x4F32 result = MakeMat4x4F32(1.0f);
	F32 tan_theta_over_2 = TanF32(RadFromDegF32(fov/2));
	result.elements[0][0] = 1.0f / tan_theta_over_2;
	result.elements[1][1] = aspect_ratio / tan_theta_over_2;
	result.elements[2][3] = 1.0f;
	result.elements[2][2] = -(near_z + far_z) / (near_z - far_z);
	result.elements[3][2] = (2.0f * near_z * far_z) / (near_z - far_z);
	result.elements[3][3] = 0.0f;
	return result;
}

internal Mat4x4F32
MakeOrthographic4x4F32(F32 left, F32 right, F32 bottom, F32 top, F32 near_z, F32 far_z)
{
	Mat4x4F32 result = MakeMat4x4F32(1.0f);
  
	result.elements[0][0] = 2.0f / (right - left);
	result.elements[1][1] = 2.0f / (top - bottom);
	result.elements[2][2] = 2.0f / (far_z - near_z);
	result.elements[3][3] = 1.0f;
  
	result.elements[3][0] = (left + right) / (left - right);
	result.elements[3][0] = (bottom + top) / (bottom - top);
	result.elements[3][0] = (near_z + far_z) / (near_z - far_z);
	return result;
}

internal Mat4x4F32
MakeLookAt4x4F32(Vec3F32 eye, Vec3F32 center, Vec3F32 up)
{
	Mat4x4F32 result;
  
	Vec3F32 f = Normalized3F32(Sub3F32(eye, center));
	Vec3F32 s = Normalized3F32(Cross3F32(f, up));
	Vec3F32 u = Cross3F32(s, f);
  
	result.elements[0][0] = s.x;
	result.elements[0][1] = u.x;
	result.elements[0][2] = -f.x;
	result.elements[0][3] = 0.0f;
  
	result.elements[1][0] = s.y;
	result.elements[1][1] = u.y;
	result.elements[1][2] = -f.y;
	result.elements[1][3] = 0.0f;
  
	result.elements[2][0] = s.z;
	result.elements[2][1] = u.z;
	result.elements[2][2] = -f.z;
	result.elements[2][3] = 0.0f;
  
	result.elements[3][0] = -Dot3F32(s, eye);
	result.elements[3][1] = -Dot3F32(u, eye);
	result.elements[3][2] = Dot3F32(f, eye);
	result.elements[3][3] = 1.0f;
  
	return result;
}

internal Mat4x4F32
MakeRotate4x4F32(Vec3F32 axis, F32 turns)
{
	Mat4x4F32 result = MakeMat4x4F32(1.0f);
	axis = Normalized3F32(axis);
	F32 sin_theta = SinF32(RadFromTurnsF32(turns));
	F32 cos_theta = CosF32(RadFromTurnsF32(turns));
	F32 cos_value = 1.0f - cos_theta;
  
	result.elements[0][0] = (axis.x * axis.x * cos_value) + cos_theta;
	result.elements[0][1] = (axis.x * axis.y * cos_value) + (axis.z * sin_theta);
	result.elements[0][2] = (axis.x * axis.z * cos_value) - (axis.y * sin_theta);
  
	result.elements[1][0] = (axis.y * axis.x * cos_value) - (axis.z * sin_theta);
	result.elements[1][1] = (axis.y * axis.y * cos_value) + cos_theta;
	result.elements[1][2] = (axis.y * axis.z * cos_value) + (axis.x * sin_theta);
  
	result.elements[2][0] = (axis.z * axis.x * cos_value) + (axis.y * sin_theta);
	result.elements[2][1] = (axis.z * axis.y * cos_value) - (axis.x * sin_theta);
	result.elements[2][2] = (axis.z * axis.z * cos_value) + cos_theta;
  
	return result;
}

//- Matrix Ops 

internal Mat3x3F32
Mul3x3F32(Mat3x3F32 a, Mat3x3F32 b)
{
	Mat3x3F32 c = {0};
	for(int j = 0; j < 3; j += 1)
	{
		for(int i = 0; i < 3; i += 1)
		{
			c.elements[i][j] = (a.elements[0][j] * b.elements[i][0] +
													a.elements[1][j] * b.elements[i][1] +
													a.elements[2][j] * b.elements[i][2]);
		}
	}
  
	return c;
}

internal Mat3x3F32
Scale3x3F32(Mat3x3F32 m, F32 scale)
{
	for(int j = 0; j < 3; j += 1)
	{
		for(int i = 0; i < 3; i += 1)
		{
			m.elements[i][j] *= scale;
		}
	}
	return m;
}

internal Mat4x4F32
Mul4x4F32(Mat4x4F32 a, Mat4x4F32 b)
{
	Mat4x4F32 c = {0};
	for(int j = 0; j < 4; j += 1)
	{
		for(int i = 0; i < 4; i += 1)
		{
			c.elements[i][j] = (a.elements[0][j] * b.elements[i][0] +
													a.elements[1][j] * b.elements[i][1] +
													a.elements[2][j] * b.elements[i][2] +
													a.elements[3][j] * b.elements[i][3]);
		}
	}
	return c;
}

internal Mat4x4F32
Scale4x4F32(Mat4x4F32 m, F32 scale)
{
	for(int j = 0; j < 4; j += 1)
	{
		for(int i = 0; i < 4; i += 1)
		{
			m.elements[i][j] *= scale;
		}
	}
	return m;
}

internal Mat4x4F32
Inverse4x4F32(Mat4x4F32 m)
{
  //- from rjf codebase 
  F32 coef00 = m.elements[2][2] * m.elements[3][3] - m.elements[3][2] * m.elements[2][3];
  F32 coef02 = m.elements[1][2] * m.elements[3][3] - m.elements[3][2] * m.elements[1][3];
  F32 coef03 = m.elements[1][2] * m.elements[2][3] - m.elements[2][2] * m.elements[1][3];
  F32 coef04 = m.elements[2][1] * m.elements[3][3] - m.elements[3][1] * m.elements[2][3];
  F32 coef06 = m.elements[1][1] * m.elements[3][3] - m.elements[3][1] * m.elements[1][3];
  F32 coef07 = m.elements[1][1] * m.elements[2][3] - m.elements[2][1] * m.elements[1][3];
  F32 coef08 = m.elements[2][1] * m.elements[3][2] - m.elements[3][1] * m.elements[2][2];
  F32 coef10 = m.elements[1][1] * m.elements[3][2] - m.elements[3][1] * m.elements[1][2];
  F32 coef11 = m.elements[1][1] * m.elements[2][2] - m.elements[2][1] * m.elements[1][2];
  F32 coef12 = m.elements[2][0] * m.elements[3][3] - m.elements[3][0] * m.elements[2][3];
  F32 coef14 = m.elements[1][0] * m.elements[3][3] - m.elements[3][0] * m.elements[1][3];
  F32 coef15 = m.elements[1][0] * m.elements[2][3] - m.elements[2][0] * m.elements[1][3];
  F32 coef16 = m.elements[2][0] * m.elements[3][2] - m.elements[3][0] * m.elements[2][2];
  F32 coef18 = m.elements[1][0] * m.elements[3][2] - m.elements[3][0] * m.elements[1][2];
  F32 coef19 = m.elements[1][0] * m.elements[2][2] - m.elements[2][0] * m.elements[1][2];
  F32 coef20 = m.elements[2][0] * m.elements[3][1] - m.elements[3][0] * m.elements[2][1];
  F32 coef22 = m.elements[1][0] * m.elements[3][1] - m.elements[3][0] * m.elements[1][1];
  F32 coef23 = m.elements[1][0] * m.elements[2][1] - m.elements[2][0] * m.elements[1][1];
  
  Vec4F32 fac0 = { coef00, coef00, coef02, coef03 };
  Vec4F32 fac1 = { coef04, coef04, coef06, coef07 };
  Vec4F32 fac2 = { coef08, coef08, coef10, coef11 };
  Vec4F32 fac3 = { coef12, coef12, coef14, coef15 };
  Vec4F32 fac4 = { coef16, coef16, coef18, coef19 };
  Vec4F32 fac5 = { coef20, coef20, coef22, coef23 };
  
  Vec4F32 vec0 = { m.elements[1][0], m.elements[0][0], m.elements[0][0], m.elements[0][0] };
  Vec4F32 vec1 = { m.elements[1][1], m.elements[0][1], m.elements[0][1], m.elements[0][1] };
  Vec4F32 vec2 = { m.elements[1][2], m.elements[0][2], m.elements[0][2], m.elements[0][2] };
  Vec4F32 vec3 = { m.elements[1][3], m.elements[0][3], m.elements[0][3], m.elements[0][3] };
  
  Vec4F32 inv0 = Add4F32(Sub4F32(Mul4F32(vec1, fac0), Mul4F32(vec2, fac1)), Mul4F32(vec3, fac2));
  Vec4F32 inv1 = Add4F32(Sub4F32(Mul4F32(vec0, fac0), Mul4F32(vec2, fac3)), Mul4F32(vec3, fac4));
  Vec4F32 inv2 = Add4F32(Sub4F32(Mul4F32(vec0, fac1), Mul4F32(vec1, fac3)), Mul4F32(vec3, fac5));
  Vec4F32 inv3 = Add4F32(Sub4F32(Mul4F32(vec0, fac2), Mul4F32(vec1, fac4)), Mul4F32(vec2, fac5));
  
  Vec4F32 sign_a = { +1, -1, +1, -1 };
  Vec4F32 sign_b = { -1, +1, -1, +1 };
  
  Mat4x4F32 inverse;
  for(U32 i = 0; i < 4; i += 1)
  {
    inverse.elements[0][i] = inv0.elements[i] * sign_a.elements[i];
    inverse.elements[1][i] = inv1.elements[i] * sign_b.elements[i];
    inverse.elements[2][i] = inv2.elements[i] * sign_a.elements[i];
    inverse.elements[3][i] = inv3.elements[i] * sign_b.elements[i];
  }
  
  Vec4F32 row0 = { inverse.elements[0][0], inverse.elements[1][0], inverse.elements[2][0], inverse.elements[3][0] };
  Vec4F32 m0 = { m.elements[0][0], m.elements[0][1], m.elements[0][2], m.elements[0][3] };
  Vec4F32 dot0 = Mul4F32(m0, row0);
  F32 dot1 = (dot0.x + dot0.y) + (dot0.z + dot0.w);
  
  F32 one_over_det = 1 / dot1;
  
  return Scale4x4F32(inverse, one_over_det);
}



//~ @Quaternions

//- Quaternion Constructors 
internal QuatF32
MakeQuatF32(F32 x, F32 y, F32 z, F32 w)
{
  QuatF32 result = { x, y, z, w };
  return result;
}

internal QuatF32
QuatFromAxisAngleF32(Vec3F32 axis, F32 angle)
{
  Vec3F32 axis_normalized = Normalized3F32(axis);
  F32 sin_half_angle = SinF32(angle / 2.0f);
  QuatF32 result = {0};
  result.xyz = Scale3F32(axis_normalized, sin_half_angle);
  result.w = CosF32(angle / 2.0f);
  return result;
}

//- Quaternion Ops TODO 

internal QuatF32
AddQF32(QuatF32 a, QuatF32 b)
{
  QuatF32 c = {0};
  c.x = a.x + b.x;
  c.y = a.y + b.y;
  c.z = a.z + b.z;
  c.w = a.w + b.w;
  return c;
}

internal QuatF32 
SubQF32(QuatF32 a, QuatF32 b)
{
  QuatF32 c = {0};
  c.x = a.x - b.x;
  c.y = a.y - b.y;
  c.z = a.z - b.z;
  c.w = a.w - b.w;
  return c;
}

internal QuatF32
MulQF32(QuatF32 a, QuatF32 b)
{
  QuatF32 c = {0};
  c.x =  b.elements[3] * +a.elements[0];
  c.y =  b.elements[2] * -a.elements[0];
  c.z =  b.elements[1] * +a.elements[0];
  c.w =  b.elements[0] * -a.elements[0];
  
  c.x += b.elements[2] * +a.elements[1];
  c.y += b.elements[3] * +a.elements[1];
  c.z += b.elements[0] * -a.elements[1];
  c.w += b.elements[1] * -a.elements[1];
  
  c.x += b.elements[1] * -a.elements[2];
  c.y += b.elements[0] * +a.elements[2];
  c.z += b.elements[3] * +a.elements[2];
  c.w += b.elements[2] * -a.elements[2];
  
  c.x += b.elements[0] * +a.elements[3];
  c.y += b.elements[1] * +a.elements[3];
  c.z += b.elements[2] * +a.elements[3];
  c.w += b.elements[3] * +a.elements[3];
  
  return c;
}

internal QuatF32
ScaleQF32(QuatF32 a, F32 scale)
{
  QuatF32 result = {0};
  
  result.x = a.x * scale;
  result.y = a.y * scale;
  result.z = a.z * scale;
  result.w = a.w * scale;
  
  return result;
}

internal QuatF32 
NormalizeQF32(QuatF32 q)
{
  return ScaleQF32(q, 1.0f/Length4F32(q.xyzw));
}

internal QuatF32
MixQF32(QuatF32 a, QuatF32 b, F32 t)
{
  QuatF32 c;
  F32 t_inv = 1.0f - t;
  c.x = a.x*(t_inv) + b.x*t;
  c.y = a.y*(t_inv) + b.y*t;
  c.z = a.z*(t_inv) + b.z*t;
  c.w = a.w*(t_inv) + b.w*t;
  return c;
}

internal F32
DotQF32(QuatF32 a, QuatF32 b)
{
  F32 result = a.x*b.x + a.y*b.y + a.z*b.w + a.w*b.w;
  return result;
}
internal Mat4x4F32
Mat4x4FromQuatF32(QuatF32 q)
{
  QuatF32 q_norm = NormalizeQF32(q);
  F32 xx = q_norm.x*q_norm.x;
  F32 yy = q_norm.y*q_norm.y;
  F32 zz = q_norm.z*q_norm.z;
  F32 xy = q_norm.x*q_norm.y;
  F32 xz = q_norm.x*q_norm.z;
  F32 yz = q_norm.y*q_norm.z;
  F32 wx = q_norm.w*q_norm.x;
  F32 wy = q_norm.w*q_norm.y;
  F32 wz = q_norm.w*q_norm.z;
  Mat4x4F32 result = {0};
  
  result.elements[0][0] = 1.f-2.f*(yy+zz);
  result.elements[0][1] = 2.f*(xy+wz);
  result.elements[0][2] = 2.f*(xz-wy);
  result.elements[0][3] = 0.f;
  
  result.elements[1][0] = 2.f*(xy-wz);
  result.elements[1][1] = 1.f-2.f*(xx+zz);
  result.elements[1][2] = 2.f*(yz+wx);
  result.elements[1][3] = 0.f;
  
  result.elements[2][0] = 2.f*(xz+wy);
  result.elements[2][1] = 2.f*(yz-wx);
  result.elements[2][2] = 1.f-2.f*(xx+yy);
  result.elements[2][3] = 0.f;
  
  result.elements[3][0] = 0.f;
  result.elements[3][1] = 0.f;
  result.elements[3][2] = 0.f;
  result.elements[3][3] = 1.f;
  
  return result;
}


internal B8
EqualV2(Vec2F32 a, Vec2F32 b)
{
	return ((a.x == b.x) &&
          (a.y == b.y));
}

internal B8
EqualV3(Vec3F32 a, Vec3F32 b)
{
	return ((a.x == b.x) &&
          (a.y == b.y) &&
          (a.z == b.z));
}

internal B8
EqualV4(Vec4F32 a, Vec4F32 b)
{
	return ((a.x == b.x) &&
          (a.y == b.y) &&
          (a.z == b.z) &&
          (a.w == b.w));
}

internal Vec4F32
Normalized4F32(Vec4F32 v)
{
	return Scale4F32(v, InvSqrtF32(Dot4F32(v, v)));
}




// Range Ops

// Range1 U8
internal Range1U8 range_1u8(U8 min, U8 max) 		{ Range1U8 r = {min, max}; if (r.min > r.max) { Swap(U8, r.min, r.max); } return r; }
internal U8 dim_1u8(Range1U8 r)									{ U8 c = ((r.max > r.min ) ? (r.max - r.min) : 0); return c; }

internal Range1U16 range_1u16(U16 min, U16 max) { Range1U16 r = {min, max}; if (r.min > r.max) { Swap(U16, r.min, r.max); } return r; }
internal U16 dim_1u16(Range1U16 r)							{ U16 c = ((r.max > r.min ) ? (r.max - r.min) : 0); return c; }


internal Range1U32 range_1u32(U32 min, U32 max) { Range1U32 r = {min, max}; if (r.min > r.max) { Swap(U32, r.min, r.max); } return r; }
internal U32 dim_1u32(Range1U32 r)							{ U32 c = ((r.max > r.min ) ? (r.max - r.min) : 0); return c; }

internal Range1U64 range_1u64(U64 min, U64 max) { Range1U64 r = {min, max}; if (r.min > r.max) { Swap(U64, r.min, r.max); } return r; }
internal U64 dim_1u64(Range1U64 r)							{ U64 c = ((r.max > r.min ) ? (r.max - r.min) : 0); return c; }


//- @Range1F32 
internal Range1F32
R1F32(F32 min, F32 max)
{
  Range1F32 r = {min, max};
  if (r.min > r.max) { Swap(F32, r.min, r.max); };
  return r;
}

internal F32
Dim1F32(Range1F32 r)
{
  return AbsF32(r.max - r.min);
}

internal F32
Center1F32(Range1F32 r)
{
  return (r.min+r.max)/2;
}
internal B32
Contains1F32(Range1F32 r, F32 v)
{
  return r.min <= v && v <= r.max;
}


//- @Range2F32 
internal Range2F32 
R2F32(Vec2F32 min, Vec2F32 max)
{
  Range2F32 result = {min, max};
  return result;
}

internal Vec2F32
Dim2F32(Range2F32 r)
{
  return V2F32(AbsF32(r.max.x - r.min.x), AbsF32(r.max.y - r.min.y));
}

internal Vec2F32   
Center2F32(Range2F32 r)
{
  return V2F32((r.min.x + r.max.x)/2, (r.min.y+r.max.y)/2);
}
internal B32       
Contains2F32(Range2F32 r, Vec2F32 v)
{
  return (r.min.x <= v.x && v.x <= r.max.x) && (r.min.y <= v.y && v.y <= r.max.y);
}

internal Range2F32 
Shift2F32(Range2F32 r, Vec2F32 v)
{
  r.x0 += v.x;
  r.x1 += v.x;
  r.y0 += v.y;
  r.y1 += v.y;
  return r;
}

internal Range2F32
Pad2F32(Range2F32 r, F32 p)
{
  return R2F32(Sub2F32(r.min, V2F32(p, p)), Add2F32(r.max, V2F32(p, p)));
}

// CPP Operator Overloads

//#if LANG_CPP

/*----- OP OVERLOAD	----*/

/*		   OP +			*/

/* internal Vec2F32 */
/* operator+(Vec2F32 a, Vec2F32 b) */
/* { */
/* 	return Add2F32(a, b); */
/* } */

/* internal Vec3F32 */
/* operator+(Vec3F32 a, Vec3F32 b) */
/* { */
/* 	return Add3F32(a, b); */
/* } */

/* internal Vec4F32 */
/* operator+(Vec4F32 a, Vec4F32 b) */
/* { */
/* 	return Add4F32(a, b); */
/* } */
/* /\*		   OP -			*\/ */

/* internal Vec2F32 */
/* operator-(Vec2F32 a, Vec2F32 b) */
/* { */
/* 	return Sub2F32(a, b); */
/* } */

/* internal Vec3F32 */
/* operator-(Vec3F32 a, Vec3F32 b) */
/* { */
/* 	return Sub3F32(a, b); */
/* } */

/* internal Vec4F32 */
/* operator-(Vec4F32 a, Vec4F32 b) */
/* { */
/* 	return Sub4F32(a, b); */
/* } */

/* /\*		   OP *			*\/ */

/* internal Vec2F32 */
/* operator*(Vec2F32 a, Vec2F32 b) */
/* { */
/* 	return Mul2F32(a, b); */
/* } */

/* internal Vec3F32 */
/* operator*(Vec3F32 a, Vec3F32 b) */
/* { */
/* 	return (a, b); */
/* } */

/* internal Vec4F32 */
/* operator*(Vec4F32 a, Vec4F32 b) */
/* { */
/* 	return F32(a, b); */
/* } */

/* internal Vec2F32 */
/* operator*(Vec2F32 a, F32 b) */
/* { */
/* 	return Mul2F32F(a, b); */
/* } */

/* internal Vec3F32 */
/* operator*(Vec3F32 a, F32 b) */
/* { */
/* 	return Scale3F32(a, b); */
/* } */

/* internal Vec4F32 */
/* operator*(Vec4F32 a, F32 b) */
/* { */
/* 	return F32F(a, b); */
/* } */


/* /\*		   OP /			*\/ */

/* internal Vec2F32 */
/* operator/(Vec2F32 a, Vec2F32 b) */
/* { */
/* 	return Div2F32(a, b); */
/* } */

/* internal Vec3F32 */
/* operator/(Vec3F32 a, Vec3F32 b) */
/* { */
/* 	return Div3F32(a, b); */
/* } */

/* internal Vec4F32 */
/* operator/(Vec4F32 a, Vec4F32 b) */
/* { */
/* 	return Div4F32(a, b); */
/* } */

/* internal Vec2F32 */
/* operator/(Vec2F32 a, F32 b) */
/* { */
/* 	return Div2F32F(a, b); */
/* } */

/* internal Vec3F32 */
/* operator/(Vec3F32 a, F32 b) */
/* { */
/* 	return Div3F32F(a, b); */
/* } */

/* internal Vec4F32 */
/* operator/(Vec4F32 a, F32 b) */
/* { */
/* 	return Div4F32F(a, b); */
/* } */


/* /\*		   OP +=	   	*\/ */

/* internal Vec2F32 */
/* &operator+=(Vec2F32 &a, Vec2F32 b) */
/* { */
/* 	return a = a + b; */
/* } */

/* internal Vec3F32 */
/* &operator+=(Vec3F32 &a, Vec3F32 b) */
/* { */
/* 	return a = a + b; */
/* } */

/* internal Vec4F32 */
/* &operator+=(Vec4F32 &a, Vec4F32 b) */
/* { */
/* 	return a = a + b; */
/* } */

/* /\*		   OP -=	   	*\/ */


/* /\*		   OP *=	   	*\/ */

/* internal Vec2F32 */
/* &operator*=(Vec2F32 &a, F32 b) */
/* { */
/* 	return a = a * b; */
/* } */

/* internal Vec3F32 */
/* &operator*=(Vec3F32 &a, F32 b) */
/* { */
/* 	return a = a * b; */
/* } */

/*		   OP /=	   	*/


/* #endif // LANG_CPP */
