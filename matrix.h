#ifndef MATRIX_H
#define MATRIX_H

#include <math.h>
#include <stdio.h>
//#include "linked.h"

#define pi 3.14159265358979323846f

class Vector;

class Matrix
{
public:
  double m[16];
  
  Matrix(const Matrix &a);
  Matrix(void);
  Matrix(const double a[16]);

  ~Matrix(void);

  // matrix operators
  Matrix operator=(const Matrix&);
  Matrix operator*(const Matrix&);
  Matrix operator*=(const Matrix&);
  Matrix operator*(const double&);
  Matrix operator*=(const double&);
  Matrix operator+(const Matrix&);
  Matrix operator-(const Matrix&);

  // translation operators
  Matrix operator=(const Vector&);
  Matrix operator+(const Vector&);
  Matrix operator+=(const Vector&);
  Matrix operator-(const Vector&);
  Matrix operator-=(const Vector&);
  Vector operator*(const Vector&);
  
  void rotate(
    const double &deg,
    const Vector &v);
  Matrix T(void);
  void fill(const double &a);
  double tr(void);
  // left, top, right, bottom, near, far
  void perspective(const double &l, const double &t, const double &r, const double &b, const double &n, const double &f);

  void I(void);
};

class Mesh;

inline double sqr(const double &a)
{
  return a*a;
}

class Vector// : public LinkedList
{
public:
  double x, y, z, w;
  
public:
  Vector(void);
  Vector(const Vector &v);
  Vector(const double &_x, const double &_y, const double &_z, const double &_w = 1);
  Vector operator*(const double&);
  Vector operator/(const double&);
  Vector operator*=(const double&);
  Vector operator+(const Vector &v);
  Vector operator-(const Vector &v);
  Vector operator=(const Vector &v);
  double dot(Vector v);
  Vector cross(Vector a);
  double length(void)
  {
    return sqrt(sqr(x)+sqr(y)+sqr(z));
  }
  Vector &normalize(void);
};


#endif