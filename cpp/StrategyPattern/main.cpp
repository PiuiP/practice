#include <iostream>
#include <sstream>
#include "Shedule.h"

int failed = 0;
void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]   " : "[FAIL] ") << name << std::endl;
    if (!ok) failed++;
}

int main() {
    // массив базового типа: объекты и базового, и производных классов
    Lesson* items[3] = {
        new Lesson("Consultation", "Friday", "16:00"),
        new Lecture("Software design", "Monday", "10:00", "Ivanov"),
        new LabWork("Design patterns", "Wednesday", "12:00", 7)
    };

    Schedule schedule(7, "Moscow, Bolshaya Semyonovskaya 38");
    for (int i = 0; i < 3; i++) schedule.Add(*items[i]);
    for (int i = 0; i < 3; i++) delete items[i];
    schedule.Print(std::cout);

    //Стратттегия: формат меняется во время работы
    TextFormat text;
    HtmlFormat html;
    schedule.SetFormat(&text);
    std::cout << "\nText:\n" << schedule.Render();
    schedule.SetFormat(&html);
    std::cout << "\nHtml:\n" << schedule.Render();

    //Тестики
    std::cout << "\nTests:" << std::endl;
    Schedule empty;
    check(empty.Count() == 0, "default constructor");
    check(schedule.Count() == 3, "parameterized constructor");

    Schedule copy(schedule);
    schedule.Add(Lesson("Extra", "Sunday", "8:00"));
    check(copy.Count() == 3 && schedule.Count() == 4, "copy constructor (deep copy)");

    std::istringstream in("Physics\nThursday\n14:00\n3\n");
    LabWork lab;
    lab.Input(in);
    std::ostringstream out;
    lab.Print(out);
    check(out.str() == "Lab 3: Physics, Thursday 14:00\n", "input and output");

    copy.SetFormat(&text);
    check(copy.Render().find("Lecture: Software design, Monday 10:00, Ivanov\n") != std::string::npos, "text format");
    copy.SetFormat(&html);
    check(copy.Render().find("<p>Lab 7: Design patterns, Wednesday 12:00</p>\n") != std::string::npos, "html format");

    return failed;
}