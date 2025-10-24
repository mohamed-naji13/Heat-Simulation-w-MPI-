#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "simulation.h"
#include "material.h"
#include "checkPt.h"




// Calculate the maximum stable time step allowed following CFL condition
float calcMaxTimeStep(sim *thisSim){
	// CFL condition for 2D heat equation is dt <= min(dx^2,dy^2)/(4*alpha)
	// get properties of the material and discretization

	// --------------------YOUR CODE HERE----------------------------
	
	float dtMax;
	if((thisSim->thisMaterial)->dx*(thisSim->thisMaterial)->dx<(thisSim->thisMaterial)->dy*(thisSim->thisMaterial)->dy)
		dtMax = ((thisSim->thisMaterial)->dx*(thisSim->thisMaterial)->dx)/(4*(thisSim->thisMaterial)->alpha);
	else
		dtMax = ((thisSim->thisMaterial)->dy*(thisSim->thisMaterial)->dy)/(4*(thisSim->thisMaterial)->alpha);	
	// --------------------------------------------------------------

	return dtMax;
};

// Initialize the initial state (temperature matrix at T = 0, copied from valsForInitState) and current state of the system (matrix of temperature values).
// Note: initializing the simulation does not also initialize the material. Do that separately before calling this, and make sure your alpha matrix is filled in (for max time step calculation).
int initSim(sim *thisSim, float timeStep, float *valsForInitState, float bdryVal, material *thisMaterial){
	// return flag, 0 if okay, 1 if not
	int flag = 0;

	// tie this simulation to a material
	thisSim->thisMaterial = thisMaterial;	

	// calculate maximum allowed stable time step (CFL condition)
	thisSim->dtMax = calcMaxTimeStep(thisSim); // maximum stable time step
	thisSim->dt = timeStep;
	if(timeStep >= thisSim->dtMax){  // if too large a time step is requested, send out a warning
		printf("WARNING: In initSim(), requested time step exceeds stability limit. Unphysical behavior is likely. \n");
		flag = 1;
	} 


	// -------------------YOUR CODE HERE (outline provided)-----------------

	// start out at time index 0
	thisSim->currentTimeIdx = 0;
	// create space for initial state and fill in values
	//thisSim->initState = valsForInitState;
	thisSim->bdryVal = bdryVal;
	thisSim->thisMaterial = thisMaterial;
	// add boundary conditions
//	if(thisMaterial->Nx < bdryVal && thisMaterial->Ny < bdryVal)
//{
	// create state for current state and fill in with initial state values
//Reference 1	
thisSim->currentState = (float *)malloc(sizeof(float)*thisMaterial->Nx*thisMaterial->Ny);
	int i;
	int j;
	for(i = 0; i < thisMaterial->Nx; i++)
		{
		for(j = 0; j < thisMaterial->Ny; j++)
			{
			thisSim->currentState[i*thisMaterial->Ny + j] = valsForInitState[i*thisMaterial->Ny + j];
			}
		}
	// create state for current state
	thisSim->priorState = (float *)malloc(sizeof(float)*thisMaterial->Nx*thisMaterial->Ny);
	if((thisSim->priorState == NULL) || (thisSim->currentState == NULL)) flag = 1;

//}
	// --------------------END OF  YOUR CODE--------------------------------

	// return a 0 if all was ok, but a 1 if there were issues
	return flag;
};

// Move the simulation forward by one time step
int oneStep(sim *thisSim){
	//i grab the prior state and current (i.e. to update) state
	float *newState = thisSim->currentState;
	float *priorState = thisSim->priorState; 

	// if you run into problems return a 1
	if((newState == NULL) || (priorState == NULL)){ 
		printf("WARNING: null pointer for state encountered in oneStep() \n");
		return 1;
	}

	// grab the dimensions and material properties
	int nCols  = (thisSim->thisMaterial)->Nx;
	int nRows  = (thisSim->thisMaterial)->Ny;
	float dx = (thisSim->thisMaterial)->dx;
	float dy = (thisSim->thisMaterial)->dy;
	float alpha = (thisSim->thisMaterial)->alpha;
//Reference 1
	// go one entry at a time filling in newState based on the values in priorState and boundary
	// ---------------------YOUR CODE HERE -------------------------------------
		int i,j;
	        for(i = 0; i < nCols; i++)
                {
                for(j = 0; j < nRows; j++)
                        {
                        if(i == 0 || j == 0)
			{
			newState[i*nCols + j] = thisSim->bdryVal;
			}
			else
			{		
			newState[i*nCols + j] = newState[i*nCols + j] +thisSim->dt*alpha*((newState[i*nCols+j+1]-(2*newState[i*nCols+j])+newState[i*nCols+j-1])/(dy*dy))
			+( (newState[((i+1)*nCols)+j]-(2*newState[i*nCols+j])+(newState[((i-1)*nCols)+j]))/(dx*dx));

			}
                        }
                }
	// ---------------------END YOUR CODE --------------------------------------


	// Now that the new state is all updated and the prior state is no longer needed,
	// copy the values in newState into priorState, and move onto the next time step.
	thisSim->currentTimeIdx = thisSim->currentTimeIdx + 1; // have completed a time step
	int row, col;
	for(row=0; row<nRows; ++row){
		for(col=0; col<nCols; ++col){
			int idx = (row*nCols) + col;
			priorState[idx] = newState[idx];
		}
	}

	// since no problems were found earlier, return a 0
	return 0;

};

// Simulate nSteps time steps and record snapshots of the whole temperature field
// every stepsPerCheckPt time steps. runSim does do the initialization of the checkPtTime
// struct automatically at the beginning of the simulation.
// Note: running the simulation doesn't also initialize the sim or the material. Do them separately.
int runSim(sim *thisSim, int nSteps, int stepsPerCheckPt, checkPtTime *theseTimes){
	int flag = 0; // return flag, 0 if no problem, but nonzero if there's a problem

	// do the initialization of the checkpointing struct
	int nSnaps = calcNSnaps(nSteps,stepsPerCheckPt);
	int checkPtInitFlag = initCheckPtTime(theseTimes, thisSim->thisMaterial, thisSim, nSnaps);
	if(checkPtInitFlag){
		printf("WARNING: issue initializing checkpoint in runSim \n");
		flag =  checkPtInitFlag;
	}

	// run through the steps
	int step;
	recordSnap(theseTimes); // always record 0th  time step
	for(step=1; step<nSteps; ++step){
		int stepFlag = oneStep(thisSim);
		if(stepFlag){
			printf("WARNING: issue in simulation at %d time step \n",step);
			flag = stepFlag;
		}
		if(step % stepsPerCheckPt == 0) recordSnap(theseTimes); // this checks if a checkpoint needs to be recorded, and records it if needed
	}
	return flag;

};

// deallocate memory associated with currentState, priorState, initState and all boundary conditions
int cleanupSim(sim *thisSim){
	// ---------------------YOUR CODE HERE -----------------------------
//	free(thisSim);
	thisSim->currentState = NULL;
	thisSim->priorState = NULL;
	thisSim->initState = NULL;
	//thisSim->dtMax = NULL;
	//thisSim->dt =NULL;
	thisSim->thisMaterial = NULL;
	//thisSim->bdryVal = NULL;

	if(thisSim != NULL)
		return 1;	
	// -----------------------------------------------------------------
	return 0;
};

