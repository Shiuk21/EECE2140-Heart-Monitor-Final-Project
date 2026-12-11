#ifndef HEARTRATE_H
#define HEARTRATE_H
#include <vector>
 
/**
 * @class HeartRate
 * @brief Represents heart rate monitor that holds user's current heart rate and analyzes the value
 * 
 * @author Micheal Morales
 */

class HeartRate
{
    private:
        int rate;
        std::vector<int> history; //vector that stores all heart rates recorded in one session
    public:
        /**
         * @brief Constructs a heartrate with default rate 0 
         */
        HeartRate();

        /**
         * @brief Sets rate value to r and adds it to the history vector if it is a possible heartrate value
         * 
         * @param r integer heart rate value
         * @return true if r is a possible heart rate value, false if not
         * @note values < 30 and > 240 are rejected
         */
        bool setRate(int r);

        /**
         * @brief retrieves heart rate value
         * 
         * @return integer value of rate
         */
        int getRate() const;

        /**
         * @brief retrieves number of readings in one session by finding size of history vector
         * 
         * @return number of readings in one session
         * @author Rachel Hsu
         */
        int getCount() const;

        /**
         * @brief Checks if rate is within the normal range given the user's age and activity
         * 
         * @param age of user
         * @param activity user is currently engaging in
         * @return true if rate is within normal range, false if not. normal range depends on age and activity.
         */
        bool isNormal(int age, int activity) const;

        /**
         * @brief calculates average of all heart rates recorded in one session
         * 
         * @return average of all values in history vector
         * @note doesnt allow division by zero if no readings were recorded
         * @author Rachel Hsu
         */
        double getAverage() const;

        /**
         * @brief finds minimum heart rate recorded during a session
         * 
         * @return minimum heart rate during the session
         * @author Rachel Hsu
         */
        int getMin() const;

        /**
         * @brief finds maximum heart rate recorded during a session
         * 
         * @return maximum heart rate during the session
         * @author Rachel Hsu
         */
        int getMax() const;

        /**
         * @brief prints all heart rate readings recorded in one session
         * 
         * @author Rachel Hsu
         */
        void displayHistory() const;
};
 
#endif