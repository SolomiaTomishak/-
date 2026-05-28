#include <iostream>
#include <string>
#include "CompetitionManager.h"

using namespace std;

int main() {
    CompetitionManager manager;

    manager.loadFromFile("participants.txt");

    int choice;

    do {
        cout << "\n========== MENU ==========" << endl;

        cout << "1. Показати всiх" << endl;
        cout << "2. Додати учасника" << endl;
        cout << "3. Видалити учасника" << endl;
        cout << "4. Редагувати учасника" << endl;
        cout << "5. Пошук по ID" << endl;
        cout << "6. Сортування по балам" << endl;
        cout << "7. Фiльтр по країнi" << endl;
        cout << "8. Фiльтр по спорту" << endl;
        cout << "9. Статистика" << endl;
        cout << "10. Зберегти у файл" << endl;
        cout << "0. Вихiд" << endl;

        cout << "Ваш вибiр: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка вводу!" << endl;
            continue;
        }

        if (choice < 0 || choice > 10) {
            cout << "Такого пункту меню немає!" << endl;
            continue;
        }

        if (choice == 1) {
            manager.showAll();
        }

        else if (choice == 2) {
            int type;

            cout << "1 - Athlete" << endl;
            cout << "2 - Coach" << endl;
            cout << "3 - Team" << endl;

            cin >> type;

            if (type < 1 || type > 3) {
                cout << "Невiрний тип!" << endl;
                continue;
            }

            int id;
            string name;
            string country;
            double points;

            cout << "ID: ";
            cin >> id;

            if (manager.isIDExists(id)) {
                cout << "ID вже iснує!" << endl;
                continue;
            }

            cout << "Iм'я: ";
            cin >> name;

            cout << "Країна: ";
            cin >> country;

            cout << "Бали: ";
            cin >> points;

            if (type == 1) {
                string sport;
                int age;

                cout << "Спорт: ";
                cin >> sport;

                cout << "Вiк: ";
                cin >> age;

                manager.addParticipant(new Athlete(id, name, country, points, sport, age));
            }

            else if (type == 2) {
                string spec;
                int exp;

                cout << "Спецiалiзацiя: ";
                cin >> spec;

                cout << "Досвiд: ";
                cin >> exp;

                manager.addParticipant(new Coach(id, name, country, points, spec, exp));
            }

            else if (type == 3) {
                int members;
                string captain;

                cout << "Кiлькiсть учасникiв: ";
                cin >> members;

                cout << "Капiтан: ";
                cin >> captain;

                manager.addParticipant(new Team(id, name, country, points, members, captain));
            }
        }

        else if (choice == 3) {
            int id;
            cout << "ID: ";
            cin >> id;
            manager.removeParticipant(id);
        }

        else if (choice == 4) {
            int id;
            cout << "ID: ";
            cin >> id;
            manager.editParticipant(id);
        }

        else if (choice == 5) {
            int id;
            cout << "ID: ";
            cin >> id;

            Participant* p = manager.findByID(id);

            if (p != NULL) {
                p->display();
            }

            else {
                cout << "Не знайдено!" << endl;
            }
        }

        else if (choice == 6) {
            manager.sortByPoints();
            manager.showAll();
        }

        else if (choice == 7) {
            string country;
            cout << "Країна: ";
            cin >> country;
            manager.filterByCountry(country);
        }

        else if (choice == 8) {
            string sport;
            cout << "Спорт: ";
            cin >> sport;
            manager.filterBySport(sport);
        }

        else if (choice == 9) {
            manager.averagePoints();
            manager.countryStatistics();
            manager.showTop3();
            manager.showWinner();
        }

        else if (choice == 10) {
            manager.saveToFile("participants.txt");
        }

    } while (choice != 0);

    return 0;
}
