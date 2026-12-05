#include <iostream>
#include <sstream>
#include "Decorators.h"

int failed = 0;
void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << std::endl;
    if (!ok) failed++;
}

int main() {
    // исходные объекты и те же объекты с добавленной функциональностью
    Lesson* lecture = new Lecture("Software design", "Monday", "10:00", "Ivanov");
    Lesson* online = new OnlineLesson(new Lecture("Software design", "Monday", "10:00", "Ivanov"));
    Lesson* lab = new RoomLesson(new LabWork("Design patterns", "Wednesday", "12:00", 7), "101");
    Lesson* both = new RoomLesson(new OnlineLesson(new LabWork("Design patterns", "Wednesday", "12:00", 7)), "202");

    lecture->Print(std::cout);
    online->Print(std::cout);
    lab->Print(std::cout);
    both->Print(std::cout);

    // декорированные занятия работают в расписании из 7 лабы
    Schedule schedule(7, "Moscow, Bolshaya Semyonovskaya 38");
    schedule.Add(*lecture);
    schedule.Add(*online);
    schedule.Add(*lab);
    HtmlFormat html;
    schedule.SetFormat(&html);
    std::cout << "\n" << schedule.Render();

    // Тестики
    std::cout << "\nTests:" << std::endl;
    check(lecture->ToString() == "Lecture: Software design, Monday 10:00, Ivanov", "component without decorators");
    check(online->ToString() == "Lecture: Software design, Monday 10:00, Ivanov [online]", "online decorator");
    check(lab->ToString() == "Lab 7: Design patterns, Wednesday 12:00 [room 101]", "room decorator");
    check(both->ToString() == "Lab 7: Design patterns, Wednesday 12:00 [online] [room 202]", "two decorators in a chain");

    Lesson* copy = both->Clone();
    delete both;
    check(copy->ToString() == "Lab 7: Design patterns, Wednesday 12:00 [online] [room 202]", "copy of decorated lesson");
    delete copy;

    check(schedule.Render().find("<p>Lecture: Software design, Monday 10:00, Ivanov [online]</p>\n") != std::string::npos,
          "decorated lesson in schedule");

    std::istringstream in("Physics\nThursday\n14:00\n3\n");
    Lesson* input = new OnlineLesson(new LabWork());
    input->Input(in);
    check(input->ToString() == "Lab 3: Physics, Thursday 14:00 [online]", "input through decorator");
    delete input;

    delete lecture;
    delete online;
    delete lab;
    return failed;
}