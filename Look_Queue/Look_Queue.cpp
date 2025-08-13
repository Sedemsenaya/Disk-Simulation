#include <iomanip>
#include <fstream>
#include "Look_Queue.hpp"
#include "../CommonFiles/Request.hpp"


void Look_Queue::addRequest(Request* request, int cRWHeadTrack, int cRWHeadSector) {
    Look_QueueNode *rNode = new Look_QueueNode(request);
    Look_QueueNode *current = nextHead;
    Look_QueueNode *prev = nullptr;

    Look_QueueNode *curNext = head;
    Look_QueueNode *prevNext = nullptr;
    headPosition = cRWHeadTrack;

    if (request->track() >= cRWHeadTrack) { //20-99
        if (empty()) {
            head = rNode;
            return;
        }
        curNext = head;
        while (curNext && curNext->request()->track() >= headPosition) {
            prevNext = curNext;
            curNext = curNext->next();
        }
        if(prevNext)
            prevNext->next(rNode);

    }

    else{ //0-19
        if (nextHead == nullptr) {
            nextHead = rNode;
            return;
        }

        while (current && current->request()->track() <= headPosition) {
            prev =current;
            current = current->next();
        }
        if(prev)
            prev->next(rNode);
    }

}


Request *Look_Queue::getRequest() {
    if (empty()) {
        std::cout << "Calling Look_QueueNode::getRequest() on an empty queue. Terminating...\n";
        exit(1);
    }

    Look_QueueNode *lookNode = head;
    Request *request = lookNode->request();

    head = head->next();
    if (head == nullptr)
        tail = nullptr;

    delete lookNode;
    return request;
}

bool Look_Queue::empty() {
    return head == nullptr;
}

void Look_Queue::print() {
    // Sort the 'head' list based on track conditions using Bubble Sort
    bubbleSort(head);
    reverseBubbleSort(nextHead);

    merge(head, nextHead);

    // Print 'head' list based on track conditions
//    for (auto cur = head; cur; cur = cur->next())
//        cur->request()->print();

    printLookReport();
}

Look_Queue::~Look_Queue() {
    while (head != nullptr) {
        Look_QueueNode *node = head;
        head = node->next();
        delete node;
    }
}


void Look_Queue::bubbleSort(Look_QueueNode* start) {
    bool unsorted = true;
    while (unsorted) {
        unsorted = false;
        Look_QueueNode* cur = start;

        while (cur != nullptr) {
            Look_QueueNode* next = cur->next();
            if (next != nullptr && cur->request()->track() > next->request()->track()) {
                // Swap data between cur and next
                swap(cur->request(), next->request());
                unsorted = true;
            }

            cur = cur->next();
        }
    }
}

void Look_Queue::reverseBubbleSort(Look_QueueNode* start) {
    bool unsorted = true;
    while (unsorted) {
        unsorted = false;
        Look_QueueNode* cur = start;

        while (cur != nullptr) {
            Look_QueueNode* next = cur->next();
            if (next != nullptr && cur->request()->track() < next->request()->track()) {
                // Swap data between cur and next
                swap(cur->request(), next->request());
                unsorted = true;
            }

            cur = cur->next();
        }
    }
}

// Function to swap data between two requests
void Look_Queue::swap(Request* a, Request* b) {
    Request temp = *a;
    *a = *b;
    *b = temp;
}


void Look_Queue::printLookReport() {
    std::fstream file;

    file.open("LOOK_Output", std::fstream::out);
    Look_QueueNode *current = head;

    file << "LOOK REPORT\n";
    file << "#Trac Sec  Entr      Init   Comp   Wait    Serv    TmInSys\n";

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

        file << std::fixed << std::setprecision(2);
        file << std::setw(2) << count << std::setw(4) << currentRequest->track() << std::setw(4)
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

void Look_Queue::merge(Look_QueueNode *head, Look_QueueNode *nextHead) {
    Look_QueueNode *prev = nullptr;

    while (head){
        prev = head;
        head = head->next();
    }
    if(prev){
        prev->next(nextHead);
    }


}


int Look_Queue::size() {return 0;}