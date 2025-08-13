//
// Created by Colli on 11/16/2023.
//

#ifndef DISKSIM_X_PICKUP_QUEUENODE_H
#define DISKSIM_X_PICKUP_QUEUENODE_H

class Request;

class PickUp_QueueNode {

public:
    PickUp_QueueNode(Request *req);
    PickUp_QueueNode *next();
    void next(PickUp_QueueNode *node);
    Request *request();

private:
    PickUp_QueueNode *_next;
    Request *_request;
};


#endif //DISKSIM_X_PICKUP_QUEUENODE_H
