//
// Created by Colli on 11/16/2023.
//

#ifndef DISKSIM_X_LOOK_QUEUENODE_HPP
#define DISKSIM_X_LOOK_QUEUENODE_HPP

class Request;

class Look_QueueNode {
public:
    Look_QueueNode(Request *req);
    Look_QueueNode *next();
    void next(Look_QueueNode *node);
    Request *request();

private:
    Look_QueueNode *_next;
    Request *_request;

};



#endif //DISKSIM_X_LOOK_QUEUENODE_HPP
