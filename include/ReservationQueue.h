#ifndef RESERVATION_QUEUE_H
#define RESERVATION_QUEUE_H

#include <string>
#include <deque>
#include <map>
#include <vector>

// Forward declaration de tranh phu thuoc vong (Circular Dependency)
class AbstractMember;

// Lop quan ly hang cho dat truoc cho tung tai nguyen
class ReservationQueue {
private:
    // Map anh xa: resourceId -> hang doi con tro doc gia dang cho
    std::map<std::string, std::deque<AbstractMember*> > queues;

public:
    ReservationQueue();
    ~ReservationQueue();

    // Them doc gia vao hang cho cua tai nguyen
    void enqueue(const std::string& resourceId, AbstractMember* member);

    // Lay va xoa doc gia dau hang cho (tra ve NULL neu rong)
    AbstractMember* dequeue(const std::string& resourceId);

    // Xem doc gia o vi tri bat ky (0 = dau hang) ma khong xoa; tra ve NULL neu khong co
    AbstractMember* peek(const std::string& resourceId, int position = 0) const;

    // Xoa mot doc gia khoi hang cho, du dang o vi tri nao; tra ve false neu khong co
    bool remove(const std::string& resourceId, const std::string& memberId);

    // Vi tri cua doc gia (0 = dau hang); neu khong cho thi bang do dai hang
    int getPosition(const std::string& resourceId, const std::string& memberId) const;

    // Con N ban ranh thi giu cho N nguoi dau hang; ban du thi ai cung muon duoc
    bool canTakeCopy(const std::string& resourceId, const std::string& memberId,
                     int availableCopies) const;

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
