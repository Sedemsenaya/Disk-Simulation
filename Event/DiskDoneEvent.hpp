
#ifndef DISKSIM_X_DISKDONEEVENT_HPP
#define DISKSIM_X_DISKDONEEVENT_HPP


class Disk;
class DiskDoneEvent {
public:
    DiskDoneEvent(Disk *disk, double completionTime)
    : disk(disk), completionTime(completionTime) {}

    Disk* getDisk() const {
        return disk;
    }

    double getCompletionTime() const {
        return completionTime;
    }

private:
    Disk *disk;
    double completionTime;
};



#endif //DISKSIM_X_DISKDONEEVENT_HPP
