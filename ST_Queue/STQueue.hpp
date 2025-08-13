//
//

#include<iostream>
#include "../CommonFiles/Queue.hpp"
#include "STQueueNode.hpp"


#ifndef DISKSIM_X_STQUEUE_HPP
#define DISKSIM_X_STQUEUE_HPP

class Request;

class STQueue : public Queue {

public:
    STQueue(): head{nullptr}, tail{nullptr} {}

    virtual void addRequest(Request *request, int cRWHeadTrack, int cRWHeadSector);

    virtual Request *getRequest();
    virtual bool empty();
    virtual void print();
    virtual ~STQueue();
    virtual int size();

    void printSTReport();

    private:
    STQueueNode *head, *tail;

};


#endif //DISKSIM_X_STQUEUE_HPP
