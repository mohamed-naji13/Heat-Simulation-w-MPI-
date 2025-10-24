#include "material.h"
#include <stdio.h>
#include <stdlib.h>

int initMaterial(material *aMaterial, unsigned int Nx, unsigned int Ny, float dx, float dy, float alpha)
{
aMaterial->Nx = Nx;
aMaterial->dx = dx;
aMaterial->Ny = Ny;
aMaterial->dy = dy;
aMaterial->alpha = alpha;
return 0;
}
