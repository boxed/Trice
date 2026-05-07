#include "matrix.h"

// 754 76 51, 754 51 38

// class Matrix //////////////////////////////////////////////////////////////////////////////////////////////////////

Matrix::~Matrix(void)
{
}

Matrix::Matrix(const Matrix &a)
{
  for (int i = 0; i < 16; i++)
    m[i] = a.m[i];
}

Matrix::Matrix(void)
{
  for (int i = 0; i < 16; i++)
    m[i] = 0;

  for (i = 0; i < 4; i++)
    m[4*i + i] = 1;
}

Matrix::Matrix(
  const double a[16])
{ 
  for (int i = 0; i < 16; i++)
    m[i] = a[i];    
}

// matrix operators
Matrix Matrix::operator=(const Matrix &_m)
{
  for (int i = 0; i < 16; i++)
    m[i] = _m.m[i];

  return _m;
}

Matrix Matrix::operator*(const double &a) // scalar
{
  Matrix m2(m);
  m2.m[0] *= a;
  m2.m[1] *= a;
  m2.m[2] *= a;
  m2.m[3] *= a;
  m2.m[4] *= a;
  m2.m[5] *= a;
  m2.m[6] *= a;
  m2.m[7] *= a;
  m2.m[8] *= a;
  m2.m[9] *= a;
  m2.m[10] *= a;
  m2.m[11] *= a;
  return Matrix(m2.m);
}

Matrix Matrix::operator*=(const double &a) // scalar
{
  m[0] *= a;
  m[1] *= a;
  m[2] *= a;
  m[3] *= a;
  m[4] *= a;
  m[5] *= a;
  m[6] *= a;
  m[7] *= a;
  m[8] *= a;
  m[9] *= a;
  m[10] *= a;
  m[11] *= a;
  return *this;
}

Matrix Matrix::operator+(const Matrix &a)
{
  Matrix _m(m);
  for (int i = 0; i < 16; i++)
    _m.m[i] += a.m[i];

  return Matrix(_m.m);
}

Matrix Matrix::operator-(const Matrix &a)
{
  Matrix _m(m);
  for (int i = 0; i < 16; i++)
    _m.m[i] -= a.m[i];

  return Matrix(_m.m);
}

Matrix Matrix::operator*(const Matrix &m2)
{
  Matrix r;
  r.fill(0);
  // loop through the elements of r
  for (int j = 0; j < 4; j++)
    for (int i = 0; i < 4; i++)
      // loop through elements
      for (int k = 0; k < 4; k++)
        r.m[(j*4)+i] += m[(j*4)+k]*m2.m[(k*4)+i];
  return Matrix(r.m);
}

Matrix Matrix::operator*=(const Matrix &m2)
{
  Matrix r;
  r.fill(0);
  // loop through the elements of r
  for (int j = 0; j < 4; j++)
    for (int i = 0; i < 4; i++)
      // loop through elements
      for (int k = 0; k < 4; k++)
        r.m[(j*4)+i] += m[(j*4)+k]*m2.m[(k*4)+i];
  operator=(r);
  return *this;
}

// translation operators
Matrix Matrix::operator=(const Vector &v)
{
  m[3] = v.x;
  m[7] = v.y;
  m[11] = v.z;

  return Matrix(m);
}

Matrix Matrix::operator+(const Vector &v)
{
  Matrix m2(m);
  m2.m[3] += v.x;
  m2.m[7] += v.y;
  m2.m[11] += v.z;

  return Matrix(m2.m);
}

Matrix Matrix::operator+=(const Vector &v)
{
  m[3] += v.x;
  m[7] += v.y;
  m[11] += v.z;

  return *this;
}

Matrix Matrix::operator-(const Vector &v)
{
  Matrix m2(m);
  m2.m[3] -= v.x;
  m2.m[7] -= v.y;
  m2.m[11] -= v.z;

  return Matrix(m2.m);
}

Matrix Matrix::operator-=(const Vector &v)
{
  m[3] -= v.x;
  m[7] -= v.y;
  m[11] -= v.z;

  return *this;
}

Vector Matrix::operator*(const Vector &v)
{
  return Vector(
    v.x*m[0]  + v.y*m[1]  + v.z*m[2]  + m[3],
    v.x*m[4]  + v.y*m[5]  + v.z*m[6]  + m[7],
    v.x*m[8]  + v.y*m[9]  + v.z*m[10] + m[11],
    v.x*m[12] + v.y*m[13] + v.z*m[14] + m[15]);
}

