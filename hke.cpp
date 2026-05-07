#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stdafx.h"
#include "hke.h"
#include "windows.h"
#include "winuser.h"


Hke::Hke(void)
{
  o1 = o2 = a1 = a2 = b1 = b2 = 0.0f;
  //I = NULL;
  tilt = 0; 
  scaling = 1000;
  color = 0xFFFFFF;  
  a, b, gamma = 0.0f;
  
  compScale = compRotate = 0.0f;
  axisH = axisH2 = 1;
  axisHke = axisK = axisK2 = 0;
  name = NULL;
}

Hke::~Hke(void)
{
  // iterate through list and remove/delete items
  int size = IList.GetSize();
  if (size < 1)return;
  for (int i = 0; i < size; i++)
    delete IList[i];

  if (name != NULL)delete[] name;
}

Intensity *Hke::getHK(int h, int k)
{
  // loop through and check if hk matches
  int size = IList.GetSize();
  for (int i = 0; i < size; i++)
    if (IList[i]->h == h && IList[i]->k == k)return IList[i];
  return NULL;
}

void Hke::addIntensity(Intensity *_I)
{
  IList.Add(_I);
}

Intensity *Hke::GetNrI(int nr)
{
  if (IList.GetSize() < nr)
    return IList[nr];

  return NULL;
}

void Hke::setName(const char *_name)
{
  if (name != NULL)delete[] name;

  if (_name != NULL)
  {
    name = new char[strlen(_name)+1];
    strcpy(name, _name);
  }
  else name = NULL;
}

int readHKE(char *filename, Hke *hke)
{
  FILE *file = fopen(filename, "r");
  if (file == NULL)
  {
    char msg[80];
    sprintf("Error opening file %s for reading", filename);
    MessageBox(NULL, msg, "Error", MB_OK);
    return -1;
  }

  int PassDone = 0;
  int FormatDone = 0;
  int WhatFormat = 0;
    
  int intensityCol = -1, hCol = -1, kCol = -1;
  
  char string[100];

  int done = 0;
  while (!done)
  {
    if (fgets(string, 100, file) == NULL)
    {
      if ((hke->a1 == 0 && hke->a2 == 0) || (hke->b1 == 0 && hke->b2 == 0))return 0;
      return 1; // end of file
    }

    /*
    1) Read origin and a and b
    2) Go all the way down to the Format string
    3) Get the column that the Iest (a) is in
    4) Read h, k and Iest and add the reflection to hke    
    */

    // read a, b and gamma
    if (string[0] == ';')
    {
      if (string[2] == 'a' && string[3] == '=')
      {
        // this is the Å information line
        char *tmp = string+4;
                           
        hke->a = atof(strtok(tmp, "Å"));
        strtok(NULL, "=");
        hke->b = atof(strtok(NULL, "Å"));
        strtok(NULL, "=");
        hke->gamma = atof(strtok(NULL, "\n"));
      }
    }       

    // read origin, a and b
    if (!PassDone)
    {
      if (strcmp(strtok(string, " "), ";Pass3") == 0)
      {
        char *Ostring = strtok(NULL, ")") + 2;
        char *Astring = strtok(NULL, ")") + 3;
        char *Bstring = strtok(NULL, ")") + 3;
      
        hke->o1 = atof(strtok(Ostring, ","));
        hke->o2 = atof(strtok(NULL, "\0"));

        hke->a1 = atof(strtok(Astring, ","));
        hke->a2 = atof(strtok(NULL, "\0"));
        
        hke->b1 = atof(strtok(Bstring, ","));
        hke->b2 = atof(strtok(NULL, "\0"));

        PassDone = 1;
      }
    }
    else
    {
      // check if this is the Format string
      if (!FormatDone)
      {              
        char *temp = strtok(string, " ");
        if (strcmp(temp, "Format:") == 0)
        {
          // this is the format string, read it and set 
          // hCol, kCol and intensityCol
          
          WhatFormat++;
          if (WhatFormat < 5)continue; // read only estimation pass 3

          char *key = strtok(NULL, " ");

          int i = 0;
          while (1)
          {
            if (strcmp(key, "h") == 0)
            {
              hCol = i;
              FormatDone++;
            }
            else if (strcmp(key, "k") == 0)
            {
              kCol = i;
              FormatDone++;
            }
            else if (strcmp(key, "a") == 0)
            {
              intensityCol = i;
              FormatDone++;
            }
          
            if (FormatDone >= 3)break;

            key = strtok(NULL, " ");

            i++;            
          }

          FormatDone = 1;
        }
        // else continue until the Format string is reached
      }
      else // only the values left to be read...
      {
        // read h, k and I
        char *value = strtok(string, " ");
        char *h = NULL;
        char *k = NULL;
        char *I = NULL;

        int i = 0;
        int count = 0;
        while (value != NULL)
        {
          if (string[0] == ';')
          {
            i = -1;
            break; // skip this line
          }       

          if (i == hCol)
          {
            h = value;
            count++;
          }
          else if (i == kCol)
          {
            k = value;
            count++;
          }
          else if (i == intensityCol)
          {
            I = value;
            count++;
          }

          if (count == 3)break;
          if (i > 32000)break;

          value = strtok(NULL, " ");

          i++;
        }
        if (i != -1)
          hke->addIntensity(new Intensity(atoi(h), atoi(k), atof(I)));
      }
    }
  }
  if ((hke->a1 == 0 && hke->a2 == 0) || (hke->b1 == 0 && hke->b2 == 0))return 0;
  return 1;
}