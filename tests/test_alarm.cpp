#include <cassert>
#include <iostream>
#include <string>

#define DIGITAL_CLOCK_NO_MAIN
#include "../src/digital_clock.cpp"

void test_parse_and_format() {
    ClockTime time = ClockTime::parse("07:05:09");
    assert(time.to_string() == "07:05:09");
}

void test_invalid_time_rejected() {
    bool failed = false;
    try {
        ClockTime::parse("24:00:00");
    } catch (const std::invalid_argument&) {
        failed = true;
    }
    assert(failed);
}

void test_tick_rollover() {
    ClockTime time = ClockTime::parse("23:59:59");
    time.tick();
    assert(time.to_string() == "00:00:00");
}

void test_alarm_triggers_once() {
    AlarmScheduler scheduler;
    ClockTime alarm = ClockTime::parse("06:30:00");
    scheduler.add_alarm(alarm);

    assert(scheduler.should_trigger(alarm));
    assert(!scheduler.should_trigger(alarm));
}

void test_alarm_does_not_trigger_for_other_time() {
    AlarmScheduler scheduler;
    scheduler.add_alarm(ClockTime::parse("06:30:00"));
    assert(!scheduler.should_trigger(ClockTime::parse("06:30:01")));
}

int main() {
    test_parse_and_format();
    test_invalid_time_rejected();
    test_tick_rollover();
    test_alarm_triggers_once();
    test_alarm_does_not_trigger_for_other_time();

    std::cout << "Digital clock alarm tests passed.\n";
    return 0;
}

