
#ifndef DISKSIM_X_TIMEREVENT_HPP
#define DISKSIM_X_TIMEREVENT_HPP

class TimerEvent {
public:
    TimerEvent(double simulationTime) : simulationTime(simulationTime) {}

    double getSimulationTime() const {
        return simulationTime;
    }

private:
    double simulationTime;
};

#endif //DISKSIM_X_TIMEREVENT_HPP
