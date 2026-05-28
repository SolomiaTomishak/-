#include "CompetitionManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <map>

using namespace std;

CompetitionManager::~CompetitionManager() {
    for (size_t i = 0; i < participants.size(); i++) {
        delete participants[i];
    }
}

bool CompetitionManager::isIDExists(int id) {
    for (size_t i = 0; i < participants.size(); i++) {
        if (participants[i]->getID() == id) {
            return true;
        }
    }

    return false;
}

void CompetitionManager::addParticipant(Participant* p) {
    participants.push_back(p);
    cout << "Учасника додано!" << endl;
}

void CompetitionManager::showAll() {
    if (participants.empty()) {
        cout << "Список порожнiй!" << endl;
        return;
    }

    for (size_t i = 0; i < participants.size(); i++) {
        participants[i]->display();
    }
}

Participant* CompetitionManager::findByID(int id) {
    for (size_t i = 0; i < participants.size(); i++) {
        if (participants[i]->getID() == id) {
            return participants[i];
        }
    }

    return NULL;
}

void CompetitionManager::removeParticipant(int id) {
    for (size_t i = 0; i < participants.size(); i++) {
        if (participants[i]->getID() == id) {
            delete participants[i];
            participants.erase(participants.begin() + i);
            cout << "Учасника видалено!" << endl;
            return;
        }
    }

    cout << "Учасника не знайдено!" << endl;
}

void CompetitionManager::editParticipant(int id) {
    Participant* p = findByID(id);

    if (p == NULL) {
        cout << "Учасника не знайдено!" << endl;
        return;
    }

    string name;
    string country;
    double points;

    cout << "Нове iм'я: ";
    cin >> name;

    cout << "Нова країна: ";
    cin >> country;

    cout << "Новi бали: ";
    cin >> points;

    p->setName(name);
    p->setCountry(country);
    p->setPoints(points);

    cout << "Данi оновлено!" << endl;
}

void CompetitionManager::filterByCountry(string country) {
    bool found = false;

    for (size_t i = 0; i < participants.size(); i++) {
        if (participants[i]->getCountry() == country) {
            participants[i]->display();
            found = true;
        }
    }

    if (!found) {
        cout << "Нiчого не знайдено!" << endl;
    }
}

void CompetitionManager::filterBySport(string sport) {
    bool found = false;

    for (size_t i = 0; i < participants.size(); i++) {
        if (participants[i]->getSportType() == sport) {
            participants[i]->display();
            found = true;
        }
    }

    if (!found) {
        cout << "Спортсменiв не знайдено!" << endl;
    }
}

bool CompetitionManager::comparePoints(Participant* a, Participant* b) {
    return a->getPoints() > b->getPoints();
}

void CompetitionManager::sortByPoints() {
    sort(participants.begin(), participants.end(), comparePoints);
    cout << "Список вiдсортовано!" << endl;
}

void CompetitionManager::showWinner() {
    if (participants.empty()) {
        return;
    }

    sortByPoints();

    cout << "\n===== Переможець =====" << endl;

    participants[0]->display();
}

void CompetitionManager::showTop3() {
    sortByPoints();

    cout << "\n===== ТОП 3 =====" << endl;

    for (int i = 0; i < 3 && i < participants.size(); i++) {
        participants[i]->display();
    }
}

void CompetitionManager::averagePoints() {
    if (participants.empty()) {
        return;
    }

    double sum = 0;

    for (size_t i = 0; i < participants.size(); i++) {
        sum += participants[i]->getPoints();
    }

    cout << "Середнiй бал: " << sum / participants.size() << endl;
}

void CompetitionManager::countryStatistics() {
    map<string, int> stats;

    for (size_t i = 0; i < participants.size(); i++) {
        stats[participants[i]->getCountry()]++;
    }

    cout << "\n===== Статистика країн =====" << endl;

    map<string, int>::iterator it;

    for (it = stats.begin(); it != stats.end(); ++it) {
        cout << it->first << " - " << it->second << endl;
    }
}

void CompetitionManager::saveToFile(string filename) {
    ofstream file(filename.c_str());

    for (size_t i = 0; i < participants.size(); i++) {
        participants[i]->saveToFile(file);
    }

    file.close();

    cout << "Данi збережено!" << endl;
}

void CompetitionManager::loadFromFile(string filename) {
    ifstream file(filename.c_str());

    if (!file) {
        cout << "Файл не знайдено!" << endl;
        return;
    }

    string type;

    while (file >> type) {
        if (type == "Athlete") {
            int id;
            int age;

            string name;
            string country;
            string sport;

            double points;

            file >> id >> name >> country >> points >> sport >> age;

            participants.push_back(new Athlete(id, name, country, points, sport, age));
        }

        else if (type == "Coach") {
            int id;
            int experience;

            string name;
            string country;
            string specialization;

            double points;

            file >> id >> name >> country >> points >> specialization >> experience;

            participants.push_back(new Coach(id, name, country, points, specialization, experience));
        }

        else if (type == "Team") {
            int id;
            int members;

            string name;
            string country;
            string captain;

            double points;

            file >> id >> name >> country >> points >> members >> captain;

            participants.push_back(new Team(id, name, country, points, members, captain));
        }
    }

    file.close();

    cout << "Данi завантажено!" << endl;
}
