
#ifndef DISKSIM_X_EVENTQUEUE_HPP
#define DISKSIM_X_EVENTQUEUE_HPP

#include "EventNode.hpp"

class EventQueue {
public:
    EventQueue() : head(nullptr), node(nullptr){}

    void addEvent(EventNode *event);
    EventNode *getEvent();
    bool empty() const;
    EventNode *start(){return head;};

private:
    EventNode *head;

    EventQueue *node;

    // Helper function to insert an event node in sorted order
    void insertSorted(EventNode *newEvent);

};
#endif //DISKSIM_X_EVENTQUEUE_HPP
