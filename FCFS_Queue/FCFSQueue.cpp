//
//

#include <iomanip>
#include "FCFSQueue.hpp"
#include "../CommonFiles/Request.hpp"

void FCFSQueue::addRequest(Request *request, int cRWHeadTrack, int cRWHeadSector) {
    FCFSQueueNode *rNode = new FCFSQueueNode(request);
    if( empty() ) {
        head = tail = rNode;
    } else {
        tail->next(rNode);
        tail = rNode;
    }
}

Request *FCFSQueue::getRequest() {
    if( empty() ) {
        std::cout << "Calling FCFSQueueNode::getRequest() on an empty queue. Terminating...\n";
        exit(1);
    }
    FCFSQueueNode *fcfsNode = head;
    Request *request = fcfsNode->request();
    head = head->next();
    if( head == nullptr )
        tail = nullptr;
    delete fcfsNode;
    return request;
}

bool FCFSQueue::empty() {
    return head == nullptr;
}

void FCFSQueue::print() {
    for(auto cur = head; cur; cur = cur->next() )
        cur->request()->print();

    printFCFSReport();
}

FCFSQueue::~FCFSQueue() {
    while( head != nullptr ) {
        FCFSQueueNode *node = head;
        head = node->next();
        delete node;
    }
}


int FCFSQueue::size() {return 0;}

void FCFSQueue::printFCFSReport() {
    FCFSQueueNode *current = head;

    std::cout << "FCFS REPORT\n";
    std::cout << "#Trac Sec  Entr      Init   Comp   Wait    Serv    TmInSys\n";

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

//void FCFSQueue::enqueue(Request *request) {
//// Create a new node for the request
//    FCFSQueueNode *newNode = new FCFSQueueNode(request);
//    int size = newNode->getSize();
//
//    // If the queue is empty, set both front and rear to the new node
//    if (empty()) {
//        head = tail = newNode;
//    } else {
//        // Otherwise, add the new node to the end (rear) of the queue
//        tail->next(newNode);
//        tail = newNode;
//    }
//
//    // Increment the size of the queue
//
//    size++;
//}
