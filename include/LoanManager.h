#ifndef LOAN_MANAGER_H
#define LOAN_MANAGER_H

#include <vector>
#include <string>
#include <iostream>
#include "LoanRecord.h"

class AbstractLibraryResource;
class AbstractMember;
class ReservationQueue;

class LoanManager {
public:
    static constexpr int MAX_EXTENSIONS = 1; // so lan gia han toi da cua moi phieu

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
    // - Kiem tra tai nguyen con ban san sang hay khong (resource->getIsAvailable)
    // - Kiem tra hang cho dat truoc (ReservationQueue): con N ban ranh thi giu cho N nguoi dau hang
    // - Tao LoanRecord moi, goi member->increaseBorrowed(), giam mot ban co san
    bool borrowResource(AbstractMember* member,
                        AbstractLibraryResource* resource,
                        const std::string& borrowDate,
                        const std::string& dueDate,
                        ReservationQueue* reservationQueue = nullptr);

    // Nghiep vu tra tai nguyen:
    // - Xac thuc recordId ton tai va chua tra
    // - member va resource phai khop voi phieu muon (bat buoc, de so dem luon dung)
    // - Cap nhat trang thai da tra, ngay tra, goi member->decreaseBorrowed(), tra lai mot ban
    // - Tien phat khong tinh o day: dung FineCalculator
    // - Thong bao cho nguoi tiep theo trong ReservationQueue (neu co)
    bool returnResource(const std::string& recordId,
                        AbstractMember* member,
                        AbstractLibraryResource* resource,
                        const std::string& returnDate,
                        ReservationQueue* reservationQueue = nullptr);

    // Gia han phieu muon, toi da MAX_EXTENSIONS lan va khi khong co ai dat truoc.
    // Noi goi tu kiem tra phieu da qua han chua (LoanManager khong xu ly ngay thang).
    bool extendLoan(const std::string& recordId,
                    const std::string& newDueDate,
                    const ReservationQueue* reservationQueue = nullptr);

    // Truy van & Ho tro luu tru (StorageService)
    LoanRecord* findRecordById(const std::string& recordId);
    // Co it nhat mot ban dang duoc muon (khong co nghia la da het ban)
    bool isResourceOnLoan(const std::string& resourceId) const;
    std::vector<LoanRecord> getActiveLoansByMember(const std::string& memberId) const;
    const std::vector<LoanRecord>& getAllRecords() const;
    void addLoadedRecord(const LoanRecord& record);

    // Hien thi danh sach phieu muon theo dinh dang bang ConsoleUI
    void displayAllLoans() const;
    void displayActiveLoans() const;
};

#endif // LOAN_MANAGER_H
