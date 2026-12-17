#ifndef RESERVATION_QUEUE_H
#define RESERVATION_QUEUE_H

#include <string>
#include <queue>
#include <map>
#include <vector>

// Forward declaration de tranh phu thuoc vong (Circular Dependency)
class AbstractMember;

// Lop quan ly hang cho dat truoc cho tung tai nguyen
class ReservationQueue {
private:
    // Map anh xa: resourceId -> hang doi con tro doc gia dang cho
    std::map<std::string, std::queue<AbstractMember*> > queues;

public:
    ReservationQueue();
    ~ReservationQueue();

    // Them doc gia vao hang cho cua tai nguyen
    void enqueue(const std::string& resourceId, AbstractMember* member);

    // Lay va xoa doc gia dau hang cho (tra ve NULL neu rong)
    AbstractMember* dequeue(const std::string& resourceId);

    // Xem doc gia dau hang cho ma khong xoa
    AbstractMember* peek(const std::string& resourceId) const;

    // Kiem tra hang cho co rong khong
    bool isEmpty(const std::string& resourceId) const;

    // Lay so luong nguoi dang cho cua mot tai nguyen
    int getQueueSize(const std::string& resourceId) const;

    // Kiem tra doc gia da co trong hang cho cua tai nguyen nay chua
    bool isMemberInQueue(const std::string& resourceId, const std::string& memberId) const;

    // Lay ma doc gia dang cho, theo dung thu tu hang cho (dung khi luu ra tep)
    std::vector<std::string> getMemberIds(const std::string& resourceId) const;

    // Hien thi danh sach hang cho cua mot tai nguyen
    void displayQueue(const std::string& resourceId) const;
};

#endif // RESERVATION_QUEUE_H
