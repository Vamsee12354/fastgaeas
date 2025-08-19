 // author: Jens M. Schmidt

#include "MeasureTime.h"

// #include <bits/chrono.h>
#include <chrono>
#include <iomanip>				// setw(), setfill()


MeasureTime::MeasureTime() {
	// start CPU time (on Windows, startCPU is irrelevant, as elapsedCPUTime() measures the processor time)
	auto temp = std::chrono::duration<double>((long double)clock() / (double)CLOCKS_PER_SEC); // converts double of seconds into duration
	startCPUTime = std::chrono::duration_cast<std::chrono::microseconds>(temp);
	// start Wall time
	startWallTime = std::chrono::steady_clock::now(); // start Wall time counter (time spend disregarding how long the process was on CPU)
}

void MeasureTime::outputTime(std::chrono::microseconds time, std::ostream& out) {
	//auto& time = chrono::system_clock::now().time_since_epoch(); // test with this time (= time since 1.1.1970)
	auto y = std::chrono::duration_cast<std::chrono::years>(time); time -= y;
	auto d = std::chrono::duration_cast<std::chrono::days>(time); time -= d;
	auto h = std::chrono::duration_cast<std::chrono::hours>(time); time -= h;
	auto m = std::chrono::duration_cast<std::chrono::minutes>(time); time -= m;
	auto s = std::chrono::duration_cast<std::chrono::seconds>(time); time -= s;
	out << y.count() << "y" << d.count() << "d " << std::setw(2) << std::setfill('0') << h.count() << ":" << std::setw(2) << std::setfill('0') << m.count() << ":" << std::setw(2) << std::setfill('0') << s.count() << "." << std::setw(6) << time.count() << "s";
}

std::chrono::microseconds MeasureTime::elapsedCPUTime() const {
#if defined(FG_MSVC)
	FILETIME createTime, exitTime, kernelTime, userTime; // A file time is a 64-bit value that represents the number of 100-nanosecond intervals that have elapsed since 12:00 A.M. January 1, 1601 Coordinated Universal Time (UTC).
	if (GetProcessTimes(GetCurrentProcess(), &createTime, &exitTime, &kernelTime, &userTime) == 0) {
		cerr << std::endl << "GetProcessTime error" << std::endl; exit(1);
	}
	auto temp = chrono::duration<double>((double)(userTime.dwLowDateTime | ((unsigned long long)userTime.dwHighDateTime << 32)) * 0.0000001); // convert userTime (time since start of the process) to seconds
	return chrono::duration_cast<chrono::microseconds>(temp);
#else // posix (since clock() returns Wall time in windows)
	auto temp = std::chrono::duration<double>((long double)clock() / (double)CLOCKS_PER_SEC); // converts double of seconds into duration
	return std::chrono::duration_cast<std::chrono::microseconds>(temp - startCPUTime);
#endif
}
