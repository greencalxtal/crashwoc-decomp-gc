#include "nuvec.h"
#include "nu_asm.h"
#include "nutrig.h"

void NuVecMtxTransform(struct nuvec_s* dest, struct nuvec_s* a, struct Mtx* b)
{
#ifdef PORT
	/* the original reads all of a before storing: dest may alias a */
	f32 x = a->x, y = a->y, z = a->z;
	dest->x = x * b->m11 + y * b->m21 + z * b->m31 + b->m41;
	dest->y = x * b->m12 + y * b->m22 + z * b->m32 + b->m42;
	dest->z = x * b->m13 + y * b->m23 + z * b->m33 + b->m43;
	return;
#endif
	dest->x = a->x * b->m11 + a->y * b->m21 + a->z * b->m31 + b->m41;
	dest->y = a->x * b->m12 + a->y * b->m22 + a->z * b->m32 + b->m42;
	dest->z = a->x * b->m13 + a->y * b->m23 + a->z * b->m33 + b->m43;
}

void NuVecMtxTransformH(struct nuvec_s* dest, struct nuvec_s* a, struct Mtx* b)
{
#ifdef PORT
	{
		/* the original (800C143C) divides by w = a.b column 4, not by a->y,
		   and reads all of a before storing */
		f32 x = a->x, y = a->y, z = a->z;
		f32 w = z * b->m34 + (x * b->m14 + y * b->m24) + b->m44;
		f32 sc = (w == 0.0f) ? 0.0f : 1.0f / w;
		dest->x = (x * b->m11 + y * b->m21 + z * b->m31 + b->m41) * sc;
		dest->y = (x * b->m12 + y * b->m22 + z * b->m32 + b->m42) * sc;
		dest->z = (x * b->m13 + y * b->m23 + z * b->m33 + b->m43) * sc;
		return;
	}
#endif
	f32 scale = 0.0;
	f32 tmp = a->z * b->m34 + a->x * b->m14 + a->y * b->m24 + b->m44;
	if (a->y != 0.0) {
		scale = (f32)1.0 / a->y;
	}
	dest->x = (a->x * b->m11 + a->y * b->m21 + a->z * b->m31 + b->m41) * scale;
	dest->y = (a->x * b->m12 + a->y * b->m22 + a->z * b->m32 + b->m42) * scale;
	dest->z = (a->x * b->m13 + a->y * b->m23 + a->z * b->m33 + b->m43) * scale;
}

void NuVecMtxRotate(struct nuvec_s* dest, struct nuvec_s* a, struct Mtx* b)
{
#ifdef PORT
	f32 x = a->x, y = a->y, z = a->z; /* dest may alias a */
	dest->x = x * b->m11 + y * b->m21 + z * b->m31;
	dest->y = x * b->m12 + y * b->m22 + z * b->m32;
	dest->z = x * b->m13 + y * b->m23 + z * b->m33;
	return;
#endif
	dest->x = a->x * b->m11 + a->y * b->m21 + a->z * b->m31;
	dest->y = a->x * b->m12 + a->y * b->m22 + a->z * b->m32;
	dest->z = a->x * b->m13 + a->y * b->m23 + a->z * b->m33;
}

void NuVecInvMtxTransform(struct nuvec_s* dest, struct nuvec_s* a, struct Mtx* b)
{
	f32 dy = a->y - b->m42;
	f32 dx = a->x - b->m41;
	f32 dz = a->z - b->m43;
	dest->x = b->m13 * dz + b->m11 * dx + b->m12 * dy;
	dest->y = b->m23 * dz + b->m21 * dx + b->m22 * dy;
	dest->z = b->m33 * dz + b->m31 * dx + b->m32 * dy;
}

void NuVecInvMtxRotate(struct nuvec_s* dest, struct nuvec_s* a, struct Mtx* b)
{
#ifdef PORT
	f32 x = a->x, y = a->y, z = a->z; /* dest may alias a */
	dest->x = x * b->m11 + y * b->m12 + z * b->m13;
	dest->y = x * b->m21 + y * b->m22 + z * b->m23;
	dest->z = x * b->m31 + y * b->m32 + z * b->m33;
	return;
#endif
	dest->x = a->x * b->m11 + a->y * b->m12 + a->z * b->m13;
	dest->y = a->x * b->m21 + a->y * b->m22 + a->z * b->m23;
	dest->z = a->x * b->m31 + a->y * b->m32 + a->z * b->m33;
}

void NuVecRotateX(struct nuvec_s* dest, struct nuvec_s* v, s32 angle)
{
  f32 c = NuTrigTable[(u16) (angle + 0x4000)];
  f32 s = NuTrigTable[(u16) angle];
  f32 new_var;
  new_var = v->y;
  dest->x = v->x;
  dest->y = (new_var * c) - (v->z * s);
  dest->z = (new_var * s) + (v->z * c);
}

void NuVecRotateY(struct nuvec_s* dest, struct nuvec_s* v, s32 angle)
{
  float new_var;
  f32 c = NuTrigTable[(u16) (angle + 0x4000)];
  f32 s = NuTrigTable[(u16) angle];
  new_var = v->x * s;
  dest->x = (v->x * c) + (v->z * s);
  dest->y = v->y;
  dest->z = (v->z * c) - new_var;
}

