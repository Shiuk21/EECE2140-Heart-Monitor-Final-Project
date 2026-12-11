#ifndef ACTIVITY_H
#define ACTIVITY_H

/**
 * @class Activity
 * @brief Holds user's current activity level
 * Used by HeartRate and LiveReading class to determine highest and lowest heartrates
 * @author Ella Goldman
 */

class Activity
{
    private:
        int activity;
        // 1 = at rest
        // 2 = walking
        // 3 = working out
    public:
        /**
         * @brief Constructs an Activity with default value 1
         */
        Activity();

        /**
         * @brief Sets activity value to a
         * 
         * @param a selected user activity (1 = at rest, 2 = walking, 3 = working out)
         * @pre a must be an integer between 1-3, activitySet in main.cpp validates and sets a to 1 if out of range
         */
        void setActivity(int a);

        /**
         * @brief Retrieves activity value
         * 
         * @return value of activity
         */
        int getActivity () const;
};

#endif