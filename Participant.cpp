#include "Participant.h"
#include <iostream>

using namespace std;

Participant::Participant(int id, const std::string& name,
                       const std::string& country, double points)
    : id(id), name(name), country(country), points(points) {}

Participant::~Participant() {}

int Participant::getID() { return id; }

std::string Participant::getCountry() { return country; }

double Participant::getPoints() { return points; }

void Participant::setName(const std::string& name) { this->name = name; }

void Participant::setCountry(const std::string& country) { this->country = country; }

void Participant::setPoints(double points) { this->points = points; }

std::string Participant::getSportType() { return ""; }

// Athlete
Athlete::Athlete(int id, const std::string& name,
                 const std::string& country, double points,
                 const std::string& sport, int age)
    : Participant(id, name, country, points), sport(sport), age(age) {}

std::string Athlete::getSportType() { return sport; }

void Athlete::display() {
    cout << "\n===== Спортсмен =====" << endl;
    cout << "ID: " << id << endl;
    cout << "Iм'я: " << name << endl;
    cout << "Країна: " << country << endl;
    cout << "Бали: " << points << endl;
    cout << "Спорт: " << sport << endl;
    cout << "Вiк: " << age << endl;
}

std::string Athlete::getType() { return "Athlete"; }

void Athlete::saveToFile(std::ofstream& file) {
    file << getType() << " "
         << id << " "
         << name << " "
         << country << " "
         << points << " "
         << sport << " "
         << age << endl;
}

// Coach
Coach::Coach(int id, const std::string& name,
             const std::string& country, double points,
             const std::string& specialization, int experience)
    : Participant(id, name, country, points), specialization(specialization), experience(experience) {}

void Coach::display() {
    cout << "\n===== Тренер =====" << endl;
    cout << "ID: " << id << endl;
    cout << "Iм'я: " << name << endl;
    cout << "Країна: " << country << endl;
    cout << "Бали: " << points << endl;
    cout << "Спецiалiзацiя: " << specialization << endl;
    cout << "Досвiд: " << experience << endl;
}

std::string Coach::getType() { return "Coach"; }

void Coach::saveToFile(std::ofstream& file) {
    file << getType() << " "
         << id << " "
         << name << " "
         << country << " "
         << points << " "
         << specialization << " "
         << experience << endl;
}

// Team
Team::Team(int id, const std::string& name,
           const std::string& country, double points,
           int members, const std::string& captain)
    : Participant(id, name, country, points), members(members), captain(captain) {}

void Team::display() {
    cout << "\n===== Команда =====" << endl;
    cout << "ID: " << id << endl;
    cout << "Назва: " << name << endl;
    cout << "Країна: " << country << endl;
    cout << "Бали: " << points << endl;
    cout << "Учасникiв: " << members << endl;
    cout << "Капiтан: " << captain << endl;
}

std::string Team::getType() { return "Team"; }

void Team::saveToFile(std::ofstream& file) {
    file << getType() << " "
         << id << " "
         << name << " "
         << country << " "
         << points << " "
         << members << " "
         << captain << endl;
}
