#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "athlete.h"

class LinkedList {
private:
    Athlete* head;

public:
    LinkedList();
    ~LinkedList();
    void addAthlete(const Athlete& athlete);
    void deleteAthlete(const std::string& name);
    Athlete* findAthlete(const std::string& name);
    Athlete* getHead();
    void clear();
};

#endif
