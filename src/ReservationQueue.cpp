#include "ReservationQueue.h"
#include "AbstractMember.h"
#include <iostream>

ReservationQueue::ReservationQueue() {}

// Hang cho chi giu con tro, khong so huu doc gia -> khong delete
ReservationQueue::~ReservationQueue() {}

void ReservationQueue::enqueue(const std::string& resourceId, AbstractMember* member) {
    if (member == NULL) return;
    queues[resourceId].push(member);
}

AbstractMember* ReservationQueue::dequeue(const std::string& resourceId) {
    std::map<std::string, std::queue<AbstractMember*> >::iterator it = queues.find(resourceId);
    if (it == queues.end() || it->second.empty()) return NULL;
    AbstractMember* front = it->second.front();
    it->second.pop();
    return front;
}

AbstractMember* ReservationQueue::peek(const std::string& resourceId) const {
    std::map<std::string, std::queue<AbstractMember*> >::const_iterator it = queues.find(resourceId);
    if (it == queues.end() || it->second.empty()) return NULL;
    return it->second.front();
}

bool ReservationQueue::isEmpty(const std::string& resourceId) const {
    return getQueueSize(resourceId) == 0;
}

int ReservationQueue::getQueueSize(const std::string& resourceId) const {
    std::map<std::string, std::queue<AbstractMember*> >::const_iterator it = queues.find(resourceId);
    if (it == queues.end()) return 0;
    return static_cast<int>(it->second.size());
}

bool ReservationQueue::isMemberInQueue(const std::string& resourceId, const std::string& memberId) const {
    std::map<std::string, std::queue<AbstractMember*> >::const_iterator it = queues.find(resourceId);
    if (it == queues.end()) return false;
    std::queue<AbstractMember*> copy = it->second;
    while (!copy.empty()) {
        if (copy.front()->getMemberID() == memberId) return true;
        copy.pop();
    }
    return false;
}

std::vector<std::string> ReservationQueue::getMemberIds(const std::string& resourceId) const {
    std::vector<std::string> ids;
    std::map<std::string, std::queue<AbstractMember*> >::const_iterator it = queues.find(resourceId);
    if (it == queues.end()) return ids;
    std::queue<AbstractMember*> copy = it->second;
    while (!copy.empty()) {
        ids.push_back(copy.front()->getMemberID());
        copy.pop();
    }
    return ids;
}

void ReservationQueue::displayQueue(const std::string& resourceId) const {
    std::map<std::string, std::queue<AbstractMember*> >::const_iterator it = queues.find(resourceId);
    if (it == queues.end() || it->second.empty()) {
        std::cout << "  (Hang cho cua tai nguyen " << resourceId << " dang trong)\n";
        return;
    }
    std::queue<AbstractMember*> copy = it->second;
    int position = 1;
    while (!copy.empty()) {
        AbstractMember* m = copy.front();
        std::cout << "  " << position++ << ". [" << m->getMemberID() << "] "
                  << m->getName() << " (" << m->getMemberType() << ")\n";
        copy.pop();
    }
}
