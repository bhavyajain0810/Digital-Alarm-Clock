# Digital Clock with Alarm System

## Overview

A C++ console-based digital clock with alarm scheduling. The project demonstrates time tracking, event triggering, modular code design, input validation, and testable alarm logic.

## Features

- Real-time digital clock display
- Multiple alarm scheduling using `HH:MM:SS` format
- Alarm trigger detection
- Simulation mode for quick testing without waiting in real time
- Modular `ClockTime` and `AlarmScheduler` classes
- Assertion-based unit tests for parsing, ticking, and alarm events

## Build

```bash
g++ -std=c++14 -Wall -Wextra -pedantic src/digital_clock.cpp -o digital_clock
g++ -std=c++14 -Wall -Wextra -pedantic tests/test_alarm.cpp -o test_alarm
```

## Run

Real-time mode:

```bash
./digital_clock --alarm 07:30:00 --alarm 18:45:00
```

Simulation mode:

```bash
./digital_clock --simulate 23:59:55 10 --alarm 00:00:00
```

Run tests:

```bash
./test_alarm
```

## Concepts Practiced

- C++ programming
- OOP and modular design
- Time tracking and event triggering
- Input validation
- Command-line argument handling
- Unit testing with assertions

