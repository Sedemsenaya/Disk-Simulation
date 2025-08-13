
#ifndef DISKSIM_X_REQUESTEVENT_HPP
#define DISKSIM_X_REQUESTEVENT_HPP


class Request;

class RequestEvent {
public:
    RequestEvent(Request *request) : request(request) {}

    Request *getRequest() const {
        if(this==nullptr){
            return nullptr;
        }
        return request;
    }



private:
    Request *request;
};
#endif //DISKSIM_X_REQUESTEVENT_HPP
