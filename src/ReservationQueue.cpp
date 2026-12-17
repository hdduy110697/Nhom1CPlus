#include "ReservationQueue.h"
#include "AbstractMember.h"
#include <iostream>

ReservationQueue::ReservationQueue() {}

// Hang cho chi giu con tro, khong so huu doc gia -> khong delete
ReservationQueue::~ReservationQueue() {}

void ReservationQueue::enqueue(const std::string& resourceId, AbstractMember* member) {
    if (member == NULL) return;
    queues[resourceId].push_back(member);
}

AbstractMember* ReservationQueue::dequeue(const std::string& resourceId) {
    AbstractMember* front = peek(resourceId);
    if (front != NULL) queues[resourceId].pop_front();
    return front;
}

AbstractMember* ReservationQueue::peek(const std::string& resourceId, int position) const {
    if (position < 0 || position >= getQueueSize(resourceId)) return NULL;
    return queues.at(resourceId)[position];
}

bool ReservationQueue::remove(const std::string& resourceId, const std::string& memberId) {
    const int position = getPosition(resourceId, memberId);
    if (position == getQueueSize(resourceId)) return false;
    std::deque<AbstractMember*>& queue = queues[resourceId];
    queue.erase(queue.begin() + position);
    return true;
}

int ReservationQueue::getPosition(const std::string& resourceId, const std::string& memberId) const {
    const int size = getQueueSize(resourceId);
    for (int i = 0; i < size; ++i)
        if (peek(resourceId, i)->getMemberID() == memberId) return i;
    return size;
}

bool ReservationQueue::canTakeCopy(const std::string& resourceId, const std::string& memberId,
                                   int availableCopies) const {
    return getPosition(resourceId, memberId) < availableCopies;
}

bool ReservationQueue::isEmpty(const std::string& resourceId) const {
    return getQueueSize(resourceId) == 0;
}

int ReservationQueue::getQueueSize(const std::string& resourceId) const {
    std::map<std::string, std::deque<AbstractMember*> >::const_iterator it = queues.find(resourceId);
    if (it == queues.end()) return 0;
    return static_cast<int>(it->second.size());
}

bool ReservationQueue::isMemberInQueue(const std::string& resourceId, const std::string& memberId) const {
    return getPosition(resourceId, memberId) < getQueueSize(resourceId);
}

std::vector<std::string> ReservationQueue::getMemberIds(const std::string& resourceId) const {
    std::vector<std::string> ids;
    for (int i = 0; i < getQueueSize(resourceId); ++i)
        ids.push_back(peek(resourceId, i)->getMemberID());
    return ids;
}

void ReservationQueue::displayQueue(const std::string& resourceId) const {
    if (isEmpty(resourceId)) {
        std::cout << "  (Hang cho cua tai nguyen " << resourceId << " dang trong)\n";
        return;
    }
    for (int i = 0; i < getQueueSize(resourceId); ++i) {
        const AbstractMember* m = peek(resourceId, i);
        std::cout << "  " << (i + 1) << ". [" << m->getMemberID() << "] "
                  << m->getName() << " (" << m->getMemberType() << ")\n";
    }
}
