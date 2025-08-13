//
//

#include <iomanip>
#include "STQueue.hpp"
#include "../CommonFiles/Request.hpp"
//Same Track



// CORRECT
void STQueue::addRequest(Request* request, int cRWHeadTrack, int cRWHeadSector) {
    STQueueNode* rNode = new STQueueNode(request);

    // Special case: Insert at the head if the track is equal to cRWHeadTrack
    if (rNode->request()->track() == cRWHeadTrack) {
        rNode->next(head);
        head = rNode;
        return;
    }
    if (empty()) {
        head = tail = rNode;
    } else {
        STQueueNode* current = head;
        STQueueNode* prev = nullptr;

        // Find the last request with the same track
        while (current && current->request()->track() != request->track()) {
            prev = current;
            current = current->next();
        }

        if (current) {
            // Insert the new request after the current request with the same track
            while (current->next() && current->next()->request()->track() == request->track()) {
                current = current->next();
            }

            rNode->next(current->next());
            current->next(rNode);

            // Update tail if the last node has the same track
            if (current == tail) {
                tail = rNode;
            }
        } else {
            // No request with the same track found, add to the end
            if (tail == nullptr) {
                head->next(rNode);
                tail = rNode;
            } else {
                tail->next(rNode);
                tail = rNode;
            }
        }
    }
}



Request *STQueue::getRequest() {
    if( empty() ) {
        std::cout << "Calling STQueueNode::getRequest() on an empty queue. Terminating...\n";
        exit(1);
    }
    STQueueNode *stNode = head;
    Request *request = stNode->request();
    head = head->next();
    if( head == nullptr )
        tail = nullptr;
    delete stNode;
    return request;
}

bool STQueue::empty() {
    return head == nullptr;
}

void STQueue::print() {
    for(auto cur = head; cur; cur = cur->next() )
        cur->request()->print();
}

STQueue::~STQueue() {
    while( head != nullptr ) {
        STQueueNode *node = head;
        head = node->next();
        delete node;
    }
}


int STQueue::size() {return 0;}


void STQueue::printSTReport() {
    STQueueNode *current = head;

    std::cout << "STRACK REPORT\n";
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