#include <stdio.h>
#include <stdlib.h>
#include "../code/material.h"
#include "../code/checkPt.h"
#include "../code/simulation.h"

int testSimSkip(sim *aSim){
int x;
for(x=0; x<200; x++){
temp = oneStep(aSim);
if(x%4==0)
	printf(temp);

}


};



int main(){

float alpha = 5;
unsigned int Nx =90;
unsigned int Ny =50;
float dx = 1.5;
float dy = 1;
float dt = .04;
float B = 2;




}
