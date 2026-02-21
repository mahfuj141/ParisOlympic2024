#ifndef ATHLETE_H
#define ATHLETE_H

#include <string>

class Athlete {
public:
    std::string name;
    std::string gender;
    std::string country;
    std::string disciplines;
    std::string events;

    Athlete* next;

    Athlete(std::string name, std::string gender, std::string country, std::string disciplines, std::string events)
        : name(name), gender(gender), country(country), disciplines(disciplines), events(events), next(nullptr) {}
};

#endif