void Matrix::rotate(
  const double &deg,
  const Vector &_v)
{
  double r = deg*(pi/180.0f);
  
  Vector v = _v;
  v.normalize();

  /*Matrix I(3, 3);
  //R = A + b*S;
  double m2[16] = 
  {
    0,   -m[2], m[1], 0,
    m[2], 0,   -m[0], 0,
   -m[1], m[0], 0,    0,
    0,    0,    0,    1
  };
    
  Matrix S(3, 3, m2);
  
  Matrix R = u*u.T()+(I-u*u.T())*cos(deg*r)+S*sin(deg*r);*/
  double x2 = v.x*v.x;
  double y2 = v.y*v.y;
  double z2 = v.z*v.z;

  double xy = v.x*v.y;
  double xz = v.x*v.z;
  double yz = v.y*v.z;
  double cosA = cos(r);
  double sinA = sin(r);

  double R[16] = 
  {
    cosA-cosA*x2+x2,          xy-cosA*xy-sinA*v.z, xz-cosA*xz+sinA*v.y, 0,
    xy-cosA*xy+sinA*v.z, cosA-cosA*y2+y2,          yz-cosA*yz-sinA*v.x, 0,
    xz-cosA*xz-sinA*v.y, yz-cosA*yz+sinA*v.x, cosA-cosA*z2+z2,          0,
    0,                        0,                        0,              1
  };
  operator*=(Matrix(R));
}

Matrix Matrix::T(void)
{
  Matrix a(m);
  a.fill(0);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      a.m[j] = m[i+j*4];    
  return Matrix(a.m);
}

void Matrix::fill(const double &a)
{
  for (int i = 0; i < 16; i++)
    m[i] = a;
}

double Matrix::tr(void)
{
  double r = 0;
  for (int i = 0; i < 4; i++)
    r += m[4*i + i];
  return r;
}

void Matrix::perspective(const double &l, const double &t, const double &r, const double &b, const double &n, const double &f)
{
  /*double _m[16] =
  {
    (2*n)/(r-l),           0,    (r+l)/(r-l),                0,
              0, (2*n)/(t-b),    (t+b)/(t-b),                0,
              0,           0, -((f+n)/(f-n)), -((2*f*n)/(f-n)),
              0,           0,             -1,                1
  };
  operator*(Matrix(_m));*/
  m[0] = (2*n)/(r-l);
  m[1] = 0;
  m[2] = (r+l)/(r-l);
  m[3] = 0;
  m[4] = 0;
  m[5] = (2*n)/(t-b);
  m[6] = (t+b)/(t-b);
  m[7] = 0;
  m[8] = 0;
  m[9] = 0; 
  m[10] = -((f+n)/(f-n));
  m[11] = -((2*f*n)/(f-n));
  m[12] = 0;
  m[13] = 0;
  m[14] = -1;
  // should be 0 according to openGL docs...
  m[15] = 1;
}

void Matrix::I(void)
{
  for (int i = 0; i < 16; i++)
    m[i] = 0;

  for (i = 0; i < 4; i++)
    m[4*i + i] = 1;
}

// class Vector /////////////////////////////////////////////////////////////////////////////////////////////////////
Vector::Vector(void)
{
  x = y = z = x = y = z = 0;
  w = 1;
}

Vector::Vector(const Vector &v)
{
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
}

Vector::Vector(const double &_x, const double &_y, const double &_z, const double &_w)
{
  x = _x;
  y = _y;
  z = _z;
  w = _w;
}

Vector Vector::operator*(const double &s)
{
  return Vector(x*s, y*s, z*s);
}

Vector Vector::operator/(const double &s)
{
  return Vector(x/s, y/s, z/s);
}

Vector Vector::operator*=(const double &s)
{
  x*=s;
  y*=s;
  z*=s;
  
  return *this;
}

Vector Vector::operator+(const Vector &v)
{
  return Vector(x+v.x, y+v.y, z+v.z);
}

Vector Vector::operator-(const Vector &v)
{
  return Vector(x-v.x, y-v.y, z-v.z);
}

Vector Vector::operator=(const Vector &v)
{
  x = v.x*v.w;
  y = v.y*v.w;
  z = v.z*v.w;
  w = 1;

  return *this;
}

Vector &Vector::normalize(void)
{
  double l = length();

  x /= l;
  y /= l;
  z /= l;
  w = 1;

  return *this;
}

double Vector::dot(Vector v)
{
  return x*v.x+y*v.y+z*v.z;
}

Vector Vector::cross(Vector a)
{
  return Vector(
    (y*a.z) - (a.y*z),
    (z*a.x) - (a.z*x),
    (x*a.y) - (a.x*y));
}