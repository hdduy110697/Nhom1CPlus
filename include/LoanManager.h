#ifndef LOAN_MANAGER_H
#define LOAN_MANAGER_H

#include <vector>
#include <string>
#include <iostream>
#include "LoanRecord.h"

// Forward declarations giup doc lap hoan toan voi TV1, TV2, TV4
class AbstractMember;
class ReservationQueue;

class LoanManager {
private:
    std::vector<LoanRecord> loanRecords;
    int recordCounter;

    // Sinh ma phieu muon tu dong theo quy uoc PMxxx (VD: PM001, PM002...)
    std::string generateNextRecordId();

public:
    LoanManager();
    ~LoanManager();

    // Nghiep vu muon tai nguyen:
    // - Kiem tra member->canBorrow()
    // - Kiem tra tai nguyen co dang bi muon hay khong (isResourceOnLoan)
    // - Kiem tra hang cho dat truoc (ReservationQueue): chi uu tien nguoi dung dau hang
    // - Tao LoanRecord moi, goi member->increaseBorrowed()
    bool borrowResource(AbstractMember* member,
                        const std::string& resourceId,
                        const std::string& borrowDate,
                        const std::string& dueDate,
                        ReservationQueue* reservationQueue = nullptr);

    // Nghiep vu tra tai nguyen:
    // - Xac thuc recordId ton tai va chua tra
    // - Kiem tra rang buoc member (neu truyen vao) phai khop voi record->getMemberId()
    // - Cap nhat trang thai da tra, ngay tra va goi member->decreaseBorrowed()
    // - Thong bao cho nguoi tiep theo trong ReservationQueue (neu co)
    bool returnResource(const std::string& recordId,
                        AbstractMember* member,
                        const std::string& returnDate,
                        ReservationQueue* reservationQueue = nullptr);

    // Gia han phieu muon
    bool extendLoan(const std::string& recordId,
                    const std::string& newDueDate,
                    const ReservationQueue* reservationQueue = nullptr);

    // Truy van & Ho tro luu tru (StorageService)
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
