

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include "FCFS_Queue/FCFSQueue.hpp"
#include "Disk/Disk.hpp"
#include "Event/EventQueue.hpp"
#include "Event/TimerEvent.hpp"
#include "Event/RequestEvent.hpp"
#include "ST_Queue/STQueue.hpp"
#include "Pick-up_Queue/PickUp_Queue.hpp"
#include "Look_Queue/Look_Queue.hpp"
#include "CLook_Queue/CLook_Queue.hpp"

Look_Queue *createLOOK_QueueFromInputFile( int argc, char *argv[] ) {

    if( argc != 2) {
        std::cout << "usage: " << argv[0] << " nameOfAnInputFile\n";
        exit(1);
    }

    std::ifstream inputStream;
    inputStream.open(argv[1], std::ios::in);
    if( ! inputStream.is_open()) {
        std::cout << "Unable top open " << argv[1] << ". Terminating...";
        perror("Error when attempting to open the input file.");
        exit(1);
    }

    auto *queue = new Look_Queue ();

    int time, track, sector;
    while(inputStream >> time && inputStream >> track && inputStream >> sector) {
        auto *request = new Request(time, track, sector);
        queue->addRequest(request, 79, 0);
    }

    return queue;
}

CLook_Queue *createCLOOK_QueueFromInputFile( int argc, char *argv[] ) {

    if( argc != 2) {
        std::cout << "usage: " << argv[0] << " nameOfAnInputFile\n";
        exit(1);
    }

    std::ifstream inputStream;
    inputStream.open(argv[1], std::ios::in);
    if( ! inputStream.is_open()) {
        std::cout << "Unable top open " << argv[1] << ". Terminating...";
        perror("Error when attempting to open the input file.");
        exit(1);
    }

    auto *queue = new CLook_Queue ();

    int time, track, sector;
    while(inputStream >> time && inputStream >> track && inputStream >> sector) {
        auto *request = new Request(time, track, sector);
        queue->addRequest(request, 79, 0);
    }

    return queue;
}


// Function to read requests from a text file and add them to the event queue
void readRequestsFromFile(std::ifstream& file, EventQueue* eventQueue,std::vector<Disk *> &disks) {
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file " << std::endl;
        return;
    }

    std::string line;
    if (std::getline(file, line)) {
        std::istringstream iss(line);
        double time;
        int track, sector;

        if (!(iss >> time >> track >> sector)) {
            std::cerr << "Error: Invalid line format in file " <<  std::endl;
        }

        // Create a new request and add it to the event queue
        Request* newRequest = new Request(time, track, sector);
        RequestEvent* requestEvent = new RequestEvent(newRequest);
        EventNode* requestEventNode = new EventNode();
        requestEventNode->timer(time/10);
        requestEventNode->addRequest(requestEvent);
        eventQueue->addEvent(requestEventNode);
    }


}




int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <inputFileName>" << std::endl;
        return 1; // Exit with an error code
    }

    const std::string inputFileName = argv[1];
    std::ifstream file(inputFileName);

    if (!file.is_open()) {
        std::cerr << "Error: Unable to open the input file." << std::endl;
        return 1; // Exit with an error code
    }
    EventQueue *eQueue = new EventQueue();
    FCFSQueue *fcfsQueue = new FCFSQueue();
    STQueue *stQueue = new STQueue();
    PickUp_Queue *pick_upQueue = new PickUp_Queue();
    Look_Queue *lookQueue = new Look_Queue();
    CLook_Queue *cLookQueue = new CLook_Queue();



    Disk *fcfsDisk = new Disk(fcfsQueue, "FCFS", "FCFS_output");
    Disk *stDisk = new Disk(stQueue, "ST", "STRACK_output");
    Disk *pickDisk = new Disk(pick_upQueue, "PICKUP", "PICKUP_output");
    Disk *lookDisk = new Disk(lookQueue, "LOOK", "LOOK_output");
    Disk *cLookDisk = new Disk(cLookQueue, "CLook", "CLOOK_output");



    std::vector<Disk *> disks;
    disks.push_back(fcfsDisk);
    disks.push_back(stDisk);
    disks.push_back(pickDisk);
    disks.push_back(lookDisk);
    disks.push_back(cLookDisk);

    readRequestsFromFile(file, eQueue, disks);


    double simulationTime = 50.0;

        auto *timerEvent = new TimerEvent(50.0);  // Assuming a simulation time of 50.0
        auto *timerEventNode = new EventNode();
        timerEventNode->addTimer(timerEvent);
        timerEventNode->timer(50);
        eQueue->addEvent(timerEventNode);


        while (!eQueue->empty()) {
            EventNode *event = eQueue->getEvent();

            if (event->isRequestEvent()) {
                readRequestsFromFile(file, eQueue,disks);
                RequestEvent *requestEvent = event->getRequest();

                for(auto disk : disks) {
                    disk->processRequest(eQueue, requestEvent->getRequest());
                }

            }
            else if (event->isDiskDoneEvent()) {
                Disk *diskDone = event->getDiskDone()->getDisk();
                DiskDoneEvent *diskDoneEvent = event->getDiskDone();
                diskDone->processDiskDone(eQueue,diskDoneEvent);
            }
            else if (event->isTimerEvent()) {
                for(auto disk : disks) {
                    int numEntries = 0;
                    numEntries = disk->processTimer();
                }

            }
        }
        file.close();


    //I used two heads for the look and clook queues in phase one
    // and had to merge them there but then I printed them in phase two
    // here.

    Look_Queue *queueLook = nullptr;
    queueLook = createLOOK_QueueFromInputFile(argc, argv);
    queueLook->print();

    CLook_Queue *queueCLook = nullptr;
    queueCLook= createCLOOK_QueueFromInputFile(argc, argv);
    queueCLook->print();




    delete queueLook;
    delete queueCLook;
    delete eQueue;
    delete fcfsQueue;
    delete stQueue;
    delete pick_upQueue;
    delete lookQueue;
    delete cLookQueue;
    delete fcfsDisk;
    delete stDisk;
    delete pickDisk;
    delete lookDisk;
    delete cLookDisk;


}

