cmake_minimum_required(VERSION 3.12)
project(DiskSim.x)

set(CMAKE_CXX_STANDARD 17)

add_executable(fcfs.x FCFS_Queue/main.cpp FCFS_Queue/FCFSQueue.cpp FCFS_Queue/FCFSQueueNode.cpp CommonFiles/Request.cpp

        )
add_executable(st.x ST_Queue/main.cpp ST_Queue/STQueue.cpp CommonFiles/Request.cpp
        ST_Queue/STQueueNode.cpp
        ST_Queue/STQueueNode.hpp
        Event/EventQueue.cpp)
add_executable(look.x Look_Queue/main.cpp CommonFiles/Request.cpp
        Look_Queue/Look_Queue.cpp
        Look_Queue/Look_Queue.hpp
        Look_Queue/Look_QueueNode.cpp
        Look_Queue/Look_QueueNode.hpp)
add_executable(CLook.x CLook_Queue/CLook_Queue.cpp
        CLook_Queue/CLook_Queue.hpp
        CLook_Queue/CLook_QueueNode.cpp
        CLook_Queue/CLook_QueueNode.hpp
        CommonFiles/Request.cpp
        CLook_Queue/main.cpp)
add_executable(Pick-up.x Pick-up_Queue/PickUp_Queue.cpp
        Pick-up_Queue/PickUp_Queue.hpp
        Pick-up_Queue/PickUp_Queue.hpp
        Pick-up_Queue/PickUp_QueueNode.cpp
        Pick-up_Queue/PickUp_QueueNode.hpp
        Pick-up_Queue/main.cpp
        CommonFiles/Request.cpp)


#add_executable(sim.x main.cpp
#        Disks/Disk.cpp
#        Disks/Disk.hpp
#        FCFS_Queue/FCFSQueue.cpp FCFS_Queue/FCFSQueueNode.cpp CommonFiles/Request.cpp CommonFiles/Queue.hpp
#        Disks/EventNode.hpp
#        Disks/EventQueue.cpp
#        Disks/EventQueue.hpp
#)

add_executable(sim.x main.cpp CommonFiles/Request.hpp CommonFiles/Request.cpp
        CommonFiles/Queue.hpp Disk/Disk.hpp Disk/Disk.cpp Event/EventNode.hpp Event/EventQueue.hpp Event/EventQueue.cpp
        FCFS_Queue/FCFSQueue.cpp FCFS_Queue/FCFSQueueNode.cpp Event/DiskDoneEvent.hpp Event/TimerEvent.hpp Event/RequestEvent.hpp
        ST_Queue/STQueue.cpp CommonFiles/Request.cpp
        ST_Queue/STQueueNode.cpp
        ST_Queue/STQueueNode.hpp
        Pick-up_Queue/PickUp_Queue.cpp
        Pick-up_Queue/PickUp_Queue.hpp
        Pick-up_Queue/PickUp_Queue.hpp
        Pick-up_Queue/PickUp_QueueNode.cpp
        Pick-up_Queue/PickUp_QueueNode.hpp
        Look_Queue/Look_Queue.cpp
        Look_Queue/Look_Queue.hpp
        Look_Queue/Look_QueueNode.cpp
        Look_Queue/Look_QueueNode.hpp
        CLook_Queue/CLook_Queue.cpp
        CLook_Queue/CLook_Queue.hpp
        CLook_Queue/CLook_QueueNode.cpp
        )

#add_executable(sim.exe main2.cpp CommonFiles/Request.hpp CommonFiles/Request.cpp
#        CommonFiles/Queue.hpp Disk/Disk.h Disk/Disk.cpp Event/EventNode.h Event/EventQueue.h Event/EventQueue.cpp
#        FCFS_Queue/FCFSQueue.cpp FCFS_Queue/FCFSQueueNode.cpp Event/DiskDoneEvent.h Event/TimerEvent.h Event/RequestEvent.h
#        ST_Queue/STQueue.cpp CommonFiles/Request.cpp
#        ST_Queue/ST_QueueNode.h
#        ST_Queue/ST_QueueNode.cpp
#        PickUp_Queue/PickUp_Queue.h
#        PickUp_Queue/PickUp_Queue.cpp
#        PickUp_Queue/PickUp_QueueNode.h
#        PickUp_Queue/PickUp_QueueNode.cpp)