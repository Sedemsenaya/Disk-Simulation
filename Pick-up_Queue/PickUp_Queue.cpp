//
// Created by Colli on 11/16/2023.
//

#include <iomanip>
#include <fstream>
#include "PickUp_Queue.hpp"
#include "../CommonFiles/Request.hpp"



//CORRECT
void PickUp_Queue::addRequest(Request *request, int cRWHeadTrack, int cRWHeadSector) {
    PickUp_QueueNode *PickupNode = new PickUp_QueueNode(request);

    if (head == nullptr) {
        head = tail = PickupNode;
        return;
    }


    PickUp_QueueNode *current = head;
    PickUp_QueueNode *previous = nullptr;

    while (current != nullptr) {
        if ((request->track() >= cRWHeadTrack && request->track() <= current->request()->track()) ||
            (request->track() <= cRWHeadTrack && request->track() >= current->request()->track())) {
            break;
        }
        previous = current;
        current = current->next();
    }


    if (previous == nullptr) {
        PickupNode->next(head);
        head = PickupNode;
    }
    else {
        PickupNode->next(current);
        previous->next(PickupNode);
        if (current == nullptr) {
            tail = PickupNode;
        }
    }
}



Request *PickUp_Queue::getRequest() {
    if (empty()) {
        std::cout << "Calling PickUp_QueueNode::getRequest() on an empty queue. Terminating...\n";
        exit(1);
    }

    PickUp_QueueNode *pickUpNode = head;
    Request *request = pickUpNode->request();
    head = head->next();
    if (head == nullptr)
        tail = nullptr;
    delete pickUpNode;
    return request;

}

bool PickUp_Queue::empty() {
    return head == nullptr;
}

void PickUp_Queue::print() {
//    for(auto cur = head; cur; cur = cur->next() )
//        cur->request()->print();
    printPickUpReport();
}

PickUp_Queue::~PickUp_Queue() {
    while( head != nullptr ) {
        PickUp_QueueNode *node = head;
        head = node->next();
        delete node;
    }
}

int PickUp_Queue::size() {return 0;}

void PickUp_Queue::printPickUpReport() {
    std::fstream file;
    file.open("PickUp.txt", std::ios::out);

    PickUp_QueueNode *current = head;

    std::cout  << "Pick Up REPORT\n";
    std::cout  << "#Trac Sec  Entr      Init   Comp   Wait    Serv    TmInSys\n";

    int count = 1;
    double totalTimeInSystemAccumulator = 0.0;
    double totalWaitTimeAccumulator = 0.0;
    double totalServiceTimeAccumulator = 0.0;
    double totalCompletionTimeAccumulator = 0.0;

    double entryTime = 0.0;
    double startTime = 0.0;
    double serviceTime = 0.0;
    double completionTime = 0.0;
    double waitTime = 0.0;
    double timeInSystem = 0.0;
    Request *currentRequest = nullptr;
    Request *previousRequest = nullptr;

    while (current != nullptr) {
        currentRequest = current->request();

        if (count == 1) {
            entryTime = currentRequest->time() / 10.0;
            startTime = entryTime;
            serviceTime = (currentRequest->track() * 3) + (currentRequest->sector() * 0.1) + 0.1;
            completionTime = startTime + serviceTime;
            totalCompletionTimeAccumulator = completionTime;
            waitTime = entryTime - startTime;
            timeInSystem = waitTime + serviceTime;
        } else {
            if(currentRequest->track() > previousRequest->track() && currentRequest->sector() > previousRequest->sector()) {
                entryTime = currentRequest->time() / 10.0;
                startTime = totalCompletionTimeAccumulator;
                serviceTime = ((currentRequest->track() - previousRequest->track()) * 3) +
                              ((currentRequest->sector() - previousRequest->sector()) * 0.1);
                completionTime = totalCompletionTimeAccumulator + serviceTime;
                waitTime = startTime - entryTime;
                timeInSystem = waitTime + serviceTime;
                totalCompletionTimeAccumulator = completionTime;
            }
            else if(currentRequest->track() > previousRequest->track() && currentRequest->sector() < previousRequest->sector()) {
                entryTime = currentRequest->time() / 10.0;
                startTime = totalCompletionTimeAccumulator;
                serviceTime = ((currentRequest->track() - previousRequest->track()) * 3) +
                              (((29 - previousRequest->sector()) + currentRequest->sector()) * 0.1) + 0.1;
                completionTime = totalCompletionTimeAccumulator + serviceTime;
                waitTime = startTime - entryTime;
                timeInSystem = waitTime + serviceTime;
                totalCompletionTimeAccumulator = completionTime;
            }
            else if(currentRequest->track() < previousRequest->track() && currentRequest->sector() > previousRequest->sector()) {
                entryTime = currentRequest->time() / 10.0;
                startTime = totalCompletionTimeAccumulator;
                serviceTime = ((previousRequest->track() - currentRequest->track()) * 3) +
                              ((currentRequest->sector() - previousRequest->sector()) * 0.1) ;
                completionTime = totalCompletionTimeAccumulator + serviceTime;
                waitTime = startTime - entryTime;
                timeInSystem = waitTime + serviceTime;
                totalCompletionTimeAccumulator = completionTime;
            }
            else {
                entryTime = currentRequest->time() / 10.0;
                startTime = totalCompletionTimeAccumulator;
                serviceTime = ((previousRequest->track() - currentRequest->track()) * 3) +
                              (((29 - previousRequest->sector()) + currentRequest->sector()) * 0.1) + 0.1;
                completionTime = totalCompletionTimeAccumulator + serviceTime;
                waitTime = startTime - entryTime;
                timeInSystem = waitTime + serviceTime;
                totalCompletionTimeAccumulator = completionTime;
            }
        }

        std::cout << std::fixed << std::setprecision(2);
        std::cout << std::setw(2) << count << std::setw(4) << currentRequest->track() << std::setw(4)
                  << currentRequest->sector() << std::setw(7) << entryTime << std::setw(9) << startTime
                  << std::setw(8) << completionTime << std::setw(8) << waitTime << std::setw(8) << serviceTime
                  << std::setw(8) << timeInSystem << "\n";

//        if (count == 8)
//            break;

        count++;
        previousRequest = currentRequest;
        current = current->next();
    }
}
