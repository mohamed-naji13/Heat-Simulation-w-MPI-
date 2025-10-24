#Write Up
###Question 1
A material has the basic values for the equation that will be later passed to a CheckPtTIme and sim. The sim takes these values and then applies them to the equation and updates the temperature matrix one step at a time. Lastly, checkPtTime takes the snapshots while the simulation is occouring and the matrix is being updated.

###Question 2
My first test case was to test if the cleanUpCheckPt function worked. I was atempting to check if memory was actually deallocated when it was called. This test is different from the provided tests because there was not already a test to check if this function worked. If the memory is freed 0 is returned and if it is not then 1 is returned. My second test was to check if calcNSnaps worked.

###Question 3
I could not get the python script to run.

###Question 4
The temperature does not decrease at boundary points.

###Question 5
I could not get the python script to run.

###Question 6
You would decide to do this becuase you can see actual changes in the data versus very small ones that may be hard to notice. It is also easier to evaluate the data when there aren't as many snapshots.

###Question 7
I had several issues with my code that I did not have enough time to correct. I first noticed these issues when running the provided tests. All tests passed except the last 2 in unitTestSim. The first failure is a result of my boundry condition being incorrect. I had to comment out if statement because it was causing a segentation fault. I'm not sure wether this is because the condition being incorrect or if im improperly allocating the memory. I will have to write more tests to figure out what is causing the issue, it very well could be both. My second failure is probably a result of coding the equation incorrectly but this could also be a result of the boundary values being incorrect. This also could be the result of improperly creating the original array. I will have to change the python script to output the values of the temperature as it changes to see what is really going on. This leads me to my last problem, I could not get the python script to run. The console told me that it would not recognize numpy on the line: (import numpy as np). I'm currenntly in CMDA 2006 and learning python but I do not understand why this error would occour as I use this all the time. It may be a result of other errors in my code but I will have to figure that out.