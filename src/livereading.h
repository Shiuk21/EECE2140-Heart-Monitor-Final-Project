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
 
//set age groups
std::string AgeGroup(int age)
{
    if (age < 3)  
        return "toddler";
    else if (age < 12) 
        return "child";
    else 
        return "adult";
}
 
//low heart rates
int LowRate(int age, int activity)
{
    if (age < 3)  
        return 98;
    else if (age < 12) 
    {
        if (activity == 3)
            return 90;
        else
            return 80;
    }
    else if (age < 55)
    {
        if (activity == 1)
            return 60;
        else if (activity == 2)
            return 70;
        else 
            return 85;
    }
    else 
    {
        if (activity == 1)
            return 60;
        else if (activity == 2)
            return 70;
        else
            return 75;
    }
}
 
//high heart rates
int HighRate(int age, int activity)
{
    if (age < 3)  
    {
        if (activity == 1)
            return 104;
        else
            return 140;
 
    }
    else if (age < 12) 
    {
        if (activity == 1)
            return 118;
        else if (activity == 2)
            return 125;
        else
            return 160;
    }
    else if (age < 55)
    {
        if (activity == 1)
            return 100;
        else if (activity == 2)
            return 140;
        else 
            return 190;
    }
    else 
    {
        if (activity == 1)
            return 100;
        else if (activity == 2)
            return 112;
        else
            return 128;
    }
}
 
//random bpm generator
int RandomRate(int low, int high)
{
    return low + rand() % (high - low + 1);
}
 
//next random rates, staying within a range of 10 from the previous heart rate
int NextRates(int previous)
{
    int change = RandomRate(1, 10); //pick from 1-10 (range of what bpm it will change to)
    if (RandomRate(0, 1) == 0) //50 percent chance of the next line happening
        change = -change; //if result of prev line is 0 (out of 0 or 1) then make the shift negative, if not, remain positive
 
    int next = previous + change; // apply change to heart rate
    if (next < 20 || next > 220)  // if the new heart rate is too low or high, don't change the last heart rate
        next = previous;
    return next;
}
 
// checks if the heart rate is outside a healthy range, prints error if yes
bool CheckHeartRate(int rate, int age, int activity)
{
    if (rate < LowRate(age, activity))
    {
        std::cout << "  Warning! Your heart rate is very low! (" << rate << " bpm, normal heart rate for a "
                  << AgeGroup(age) << " is " << LowRate(age, activity) << "-" << HighRate(age, activity)
                  << ")." << std::endl;
        return false;
    }
    if (rate > HighRate(age, activity))
    {
        std::cout << "  Warning! Your heart rate is too high! (" << rate << " bpm, normal heart rate for a "
                  << AgeGroup(age) << " is " << LowRate(age, activity) << "-" << HighRate(age, activity)
                  << ")." << std::endl;
        return false;
    }
    return true;
}
 
 
//prints 10 heart rates in 10 seconds, checking each one for if they are in range
std::vector<int> LiveReading(int age, int activity, int count = 10)
{
    std::vector<int> readings; //empty array { }
    int rate = RandomRate(LowRate(age, activity), HighRate(age, activity)); //print first reading within the given normal range for age
 
    for (int i = 1; i <= count; i++)
    {
        if (i > 1)
            rate = NextRates(rate); //each reading after the initial one must be within 1-10 of the last
 
        readings.push_back(rate); //push_back adds a new item into the vector making sure that the vector can get bigger/be added to
        std::cout << "[" << i << "/" << count << "] " << rate << " bpm" << std::endl;
        CheckHeartRate(rate, age, activity); //prints a warning if the bpm is too high or too low
 
        if (i < count)
            std::this_thread::sleep_for(std::chrono::seconds(1)); //wait 1 second between printing another reading
            //this_thread tells the code to refer to the thread the code is running on, its another way to do it instead of ctime
            //this is the syntax used to tell the code to wait 1 second in between printing each reading so they come out slower
            //chrono is a library that tells the code to do it chronologically in time, telling the code time unit like seconds in this case
    }
 
    std::cout << "Reading complete." << std::endl;
    return readings;
}
 
#endif