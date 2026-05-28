#pragma once
#include <vector>
#include <string>
#include "Participant.h"

class CompetitionManager {
private:
    std::vector<Participant*> participants;

public:
    ~CompetitionManager();

    bool isIDExists(int id);
    void addParticipant(Participant* p);
    void showAll();
    Participant* findByID(int id);
    void removeParticipant(int id);
    void editParticipant(int id);
    void filterByCountry(std::string country);
    void filterBySport(std::string sport);
    static bool comparePoints(Participant* a, Participant* b);
    void sortByPoints();
    void showWinner();
    void showTop3();
    void averagePoints();
    void countryStatistics();
    void saveToFile(std::string filename);
    void loadFromFile(std::string filename);
};
