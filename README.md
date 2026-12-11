# Wearable Heart Rate Monitor

A C++ menu-driven program that simulates heart rate readings and checks whether they're normal based on the user's age and activity level.

## Team 
- Michael Morales
- Ella Goldman
- Rachel Hsu

## Build Instructions 
Requires a C++ compiler such as g++. 

From the repository root, run:
```
g++ src/*.cpp -o heartmonitor
```
## Run Instructions 
```
./heartmonitor
```

## Features
- Set your age and activity level (resting, walking, or working out)
- Enter your own heart rate or generate a simulated reading
- Run a 10-second live reading with warnings for abnormal values
- View a session summary of all readings, including the minimum and maximum

## Usage
After starting the program, press Enter, then choose from the menu:

| Option | Action |
|--------|--------|
| 1 | Set your age |
| 2 | Choose your activity level | 
| 3 | Read your heart rate (manual, single generated, or 10-second live reading) |
| 4 | Display session summary |
| 0 | Exit |

Your age must be set before reading your heart rate.

## Normal Ranges
These are the normal heart rate ranges for each age group and their activity level

| Age | Rest | Walking | Working Out |
|-----|------|---------|-------------|
| 1-3 | 98-104 bpm | 98-140 bpm | 98-140 bpm |
| 4-11 | 80-118 bpm | 80-125 bpm | 90-160 bpm |
| 12-54 | 60-100 bpm | 75-140 bpm | 85-190 bpm |
| 55+ | 60-100 bpm | 70-112 bpm | 75-112 bpm |

## Project Structure
| File | Purpose |
|------|---------|
| `main.cpp` | Menu and program flow |
| `person.h/.cpp` | Stores the user's age |
| `activity.h/.cpp` | Stores the user's activity level |
| `reading.h/.cpp` | Takes a manual or simulated reading |
| `heartrate.h/.cpp` | Validates readings, checks normal ranges, and stores session history |
| `livereading.h` | Runs the 10-second live reading |

## Limitations and Future Work
Heart rates are simulated rather than measured. The next step would be connecting a physical sensor to take real readings.

