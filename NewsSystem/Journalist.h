#pragma once
#pragma execution_character_set("utf-8")
#using <System.dll>
using namespace System;

namespace NewsSystem {

    public ref class Journalist {
    protected:
        String^ _surname;
        String^ _name;
        String^ _patronymic;

    public:
        Journalist() {
            _surname = String::Empty;
            _name = String::Empty;
            _patronymic = String::Empty;
        }

        Journalist(String^ surname, String^ name, String^ patronymic) {
            _surname = surname;
            _name = name;
            _patronymic = patronymic;
        }

        ~Journalist() {}

        property String^ Surname {
            String^ get() { return _surname; }
            void set(String^ v) { _surname = v; }
        }
        property String^ Name {
            String^ get() { return _name; }
            void set(String^ v) { _name = v; }
        }
        property String^ Patronymic {
            String^ get() { return _patronymic; }
            void set(String^ v) { _patronymic = v; }
        }

        virtual String^ GetFullName() {
            return _surname + " " + _name + " " + _patronymic;
        }

        void SetJournalistData(String^ surname, String^ name, String^ patronymic) {
            _surname = surname;
            _name = name;
            _patronymic = patronymic;
        }
    };
}
