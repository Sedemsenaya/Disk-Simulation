//
// Created by Colli on 11/16/2023.
//

#ifndef DISKSIM_X_PICKUP_QUEUE_H
#define DISKSIM_X_PICKUP_QUEUE_H


#include<iostream>
#include "../CommonFiles/Queue.hpp"
#include "PickUp_QueueNode.hpp"

class Request;


class PickUp_Queue: public Queue {

public:
    PickUp_Queue() : head{nullptr}, tail{nullptr} {}

    virtual void addRequest(Request *request, int cRWHeadTrack, int cRWHeadSector);

    virtual Request *getRequest();
    virtual bool empty();
    virtual void print();
    virtual ~PickUp_Queue();
    virtual int size();



private:
    PickUp_QueueNode *head, *tail;
    void printPickUpReport();
};


#endif //DISKSIM_X_PICKUP_QUEUE_H
