//
// Created by Colli on 11/16/2023.
//

#ifndef DISKSIM_X_LOOK_QUEUE_HPP
#define DISKSIM_X_LOOK_QUEUE_HPP

#include<iostream>
#include "../CommonFiles/Queue.hpp"
#include "Look_QueueNode.hpp"

class Request;

class Look_Queue  : public Queue {

public:
    Look_Queue() : head{nullptr}, tail{nullptr}, nextHead{nullptr}, nextTail{nullptr} {}

    virtual void addRequest(Request *request, int cRWHeadTrack, int cRWHeadSector);

    virtual Request *getRequest();
    virtual bool empty();
    virtual void print();
    virtual ~Look_Queue();
    virtual int size();
//    void merge(Look_QueueNode *, Look_QueueNode *);
    Look_QueueNode* getHead() const { return head; }
    Look_QueueNode* getNextHead() const { return nextHead; }
    void printLookReport();

private:
    Look_QueueNode *head, *tail;
    Look_QueueNode *nextHead, *nextTail;
//    void printLookReport();
    void merge(Look_QueueNode *, Look_QueueNode *);
    int headPosition = 0;
    void swap(Request* a, Request* b);
    void bubbleSort(Look_QueueNode* start);
    void reverseBubbleSort(Look_QueueNode* start);
};


#endif //DISKSIM_X_LOOK_QUEUE_HPP
