
#ifndef DISKSIM_X_EVENTNODE_HPP
#define DISKSIM_X_EVENTNODE_HPP


#include "TimerEvent.hpp"
#include "RequestEvent.hpp"
#include "DiskDoneEvent.hpp"
#include "../CommonFiles/Request.hpp"


class EventNode {
public:
    EventNode(): timerEvent(nullptr), requestEvent(nullptr), ddoneEvent(nullptr),
                 isTimer(false), isRequest(false), isDDone(false), _next(nullptr){}
    void addTimer(TimerEvent *timer) {
        timerEvent = timer;
        isTimer = true;
    }
    void addRequest(RequestEvent *request) {
        requestEvent = request;
        isRequest = true;
    }
    void addDiskDone(DiskDoneEvent *dDone) {
        ddoneEvent = dDone;
        isDDone = true;
    }
    TimerEvent *getTimer() { return timerEvent; }
    RequestEvent *getRequest() { return requestEvent; }
    DiskDoneEvent *getDiskDone() { return ddoneEvent; }
    bool isTimerEvent() { return isTimer; }
    bool isRequestEvent() { return isRequest; }
    bool isDiskDoneEvent() { return isDDone; }

    void next(EventNode *pNode) {
        _next = pNode;
    }
    EventNode *next() {
        return _next;
    };
    void timer(double timer){_timer = timer;}
    double timer(){return _timer;}

private:
    TimerEvent *timerEvent;
    RequestEvent *requestEvent;
    DiskDoneEvent *ddoneEvent;
    bool isTimer, isRequest, isDDone;
    EventNode *_next;
    double _timer;
};




#endif //DISKSIM_X_EVENTNODE_HPP
