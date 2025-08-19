// author: Jens M. Schmidt
#pragma once

#include <chrono>			// time measurement
#include <ostream>			// cout, endl

#ifdef OGDF_SYSTEM_WINDOWS
	#include <Windows.h>	// CPU time on Windows: GetProcessTimes, GetCurrentProcess, FILETIME
#endif


// Provides CPU and Wall time functions
// As clock() does not implement CPU time correctly in Visual Studio, there is a work-around for Windows systems.
class MeasureTime {
public:
	// Constructor, starts time measurement
	MeasureTime();

	// returns the time the steady clock was started
	const std::chrono::steady_clock::time_point& getStartWallTime() const {
		return startWallTime;
	}

	// returns the elapsed CPU time to start in microseconds
	std::chrono::microseconds elapsedCPUTime() const;

	//  returns the elapsed Wall time to start in microseconds (i.e. the time spend disregarding how long the process was on CPU)
	std::chrono::microseconds elapsedWallTime() const {
		return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - startWallTime); // number of microseconds Wall time difference to start
	}

	// outputs parameter time to ostream out
	static void outputTime(std::chrono::microseconds time, std::ostream& out) ;

private:
	std::chrono::microseconds startCPUTime; // start CPU cycles counter in microseconds
	std::chrono::steady_clock::time_point startWallTime; // start Wall time counter
};
