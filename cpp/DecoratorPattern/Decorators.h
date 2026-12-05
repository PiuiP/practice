#pragma once
#include "Shedule.h"

// Decorator: тот же интерфейс, что у Lesson (Component) + ссылка на оборачиваемое занятие
class LessonDecorator : public Lesson {
protected:
    Lesson* inner_;   // LabWork, Lecture или другой декоратор; декоратор владеет им
public:
    LessonDecorator(Lesson* inner) : inner_(inner) {}
    LessonDecorator(const LessonDecorator& other) : Lesson(other), inner_(other.inner_->Clone()) {}
    ~LessonDecorator() override { delete inner_; }

    std::string ToString() const override { return inner_->ToString(); }
    void Input(std::istream& in) override { inner_->Input(in); }
};

// ConcreteDecorator: занятие проходит онлайн
class OnlineLesson : public LessonDecorator {
public:
    OnlineLesson(Lesson* inner) : LessonDecorator(inner) {}
    OnlineLesson(const OnlineLesson& other) : LessonDecorator(other) {}

    Lesson* Clone() const override { return new OnlineLesson(*this); }
    std::string ToString() const override { return inner_->ToString() + " [online]"; }
};

// ConcreteDecorator: указана аудитория
class RoomLesson : public LessonDecorator {
    std::string room_;
public:
    RoomLesson(Lesson* inner, const std::string& room) : LessonDecorator(inner), room_(room) {}
    RoomLesson(const RoomLesson& other) : LessonDecorator(other), room_(other.room_) {}

    Lesson* Clone() const override { return new RoomLesson(*this); }
    std::string ToString() const override { return inner_->ToString() + " [room " + room_ + "]"; }
};