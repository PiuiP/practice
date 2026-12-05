#pragma once
#include "Shedule.h"

//Composite: группа занятий (день или неделя)
// Lesson - Component
// LabWork/Lecture - Leaf
// LessonGroup - Composite
class LessonGroup : public Lesson {
    std::vector<Lesson*> children_;
public:
    LessonGroup() {}
    LessonGroup(const std::string& title) : Lesson(title, "", "") {}
    LessonGroup(const LessonGroup& other) : Lesson(other) {
        for (const Lesson* l : other.children_) children_.push_back(l->Clone());
    }
    ~LessonGroup() override {
        for (Lesson* l : children_) delete l;
    }

    void Add(const Lesson& lesson) { children_.push_back(lesson.Clone()); }

    Lesson* Clone() const override { return new LessonGroup(*this); }
    std::string ToString() const override {
        std::string result = name_ + " {";
        for (size_t i = 0; i < children_.size(); i++) {
            if (i > 0) result += "; ";
            result += children_[i]->ToString();
        }
        return result + "}";
    }
    void Input(std::istream& in) override { std::getline(in, name_); }
};

//Цепочка оф респонсобилити: подбор аудитории для занятия
class Handler {
    Handler* next_ = nullptr;
public:
    virtual ~Handler() {}
    Handler* SetNext(Handler* next) { next_ = next; return next; }

    virtual std::string Handle(const Lesson& lesson) {
        if (next_) return next_->Handle(lesson);
        return "no room";   // конец цепочки: никто не обработал запрос
    }
};

class LectureHandler : public Handler {
public:
    std::string Handle(const Lesson& lesson) override {
        if (dynamic_cast<const Lecture*>(&lesson)) return "lecture hall";
        return Handler::Handle(lesson);
    }
};

class LabHandler : public Handler {
public:
    std::string Handle(const Lesson& lesson) override {
        if (dynamic_cast<const LabWork*>(&lesson)) return "computer lab";
        return Handler::Handle(lesson);
    }
};

class GroupHandler : public Handler {
public:
    std::string Handle(const Lesson& lesson) override {
        if (dynamic_cast<const LessonGroup*>(&lesson)) return "several rooms";
        return Handler::Handle(lesson);
    }
};

//Memento: Caretaker хранит снимки
class History {
    std::vector<ScheduleMemento*> snapshots_;
public:
    History() {}
    History(const History&) = delete;
    History& operator=(const History&) = delete;
    ~History() {
        for (ScheduleMemento* m : snapshots_) delete m;
    }

    void Save(const Schedule& schedule) { snapshots_.push_back(schedule.Save()); } //дописать в шедуле метод

    bool Undo(Schedule& schedule) {
        if (snapshots_.empty()) return false;
        schedule.Restore(*snapshots_.back()); //дописать метод
        delete snapshots_.back();
        snapshots_.pop_back();
        return true;
    }
};