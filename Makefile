
# This Makefile is not intended to take advantage of separate compilation.
# It serves as a short-cut to command-line compilation

# Store this file in the project directory (DiskSim)


fcfs.x:
	g++ -std=c++17 CommonFiles/Request.cpp FCFS_Queue/FCFSQueue.cpp FCFS_Queue/FCFSQueueNode.cpp FCFS_Queue/main.cpp -o fcfs.x

st.x:
	g++ -std=c++17  CommonFiles/Request.cpp ST_Queue/STQueue.cpp  ST_Queue/STQueueNode.cpp  ST_Queue/main.cpp -o st.x

look.x:
	g++ -std=c++17  CommonFiles/Request.cpp Look_Queue/Look_Queue.cpp  Look_Queue/Look_QueueNode.cpp  Look_Queue/main.cpp -o look.x

clook.x:
	g++ -std=c++17  CommonFiles/Request.cpp CLook_Queue/CLook_Queue.cpp  CLook_Queue/CLook_QueueNode.cpp  CLook_Queue/main.cpp -o clook.x

pickup.x:
	g++ -std=c++17  CommonFiles/Request.cpp Pick-up_Queue/PickUp_Queue.cpp  Pick-up_Queue/PickUp_QueueNode.cpp  Pick-up_Queue/main.cpp -o pickup.x

sim.x:
		g++ -std=c++17 \
    	CommonFiles/Request.cpp \
    	Disk/Disk.cpp \
    	Event/EventNode.hpp \
    	Event/EventQueue.cpp \
    	FCFS_Queue/FCFSQueue.cpp \
    	FCFS_Queue/FCFSQueueNode.cpp \
    	ST_Queue/STQueue.cpp \
    	ST_Queue/STQueueNode.cpp \
    	Pick-up_Queue/PickUp_Queue.cpp \
    	Pick-up_Queue/PickUp_QueueNode.cpp \
    	Look_Queue/Look_Queue.cpp \
    	Look_Queue/Look_QueueNode.cpp \
    	CLook_Queue/CLook_Queue.cpp \
    	CLook_Queue/CLook_QueueNode.cpp \
    	Event/DiskDoneEvent.hpp \
    	Event/TimerEvent.hpp \
    	Event/RequestEvent.hpp \
    	main.cpp -o sim.x

clean:
	rm -f fcfs.x st.x look.x clook.x pickup.x sim.x
