#pragma once
#include <string>
#include <fstream>

class Participant {
protected:
    int id;
    std::string name;
    std::string country;
    double points;

public:
    Participant(int id, const std::string& name,
                const std::string& country, double points);

    virtual ~Participant();

    int getID();
    std::string getCountry();
    double getPoints();

    void setName(const std::string& name);
    void setCountry(const std::string& country);
    void setPoints(double points);

    virtual void display() = 0;
    virtual std::string getType() = 0;
    virtual std::string getSportType();
    virtual void saveToFile(std::ofstream& file) = 0;
};

class Athlete : public Participant {
private:
    std::string sport;
    int age;

public:
    Athlete(int id, const std::string& name,
            const std::string& country, double points,
            const std::string& sport, int age);

    std::string getSportType() override;
    void display() override;
    std::string getType() override;
    void saveToFile(std::ofstream& file) override;
};

class Coach : public Participant {
private:
    std::string specialization;
    int experience;

public:
    Coach(int id, const std::string& name,
          const std::string& country, double points,
          const std::string& specialization, int experience);

    void display() override;
    std::string getType() override;
    void saveToFile(std::ofstream& file) override;
};

class Team : public Participant {
private:
    int members;
    std::string captain;

public:
    Team(int id, const std::string& name,
         const std::string& country, double points,
         int members, const std::string& captain);

    void display() override;
    std::string getType() override;
    void saveToFile(std::ofstream& file) override;
};
