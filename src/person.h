#ifndef PERSON_H
#define PERSON_H

/**
 * @class Person
 * @brief Holds user's age
 * Used by HeartRate and LiveReading class to determine highest and lowest heartrates
 * @author Micheal Morales
 */
class Person
{
    private:
        int age;
    public:
        /**
         * @brief Constructs an age with default value 18
         */
        Person();

        /**
         * @brief Sets age value to a
         * 
         * @param a age of user
         * @note a must be a positive integer, ageSet in main.cpp validates and asks user to enter age again if out of range
         */
        void setAge(int a);

        /**
         * @brief Retrieves age value
         * 
         * @return value of age
         */
        int getAge() const;
};

#endif