void NuVecRotateZ(struct nuvec_s* dest, struct nuvec_s* v, s32 angle)
{
  f32 c = NuTrigTable[(u16) (angle + 0x4000)];
  f32 new_var;
  f32 s = NuTrigTable[(u16) angle];
  new_var = v->x;
  dest->x = (new_var * c) - (v->y * s);
  dest->y = (new_var * s) + (v->y * c);
  dest->z = v->z;
}

void NuVecAdd(struct nuvec_s* dest, struct nuvec_s* a, struct nuvec_s* b)
{
	dest->x = a->x + b->x;
	dest->y = a->y + b->y;
	dest->z = a->z + b->z;
}

void NuVecSub(struct nuvec_s* dest, struct nuvec_s* a, struct nuvec_s* b)
{
#ifdef PORT
	/* the original asm (800C1770) uses fsubs; the decomp's '+' broke
	   crate collisions (CrateCollisions vNew) and anything else using it */
	dest->x = a->x - b->x;
	dest->y = a->y - b->y;
	dest->z = a->z - b->z;
#else
	dest->x = a->x + b->x;
	dest->y = a->y + b->y;
	dest->z = a->z + b->z;
#endif
}

void NuVecScale(f32 scale, struct nuvec_s* dest, struct nuvec_s* v)
{
	dest->x = v->x * scale;
	dest->y = v->y * scale;
	dest->z = v->z * scale;
}

void NuVecScaleAccum(f32 scale, struct nuvec_s* dest, struct nuvec_s* v)
{
	dest->x = v->x * scale + dest->x;
	dest->y = v->y * scale + dest->y;
	dest->z = v->z * scale + dest->z;
}

void NuVecCross(struct nuvec_s* dest, struct nuvec_s* a, struct nuvec_s* b)
{
#ifdef PORT
	/* the original loads a and b first: dest may alias either */
	f32 ax = a->x, ay = a->y, az = a->z, bx = b->x, by = b->y, bz = b->z;
	dest->x = ay * bz - az * by;
	dest->y = az * bx - ax * bz;
	dest->z = ax * by - ay * bx;
	return;
#endif
	dest->x = a->y * b->z - a->z * b->y;
	dest->y = a->z * b->x - a->x * b->z;
	dest->z = a->x * b->y - a->y * b->x;
}

f32 NuVecDot(struct nuvec_s* a, struct nuvec_s* b)
{
	return a->x * b->x + a->y * b->y + a->z * b->z;
}

f32 NuVecMag(struct nuvec_s* v)
{
	return NuFsqrt(NuVecDot(v, v));
}

f32 NuVecMagSqr(struct nuvec_s* v)
{
	return NuVecDot(v, v);
}

float NuVecNorm(struct nuvec_s* dest, struct nuvec_s* v)
{
	f32 x, y, z;
	f32 mag = NuVecMag(v);
	if (mag == 0.0)
	{
		x = 0.0;
		y = 0.0;
		z = 0.0;
	}
	else
	{
		x = v->x / mag;
		y = v->y / mag;
		z = v->z / mag;
	}
	dest->x = x;
	dest->y = y;
	dest->z = z;
#ifdef PORT
	return mag; /* the original returns the magnitude in f1 */
#endif
}

f32 NuVecDist(struct nuvec_s* a, struct nuvec_s* b, struct nuvec_s* dist)
{
	struct nuvec_s tmp;
	if (dist == NULL)
	{
		NuVecSub(&tmp, a, b);
		dist = &tmp;
	}
	else
	{
		NuVecSub(dist, a, b);
	}
	return NuVecMag(dist);
}

f32 NuVecDistSqr(struct nuvec_s* a, struct nuvec_s* b, struct nuvec_s* dist)
{
	struct nuvec_s tmp;
	if (dist == NULL)
	{
		NuVecSub(&tmp, a, b);
		dist = &tmp;
	}
	else
	{
		NuVecSub(dist, a, b);
	}
	return NuVecMagSqr(dist);
}

f32 NuVecXZDist(struct nuvec_s* a, struct nuvec_s* b, struct nuvec_s* dist)
{
	struct nuvec_s tmp;
	if (dist == NULL)
	{
		dist = &tmp;
		tmp.x = a->x - b->x;
		tmp.y = 0.0;
		tmp.z = a->z - b->z;
	}
	else
	{
		dist->x = a->x - b->x;
		dist->y = 0.0;
		dist->z = a->z - b->z;
	}
	return NuVecMag(dist);
}

f32 NuVecXZDistSqr(struct nuvec_s* a, struct nuvec_s* b, struct nuvec_s* dist)
{
	struct nuvec_s tmp;
	if (dist == NULL)
	{
		dist = &tmp;
		tmp.x = a->x - b->x;
		tmp.y = 0.0;
		tmp.z = a->z - b->z;
	}
	else
	{
		dist->x = a->x - b->x;
		dist->y = 0.0;
		dist->z = a->z - b->z;
	}
	return NuVecMagSqr(dist);
}
