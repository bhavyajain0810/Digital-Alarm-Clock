#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

class ClockTime {
private:
    int hour_;
    int minute_;
    int second_;

public:
    ClockTime() : hour_(0), minute_(0), second_(0) {}

    ClockTime(int hour, int minute, int second)
        : hour_(hour), minute_(minute), second_(second) {
        if (hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) {
            throw std::invalid_argument("Time must be in HH:MM:SS 24-hour format");
        }
    }

    static ClockTime parse(const std::string& value) {
        if (value.size() != 8 || value[2] != ':' || value[5] != ':') {
            throw std::invalid_argument("Time must be in HH:MM:SS format");
        }

        int hour = parse_two_digits(value.substr(0, 2), "hour");
        int minute = parse_two_digits(value.substr(3, 2), "minute");
        int second = parse_two_digits(value.substr(6, 2), "second");
        return ClockTime(hour, minute, second);
    }

    static ClockTime now() {
        std::time_t raw_time = std::time(nullptr);
        std::tm* local = std::localtime(&raw_time);
        if (local == nullptr) {
            throw std::runtime_error("Unable to read local time");
        }
        return ClockTime(local->tm_hour, local->tm_min, local->tm_sec);
    }

    void tick() {
        ++second_;
        if (second_ == 60) {
            second_ = 0;
            ++minute_;
        }
        if (minute_ == 60) {
            minute_ = 0;
            ++hour_;
        }
        if (hour_ == 24) {
            hour_ = 0;
        }
    }

    std::string to_string() const {
        std::ostringstream output;
        output << std::setfill('0')
               << std::setw(2) << hour_ << ':'
               << std::setw(2) << minute_ << ':'
               << std::setw(2) << second_;
        return output.str();
    }

    bool operator<(const ClockTime& other) const {
        if (hour_ != other.hour_) {
            return hour_ < other.hour_;
        }
        if (minute_ != other.minute_) {
            return minute_ < other.minute_;
        }
        return second_ < other.second_;
    }

    bool operator==(const ClockTime& other) const {
        return hour_ == other.hour_ &&
               minute_ == other.minute_ &&
               second_ == other.second_;
    }

private:
    static int parse_two_digits(const std::string& value, const std::string& field_name) {
        if (value.size() != 2 || !std::isdigit(value[0]) || !std::isdigit(value[1])) {
            throw std::invalid_argument(field_name + " must contain two digits");
        }
        return (value[0] - '0') * 10 + (value[1] - '0');
    }
};

class AlarmScheduler {
private:
    std::set<ClockTime> alarms_;
    std::set<ClockTime> triggered_;

public:
    void add_alarm(const ClockTime& alarm_time) {
        alarms_.insert(alarm_time);
    }

    bool should_trigger(const ClockTime& current_time) {
        if (alarms_.find(current_time) == alarms_.end()) {
            return false;
        }

        if (triggered_.find(current_time) != triggered_.end()) {
            return false;
        }

        triggered_.insert(current_time);
        return true;
    }

    std::size_t alarm_count() const {
        return alarms_.size();
    }
};

void print_usage() {
    std::cout
        << "Usage:\n"
        << "  digital_clock --alarm HH:MM:SS [--alarm HH:MM:SS ...]\n"
        << "  digital_clock --simulate HH:MM:SS seconds [--alarm HH:MM:SS ...]\n";
}

void sleep_one_second() {
#ifdef _WIN32
    Sleep(1000);
#else
    sleep(1);
#endif
}

int parse_positive_seconds(const std::string& value) {
    std::istringstream input(value);
    int seconds = 0;
    input >> seconds;
    if (!input || !input.eof() || seconds <= 0) {
        throw std::invalid_argument("Simulation seconds must be a positive integer");
    }
    return seconds;
}

void run_simulation(ClockTime current_time, int seconds, AlarmScheduler& scheduler) {
    for (int i = 0; i < seconds; ++i) {
        std::cout << current_time.to_string();
        if (scheduler.should_trigger(current_time)) {
            std::cout << "  ALARM";
        }
        std::cout << '\n';
        current_time.tick();
    }
}

void run_realtime(AlarmScheduler& scheduler) {
    while (true) {
        ClockTime current_time = ClockTime::now();
        std::cout << '\r' << current_time.to_string();
        if (scheduler.should_trigger(current_time)) {
            std::cout << "  ALARM";
        }
        std::cout << std::flush;
        sleep_one_second();
    }
}

#ifndef DIGITAL_CLOCK_NO_MAIN
int main(int argc, char* argv[]) {
    try {
        AlarmScheduler scheduler;
        bool simulate = false;
        ClockTime simulation_start;
        int simulation_seconds = 0;

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--alarm") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("--alarm requires HH:MM:SS value");
                }
                scheduler.add_alarm(ClockTime::parse(argv[++i]));
            } else if (arg == "--simulate") {
                if (i + 2 >= argc) {
                    throw std::invalid_argument("--simulate requires start time and seconds");
                }
                simulate = true;
                simulation_start = ClockTime::parse(argv[++i]);
                simulation_seconds = parse_positive_seconds(argv[++i]);
            } else {
                throw std::invalid_argument("Unknown argument: " + arg);
            }
        }

        if (argc == 1) {
            print_usage();
            return 1;
        }

        if (scheduler.alarm_count() == 0) {
            std::cout << "No alarms configured. Clock will still run.\n";
        }

        if (simulate) {
            run_simulation(simulation_start, simulation_seconds, scheduler);
        } else {
            run_realtime(scheduler);
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        print_usage();
        return 2;
    }
}
#endif
