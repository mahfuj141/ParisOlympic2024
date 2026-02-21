#include "linkedlist.h"

LinkedList::LinkedList() : head(nullptr) {}

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::addAthlete(const Athlete& athlete) {
    Athlete* newAthlete = new Athlete(athlete.name, athlete.gender, athlete.country, athlete.disciplines, athlete.events);
    newAthlete->next = head;
    head = newAthlete;
}

void LinkedList::deleteAthlete(const std::string& name) {
    Athlete* temp = head;
    Athlete* prev = nullptr;

    while (temp) {
        if (temp->name == name) {
            if (prev) prev->next = temp->next;
            else head = temp->next;

            delete temp;
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

Athlete* LinkedList::findAthlete(const std::string& name) {
    Athlete* temp = head;
    while (temp) {
        if (temp->name == name) return temp;
        temp = temp->next;
    }
    return nullptr;
}

Athlete* LinkedList::getHead() {
    return head;
}

void LinkedList::clear() {
    Athlete* temp;
    while (head) {
        temp = head;
        head = head->next;
        delete temp;
    }
}
