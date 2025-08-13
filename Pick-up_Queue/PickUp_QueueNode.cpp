//
// Created by Colli on 11/16/2023.
//

#include "PickUp_QueueNode.hpp"

class Request;

PickUp_QueueNode::PickUp_QueueNode(Request *req) : _request(req), _next(nullptr) {}

PickUp_QueueNode *PickUp_QueueNode::next() {
    return _next;
}

void PickUp_QueueNode::next(PickUp_QueueNode *node) {
    _next = node;
}

Request *PickUp_QueueNode::request() {
    return _request;
}

