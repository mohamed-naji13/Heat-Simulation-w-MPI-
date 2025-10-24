buildUnitMat:
	gcc test/unitTestMat.c code/material.c -o obj/unitTestMat -lm

runUnitMat:
	./obj/unitTestMat

buildUnitChkPt:
	gcc test/unitTestCheckPt.c code/material.c code/checkPt.c code/simulation.c -o obj/unitTestChkPt -lm

runUnitChkPt:
	./obj/unitTestChkPt

buildUnitSim:
	gcc test/unitTestSim.c code/material.c code/checkPt.c code/simulation.c -o obj/unitTestSim -lm

runUnitSim:
	./obj/unitTestSim

buildPointSim:
	gcc test/pointSim.c code/material.c code/checkPt.c code/simulation.c -o obj/pointSim -lm

runPointSim:
	./obj/pointSim

# before you run the rule below, make sure you have X forwarding enabled (-X flag when you ssh in), and have loaded the Anaconda module
plotPointSim:
	python test/readPlotSnaps.py results/pointTest.txt results/pointPlots


buildPointSkip:
	gcc test/pointSimSkip.c code/material.c code/checkPt.c code/simulation.c -o obj/pointSkip -lm

runPointSkip:
	./obj/pointSkip

# before you run the rule below, make sure you have X forwarding enabled (-X flag when you ssh in), and have loaded the Anaconda module
plotPointSkip:
	python test/readPlotSnaps.py results/pointTestSkip.txt results/skipPlots



buildAll:
	make buildUnitMat
	make buildUnitChkPt
	make buildUnitSim
	make buildPointSim
	make buildPointSkip

# note: need X forwarding enabled and to have Anaconda loaded before plotting scripts run
runAll:
	make runUnitMat
	make runUnitChkPt
	make runUnitSim
	make runPointSim
	make plotPointSim
	make runPointSkip
	make plotPointSkip

clean:
	rm -f obj/unitTestMat
	rm -f obj/unitTestChkPt
	rm -f obj/unitTestSim
	rm -f obj/pointSim
	rm -f obj/pointSkip
	rm -f results/*.txt
	rm -f results/*.png
