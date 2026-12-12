#ifndef LOAN_MANAGER_H
#define LOAN_MANAGER_H

#include <vector>
#include <string>
#include <iostream>
#include "LoanRecord.h"

// Forward declarations giup doc lap voi TV1 va giam phu thuoc vong
class AbstractLibraryResource;
class AbstractMember;
class ReservationQueue;

class LoanManager {
private:
    std::vector<LoanRecord> loanRecords;
    int recordCounter;

    std::string generateNextRecordId();

public:
    LoanManager();
    ~LoanManager();

    // Nghiep vu muon sach:
    // Khop voi AbstractMember.h: getMemberID(), canBorrow(), increaseBorrowed()
    // Khop voi ReservationQueue.h: isMemberInQueue(), enqueue(), getQueueSize(), isEmpty(), peek(), dequeue()
    bool borrowResource(AbstractMember* member,
                        AbstractLibraryResource* resource,
                        const std::string& borrowDate,
                        const std::string& dueDate,
                        ReservationQueue* reservationQueue = NULL);

    // Nghiep vu tra sach:
    // Khop voi AbstractMember.h: decreaseBorrowed()
    // Khop voi ReservationQueue.h: isEmpty(), dequeue()
    bool returnResource(const std::string& recordId,
                        AbstractMember* member,
                        AbstractLibraryResource* resource,
                        const std::string& returnDate,
                        ReservationQueue* reservationQueue = NULL);

    // Gia han phieu muon
    bool extendLoan(const std::string& recordId, const std::string& newDueDate);

    // Truy van & Hien thi
    LoanRecord* findRecordById(const std::string& recordId);
    std::vector<LoanRecord> getActiveLoansByMember(const std::string& memberId) const;
    const std::vector<LoanRecord>& getAllRecords() const;
    void addLoadedRecord(const LoanRecord& record);

    void displayAllLoans() const;
    void displayActiveLoans() const;
};

#endif // LOAN_MANAGER_H
