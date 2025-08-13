

#include "EventQueue.hpp"
#include "EventNode.hpp"
void EventQueue::addEvent(EventNode *event) {
    if (!head || event->timer() < head->timer()) {
        event->next(head);
        head = event;
    } else {
        insertSorted(event);
    }
}

EventNode *EventQueue::getEvent() {
    if (empty()) {
        // Handle the case where the queue is empty
        return nullptr;
    }

    EventNode *event = head;
    head = head->next();
    return event;
}

bool EventQueue::empty() const {
    return head == nullptr;
}

void EventQueue::insertSorted(EventNode *newEvent) {
    EventNode *current = head;
    EventNode *prev = nullptr;

    while (current && newEvent->timer() >= current->timer()) {
        prev = current;
        current = current->next();
    }

    if (prev) {
        prev->next(newEvent);
        newEvent->next(current);
    }
}