#pragma once
#include <iostream>
#include <string>
#include <vector>

//копия того же файла, что в паттерне стратегия, держу в курсе.
//уже нет добавили сюда снимок
class Lesson {
protected:
    std::string name_, day_, time_;
public:
    Lesson() {}
    Lesson(const std::string& name, const std::string& day, const std::string& time)
        : name_(name), day_(day), time_(time) {}
    Lesson(const Lesson& other) : name_(other.name_), day_(other.day_), time_(other.time_) {}
    virtual ~Lesson() {}

    virtual Lesson* Clone() const { return new Lesson(*this); }
    virtual std::string ToString() const { return "Lesson: " + name_ + ", " + day_ + " " + time_; }

    virtual void Input(std::istream& in) {
        std::getline(in, name_);
        std::getline(in, day_);
        std::getline(in, time_);
    }
    void Print(std::ostream& out) const { out << ToString() << std::endl; }
};

class LabWork : public Lesson {
    int number_ = 0;
public:
    LabWork() {}
    LabWork(const std::string& name, const std::string& day, const std::string& time, int number)
        : Lesson(name, day, time), number_(number) {}
    LabWork(const LabWork& other) : Lesson(other), number_(other.number_) {}

    Lesson* Clone() const override { return new LabWork(*this); }
    std::string ToString() const override {
        return "Lab " + std::to_string(number_) + ": " + name_ + ", " + day_ + " " + time_;
    }
    void Input(std::istream& in) override {
        Lesson::Input(in);
        in >> number_;
        in.ignore();
    }
};

class Lecture : public Lesson {
    std::string lecturer_;
public:
    Lecture() {}
    Lecture(const std::string& name, const std::string& day, const std::string& time, const std::string& lecturer)
        : Lesson(name, day, time), lecturer_(lecturer) {}
    Lecture(const Lecture& other) : Lesson(other), lecturer_(other.lecturer_) {}

    Lesson* Clone() const override { return new Lecture(*this); }
    std::string ToString() const override {
        return "Lecture: " + name_ + ", " + day_ + " " + time_ + ", " + lecturer_;
    }
    void Input(std::istream& in) override {
        Lesson::Input(in);
        std::getline(in, lecturer_);
    }
};

//Strategy собственной персоной
class IFormat {
public:
    virtual ~IFormat() {}
    virtual std::string Format(const std::string& record) const = 0;
};

class TextFormat : public IFormat {
public:
    std::string Format(const std::string& record) const override { return record + "\n"; }
};

class HtmlFormat : public IFormat {
public:
    std::string Format(const std::string& record) const override { return "<p>" + record + "</p>\n"; }
};

//моменто снимок
class ScheduleMemento {
    friend class Schedule;   // состояние видит только Schedule
    int number_;
    std::string address_;
    std::vector<Lesson*> lessons_;

    ScheduleMemento(int number, const std::string& address) : number_(number), address_(address) {}
public:
    ScheduleMemento(const ScheduleMemento&) = delete;
    ScheduleMemento& operator=(const ScheduleMemento&) = delete;
    ~ScheduleMemento() {
        for (Lesson* l : lessons_) delete l;
    }
};

//Расписание в качестве контекста
class Schedule {
    int number_ = 0;
    std::string address_;
    std::vector<Lesson*> lessons_;
    const IFormat* format_ = nullptr;
public:
    Schedule() {}
    Schedule(int number, const std::string& address) : number_(number), address_(address) {}
    Schedule(const Schedule& other) : number_(other.number_), address_(other.address_), format_(other.format_) {
        for (const Lesson* l : other.lessons_) lessons_.push_back(l->Clone());
    }
    Schedule& operator=(const Schedule&) = delete;
    ~Schedule() {
        for (Lesson* l : lessons_) delete l;
    }

    void Add(const Lesson& lesson) { lessons_.push_back(lesson.Clone()); }
    int Count() const { return (int)lessons_.size(); }

    void RemoveLast() {
        if (lessons_.empty()) return;
        delete lessons_.back();
        lessons_.pop_back();
    }

    // Memento: сохранить и восстановить состояние
    ScheduleMemento* Save() const {
        ScheduleMemento* m = new ScheduleMemento(number_, address_);
        for (const Lesson* l : lessons_) m->lessons_.push_back(l->Clone());
        return m;
    }
    void Restore(const ScheduleMemento& m) {
        for (Lesson* l : lessons_) delete l;
        lessons_.clear();
        number_ = m.number_;
        address_ = m.address_;
        for (const Lesson* l : m.lessons_) lessons_.push_back(l->Clone());
    }

    void Input(std::istream& in) {
        in >> number_;
        in.ignore();
        std::getline(in, address_);
    }
    void Print(std::ostream& out) const {
        out << "Institution " << number_ << ", " << address_ << std::endl;
        for (const Lesson* l : lessons_) l->Print(out);
    }

    void SetFormat(const IFormat* format) { format_ = format; }

    // все записи в формате текущей стратегии
    std::string Render() const {
        std::string result;
        for (const Lesson* l : lessons_) result += format_->Format(l->ToString());
        return result;
    }
};