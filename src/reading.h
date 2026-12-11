//Rachel's Class
#ifndef READING_H
#define READING_H

/**
 * @class Reading
 * @brief Represents device that takes one reading, either manual input or sensor read (randomly generated)
 * 
 * @author Rachel Hsu
 */
class Reading
{
    private:
        //determines whether user is entering a heart rate value (false) or if program is simulating one (true)
        bool live_reading;
    public:
        /**
         * @brief Constructs a reading with default value 0
         */
        Reading();

        /**
         * @brief Sets live_reading value to a
         * 
         * @param a live_reading, true to generate a value; false to enter a value
         */
        void setReading(bool a);

        /**
         * @brief Retrieves live_reading value
         * 
         * @return whether user wants a live reading
         */
        bool getReading() const;

        /**
         * @brief stores rate value either generated if live_reading is true or user input if live_reading is false
         * 
         * @return heart rate value 
         * @note rejects non-integer user input 
         * @note randomly generate value is between 60-100
         */
        int takeReading() const;
};
#endif