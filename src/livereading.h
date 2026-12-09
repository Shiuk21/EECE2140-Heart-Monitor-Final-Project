#ifndef LIVEREADING_H
#define LIVEREADING_H
 
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <cstdlib>
 
//Ella's Class
/*
Ages and heart rates:
- toddler: 0-2 years, bpm: 98-104, changes due to activity
- child: 3-11 years, bpm: 80-118, changes due to activity
- adult: 12+ years, bpm: 60-100, changes due to activity
*/

class LiveReading
{
    private:
        int age;
        int activity;
        static int RandomRate(int low, int high); //random heartrate between low and high
        static int NextRates(int previous); //next bpm within 10 of previous value

    public:
        LiveReading(int age, int activity); //constructor
        std::string AgeGroup() const; //toddler, child, adult
        int LowRate() const; //lowest rate possible for set age & activity
        int HighRate() const; //highest rate possible for set age & activity
        bool CheckHeartRate(int rate) const; //prints warning and returns false if rate is out of range
        std::vector<int> TenReadings(int count) const; //prints 10 readings over 10 seconds
};
 
#endif