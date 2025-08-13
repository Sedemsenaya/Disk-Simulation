//
// Created by Colli on 11/16/2023.
//

#include "Look_QueueNode.hpp"

class request;

Look_QueueNode::Look_QueueNode(Request *req) : _request(req), _next(nullptr) {}

Look_QueueNode *Look_QueueNode::next() {
    return _next;
}

void Look_QueueNode::next(Look_QueueNode *node) {
    _next = node;
}

Request *Look_QueueNode::request() {
    return _request;
}