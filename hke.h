#ifndef READHKE_H
#define READHKE_H

class Intensity
{
public:
  int h, k;
  double I;
  double x, y; // used by OnDrawGL to speed up drawing
  float pointSize;  

  Intensity(int _h, int _k, double _I)
  {
    h = _h;
    k = _k;
    I = _I;
    x = 0;
    y = 0;
    pointSize = 0.0f;
  }
};

class Hke
{
public:
  double o1, o2, a1, a2, b1, b2, a, b, gamma;
  CArray<Intensity*, Intensity*> IList;
  int color;
  int tilt,
    scaling;
  char *name;

  double 
    compScale, 
    compRotate;
  int axisH, axisK, axisHke, axisH2, axisK2;

  Hke(void);
  ~Hke(void);

  Intensity *GetNrI(int nr);
  Intensity *getHK(int h, int k);
  char *getName(void){return name;}
  void setName(const char *_name);

  void addIntensity(Intensity *_I);
};

int readHKE(char *filename, Hke *hke);

#endif