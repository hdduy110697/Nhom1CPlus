#ifndef LOAN_MANAGER_H
#define LOAN_MANAGER_H

#include <vector>
#include <string>
#include <iostream>
#include "LoanRecord.h"

// Forward declarations giup doc lap voi module TV1 (AbstractLibraryResource)
// va tranh phu thuoc vong voi AbstractMember (TV2) & ReservationQueue (TV4)
class AbstractLibraryResource;
class AbstractMember;
class ReservationQueue;

class LoanManager {
private:
    std::vector<LoanRecord> loanRecords;
    int recordCounter;

    // Sinh ma phieu muon tu dong theo quy uoc ConsoleUI (VD: PM001, PM002...)
    std::string generateNextRecordId();

public:
    LoanManager();
    ~LoanManager();

    // Nghiep vu muon tai nguyen:
    // - Kiem tra member->canBorrow()
    // - Kiem tra trang thai kha dung cua tai nguyen (resource->getIsAvailable())
    // - Kiem tra hang cho dat truoc (ReservationQueue): chi uu tien nguoi dung dau hang
    // - Tao LoanRecord voi ma PMxxx, cap nhat trang thai tai nguyen & member->increaseBorrowed()
    bool borrowResource(AbstractMember* member,
                        AbstractLibraryResource* resource,
                        const std::string& borrowDate,
                        const std::string& dueDate,
                        ReservationQueue* reservationQueue = NULL);

    // Nghiep vu tra tai nguyen:
    // - Cap nhat trang thai da tra va ngay tra tren LoanRecord
    // - Tra lai trang thai kha dung cho tai nguyen & goi member->decreaseBorrowed()
    // - Kiem tra hang cho ReservationQueue: neu co nguoi dang doi thi thong bao nguoi tiep theo
    bool returnResource(const std::string& recordId,
                        AbstractMember* member,
                        AbstractLibraryResource* resource,
                        const std::string& returnDate,
                        ReservationQueue* reservationQueue = NULL);

    // Gia han phieu muon
    bool extendLoan(const std::string& recordId,
                    const std::string& newDueDate,
                    const ReservationQueue* reservationQueue = NULL);

    // Truy van & Ho tro luu tru
    LoanRecord* findRecordById(const std::string& recordId);
    bool isResourceOnLoan(const std::string& resourceId) const;
    std::vector<LoanRecord> getActiveLoansByMember(const std::string& memberId) const;
    const std::vector<LoanRecord>& getAllRecords() const;
    void addLoadedRecord(const LoanRecord& record);

    // Hien thi danh sach phieu muon theo dinh dang bang ConsoleUI
    void displayAllLoans() const;
    void displayActiveLoans() const;
};

#endif // LOAN_MANAGER_H
