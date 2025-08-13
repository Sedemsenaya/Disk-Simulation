
#ifndef DISKSIM_X_DISK_HPP
#define DISKSIM_X_DISK_HPP


#include <string>
#include "../CommonFiles/Queue.hpp"
#include "../CommonFiles/Request.hpp"
#include "../Event/EventQueue.hpp"
#include "../Look_Queue/Look_QueueNode.hpp"
#include <fstream>


class Disk {
public:
    Disk(Queue *waitQueue, std::string diskName, std::string fileName);
    void  processRequest(EventQueue *eventQueue, Request *req);
    // if the disk is busy, adds the req to the wait queue
    // otherwise, starts serving this request and adds
    // a diskdone event to eventQueue

    void processDiskDone(EventQueue *eventQueue, DiskDoneEvent *node);
    // collects stats regarding the request that was just finished
    // if wait-queue is not empty, get a request from it
    //     and start serving it. This will create a diskdone event.
    // if the wait queue is emtpy, set the status of the disk to
    // idle

    int processTimer();
    // keeps track of the number of elements in its wait queue
    // and returns that number.


    // Public functions to access track and sector
    int getCurrentTrack() const {
        return head.track;
    }

    int getCurrentSector() const {
        return head.sector;
    }


    bool isBusy() const {
        return busy;
    }

    void addToWaitQueue(Request* req) {
        waitQueue->addRequest(req, req->track(), req->sector());
    }



    ~Disk() {
        if (outputFile.is_open()) {
            outputFile.close();
        }
    }

    Queue* getWaitQueue() const {
        return waitQueue;
    }

    std::string getDiskname(){return diskName; } //MODIFIED
private:
    Queue* waitQueue;
    std::string diskName;
    bool busy;

    struct headPosition {
        int track= 0;
        int sector = 0;
    };

    headPosition head;


    std::ofstream outputFile;


    bool headerPrinted = false;
    int count;

    void printHeaderIfNeeded() {
        if (!headerPrinted) {
            std::string algorithmName;
           if (diskName == "FCFS") {
               algorithmName = "FCFS";
           } else if (diskName == "ST") {
               algorithmName = "ST";
           } else if (diskName == "PICKUP") {
               algorithmName = "PICKUP";
           } else if (diskName == "LOOK") {
               algorithmName = "LOOK";
           } else if (diskName == "CLook") {
               algorithmName = "C-LOOK";
           }

            outputFile << algorithmName << " REPORT\n";
            outputFile << "#Trac Sec  Entr      Init   Comp   Wait    Serv    TmInSys\n";
            headerPrinted = true;
        }
    }


};




#endif //DISKSIM_X_DISK_HPP
