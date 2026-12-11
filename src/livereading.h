#ifndef LIVEREADING_H
#define LIVEREADING_H
 
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <cstdlib>

/**
 * @class LiveReading
 * @brief Represents heart rate sensor that collects live readings from user
 * 
 * @author Ella Goldman
 */

class LiveReading
{
    private:
        int age;
        int activity;

        /**
         * @brief generates random heart rate between low and high
         * 
         * @param low lowest possible heart rate for set age and activity
         * @param high highest possible hear rate for set age and activity
         * @return random heart rate 
         */
        static int RandomRate(int low, int high);

        /**
         * @brief generates a new rate value that is within 10 of previous value
         * 
         * @param previous the rate that is last generated
         * @return next rate within 10 of previous
         */
        static int NextRates(int previous); 

    public:
        /**
         * @brief Constructs a live reading with age and activity
         */
        LiveReading(int age, int activity);

        /**
         * @brief determines age group of user depending on their age
         * 
         * @return age < 3: toddler, 2 < age < 12: child, age > 11: adult
         */
        std::string AgeGroup() const;

        /**
         * @brief determines lowest rate possible for set age and activity
         * 
         * @return lowest rate possible using age and activity values
         */
        int LowRate() const;

        /**
         * @brief determines highest rate possible for set age and activity
         * 
         * @return highest rate possible using age and activity values
         */
        int HighRate() const;

        /**
         * @brief checks to see if rate is out of normal range and prints warning if so
         * 
         * @param rate heart rate to check
         * @return false if rate is out of range
         */
        bool CheckHeartRate(int rate) const; //prints warning and returns false if rate is out of range

        /**
         * @brief prints 10 readings over 10 seconds, each reading is within 10 of the previous reading
         * 
         * @param count number of readings to print (sometimes less than 10)
         * @return vector of 10 (or fewer) readings 
         * @note program caps at 50 readings, if TenReadings is called when there isnt space for 10 readings, 
         *       will print out 'count' number of readings instead.
         */
        std::vector<int> TenReadings(int count) const; //prints 10 readings over 10 seconds
};
 
#endif