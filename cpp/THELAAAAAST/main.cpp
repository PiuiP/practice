#include <iostream>
#include "Patterns.h"

int failed = 0;
void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << std::endl;
    if (!ok) failed++;
}

int main() {
    Lecture lecture("Software design", "Monday", "10:00", "Ivanov");
    LabWork lab("Design patterns", "Monday", "12:00", 7);
    Lesson consultation("Consultation", "Monday", "16:00");

    // Composite
    LessonGroup monday("Monday");
    monday.Add(lecture);
    monday.Add(lab);
    LessonGroup week("Week");
    week.Add(monday);
    week.Add(consultation);
    std::cout << week.ToString() << std::endl;

    // Chain of Responsibility
    LectureHandler lectureHandler;
    LabHandler labHandler;
    GroupHandler groupHandler;
    lectureHandler.SetNext(&labHandler)->SetNext(&groupHandler);
    std::cout << "\nRooms:" << std::endl;
    std::cout << lecture.ToString() << " -> " << lectureHandler.Handle(lecture) << std::endl;
    std::cout << lab.ToString() << " -> " << lectureHandler.Handle(lab) << std::endl;
    std::cout << monday.ToString() << " -> " << lectureHandler.Handle(monday) << std::endl;
    std::cout << consultation.ToString() << " -> " << lectureHandler.Handle(consultation) << std::endl;

    // Memento
    Schedule schedule(7, "Moscow, Bolshaya Semyonovskaya 38");
    schedule.Add(lecture);
    schedule.Add(lab);
    History history;
    history.Save(schedule);
    schedule.Add(consultation);
    schedule.Add(week);
    std::cout << "\nChanged schedule: " << schedule.Count() << " lessons" << std::endl;
    history.Undo(schedule);
    std::cout << "After undo: " << schedule.Count() << " lessons" << std::endl;

    // Тестики
    std::cout << "\nTests:" << std::endl;
    check(monday.ToString() == "Monday {Lecture: Software design, Monday 10:00, Ivanov; Lab 7: Design patterns, Monday 12:00}",
          "composite: group of leaves");
    check(week.ToString().find("Week {Monday {Lecture") == 0, "composite: nested groups");

    LessonGroup weekCopy(week);
    week.Add(lab);
    check(weekCopy.ToString() != week.ToString(), "composite: deep copy");

    check(lectureHandler.Handle(lecture) == "lecture hall", "chain: first handler");
    check(lectureHandler.Handle(lab) == "computer lab", "chain: second handler");
    check(lectureHandler.Handle(monday) == "several rooms", "chain: third handler");
    check(lectureHandler.Handle(consultation) == "no room", "chain: nobody handled");

    check(schedule.Count() == 2, "memento: state restored");
    schedule.Add(consultation);
    History empty;
    check(!empty.Undo(schedule) && schedule.Count() == 3, "memento: undo without snapshots");

    Schedule other(1, "A");
    other.Add(consultation);
    History h2;
    h2.Save(other);
    other.RemoveLast();
    check(other.Count() == 0, "memento: state changed");
    h2.Undo(other);
    check(other.Count() == 1, "memento: restored after removing");

    return failed;
}