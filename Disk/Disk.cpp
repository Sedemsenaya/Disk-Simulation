
#include <iostream>
#include <iomanip>

#include "Disk.hpp"
#include "../Event/EventQueue.hpp"

Disk::Disk(Queue *waitQueue, std::string diskName, std::string outputFileName): diskName(diskName), busy(false), waitQueue(waitQueue), count(0) {
    outputFile.open(outputFileName);
    if (!outputFile.is_open()) {
        std::cerr << "Error opening output file: " << outputFileName << std::endl;
    }
}

void Disk::processRequest(EventQueue *eventQueue, Request *req){
    if (busy) {
        waitQueue->addRequest(req, head.track, head.sector);
    } else {
        // Start serving this request
        busy = true;
        count ++;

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

        if (head.track == 0) {
            entryTime = req->time() / 10.0;
            startTime = entryTime;
            serviceTime = (req->track() * 3) + (req->sector() * 0.1) + 0.1;
            completionTime = startTime + serviceTime;
            totalCompletionTimeAccumulator = completionTime;
            waitTime = entryTime - startTime;
            timeInSystem = waitTime + serviceTime;

        }

        this->head.track = req->track();
        this->head.sector = req->sector();

        printHeaderIfNeeded();

        outputFile << std::fixed << std::setprecision(2);
        outputFile << std::setw(2) << count << std::setw(4) << req->track() << std::setw(4)
                  << req->sector() << std::setw(7) << entryTime << std::setw(9) << startTime
                  << std::setw(8) << completionTime << std::setw(8) << waitTime << std::setw(8) << serviceTime
                  << std::setw(8) << timeInSystem << "\n";
        outputFile.flush();

        DiskDoneEvent* diskDoneEvent = new DiskDoneEvent(this, completionTime);
        EventNode* diskDoneEventNode = new EventNode();
        diskDoneEventNode->addDiskDone(diskDoneEvent);
        diskDoneEventNode->timer(diskDoneEvent->getCompletionTime());
        // Add the DiskDoneEvent to the event queue
        eventQueue->addEvent(diskDoneEventNode);

    }
}

void Disk::processDiskDone(EventQueue *eventQueue, DiskDoneEvent *dDone) {
    // Collect stats regarding the request that was just finished
    // You can update your statistics variables here
    Request *req;
    // Check if the wait queue is not empty
    busy = false;
    if (!waitQueue->empty()) {
        // Get a request from the wait queue
        busy = true;
        Request* nextRequest = waitQueue->getRequest();

        count ++;
        double totalTimeInSystemAccumulator = 0.0;
        double totalWaitTimeAccumulator = 0.0;
        double totalServiceTimeAccumulator = 0.0;
        double totalCompletionTimeAccumulator = dDone->getCompletionTime();

        double entryTime = 0.0;
        double startTime = 0.0;
        double serviceTime = 0.0;
        double completionTime = 0.0;
        double waitTime = 0.0;
        double timeInSystem = 0.0;


        // Start serving the next request
        if(nextRequest->track() > head.track && nextRequest->sector() > head.sector) {
            entryTime = nextRequest->time() / 10.0;
            startTime = totalCompletionTimeAccumulator;
            serviceTime = ((nextRequest->track() - head.track) * 3) +
                          ((nextRequest->sector() - head.sector) * 0.1);
            completionTime = totalCompletionTimeAccumulator + serviceTime;
            waitTime = startTime - entryTime;
            timeInSystem = waitTime + serviceTime;
            totalCompletionTimeAccumulator = completionTime;
        }
        else if(nextRequest->track() > head.track && nextRequest->sector() < head.sector) {
            entryTime = nextRequest->time() / 10.0;
            startTime =totalCompletionTimeAccumulator;
            serviceTime = ((nextRequest->track() - head.track) * 3) +
                          (((29 - head.sector) + nextRequest->sector()) * 0.1) + 0.1;
            completionTime = totalCompletionTimeAccumulator + serviceTime;
            waitTime = startTime - entryTime;
            timeInSystem = waitTime + serviceTime;
            totalCompletionTimeAccumulator = completionTime;
        }
        else if(nextRequest->track() < head.track && nextRequest->sector() > head.sector) {
            entryTime = nextRequest->time() / 10.0;
            startTime = totalCompletionTimeAccumulator;
            serviceTime = ((head.track - nextRequest->track()) * 3) +
                          ((nextRequest->sector() - head.sector) * 0.1) ;
            completionTime = totalCompletionTimeAccumulator + serviceTime;
            waitTime = startTime - entryTime;
            timeInSystem = waitTime + serviceTime;
            totalCompletionTimeAccumulator = completionTime;
        }
        else
        {
            entryTime = nextRequest->time() / 10.0;
            startTime = totalCompletionTimeAccumulator;
            serviceTime = ((head.track - nextRequest->track()) * 3) +
                          (((29 - head.sector) + nextRequest->sector()) * 0.1) + 0.1;
            completionTime = startTime + serviceTime;
            waitTime = startTime - entryTime;
            timeInSystem = waitTime + serviceTime;
            totalCompletionTimeAccumulator = completionTime;
        }
        outputFile << std::fixed << std::setprecision(2);
        outputFile << std::setw(2) << count << std::setw(4) << nextRequest->track() << std::setw(4)
                  << nextRequest->sector() << std::setw(7) << entryTime << std::setw(9) << startTime
                  << std::setw(8) << completionTime << std::setw(8) << waitTime << std::setw(8) << serviceTime
                  << std::setw(8) << timeInSystem << "\n";
        outputFile.flush();



        this->head.track = nextRequest->track();
        this->head.sector = nextRequest->sector();

        // Create a DiskDoneEvent for the next request
        DiskDoneEvent* diskDoneEvent = new DiskDoneEvent(this, completionTime);
        EventNode* diskDoneEventNode = new EventNode();
        diskDoneEventNode->addDiskDone(diskDoneEvent);
        diskDoneEventNode->timer(dDone->getCompletionTime());
        // Add the DiskDoneEvent to the event queue
        eventQueue->addEvent(diskDoneEventNode);


    }
}


int Disk::processTimer(){
    // Keeps track of the number of elements in its wait queue
    // and returns that number.
    int numberOfRequests;
    if (busy) {
         numberOfRequests = waitQueue->size() + 1; // Assuming there is a size() method in your Queue class
    }else {
        numberOfRequests = waitQueue->size(); // Assuming there is a size() method in your Queue class
    }

    return numberOfRequests;

}

