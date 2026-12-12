#include "LoanManager.h"
#include "AbstractLibraryResource.h"
#include "AbstractMember.h"
#include "ReservationQueue.h"
#include <sstream>
#include <iomanip>

LoanManager::LoanManager() : recordCounter(0) {}

LoanManager::~LoanManager() {}

std::string LoanManager::generateNextRecordId() {
    recordCounter++;
    std::ostringstream oss;
    oss << "PM" << std::setw(3) << std::setfill('0') << recordCounter;
    return oss.str();
}

bool LoanManager::borrowResource(AbstractMember* member,
                                 AbstractLibraryResource* resource,
                                 const std::string& borrowDate,
                                 const std::string& dueDate,
                                 ReservationQueue* reservationQueue) {
    if (member == NULL || resource == NULL) {
        std::cout << " [Loi] Thong tin doc gia hoac tai nguyen khong hop le.
";
        return false;
    }

    // 1. Kiem tra han muc muon toi da cua doc gia (AbstractMember::canBorrow)
    if (!member->canBorrow()) {
        std::cout << " [Loi] Doc gia " << member->getName()
                  << " da muon toi da " << member->getMaxBorrowLimit() << " tai lieu.
";
        return false;
    }

    // 2. Kiem tra tinh trang san sang cua tai nguyen
    if (!resource->getIsAvailable() || isResourceOnLoan(resource->getId())) {
        std::cout << " [!] Tai nguyen "" << resource->getTitle()
                  << "" hien dang duoc muon. Ban co the dat truoc trong hang cho.
";
        if (reservationQueue != NULL) {
            if (!reservationQueue->isMemberInQueue(resource->getId(), member->getMemberID())) {
                reservationQueue->enqueue(resource->getId(), member);
                std::cout << " [OK] Da them vao hang cho. Vi tri: "
                          << reservationQueue->getQueueSize(resource->getId()) << "
";
            } else {
                std::cout << " [!] Doc gia da co trong hang cho cua tai nguyen nay.
";
            }
        }
        return false;
    }

    // 3. Neu co hang cho, chi nguoi dung dau hang moi duoc muon
    if (reservationQueue != NULL && !reservationQueue->isEmpty(resource->getId())) {
        AbstractMember* firstInLine = reservationQueue->peek(resource->getId());
        if (firstInLine != NULL && firstInLine->getMemberID() != member->getMemberID()) {
            std::cout << " [!] Tai nguyen dang duoc giu cho doc gia "
                      << firstInLine->getMemberID() << " (dau hang cho).
";
            return false;
        }
        reservationQueue->dequeue(resource->getId());
    }

    // 4. Tao phieu muon moi theo quy uoc PMxxx
    std::string newId = generateNextRecordId();
    LoanRecord record(newId, member->getMemberID(), resource->getId(), borrowDate, dueDate, "", false);
    loanRecords.push_back(record);

    // 5. Cap nhat trang thai tai nguyen va so luong dang muon cua doc gia
    resource->setIsAvailable(false);
    resource->incrementBorrowCount();
    member->increaseBorrowed();

    std::cout << "
[OK] Da lap phieu muon " << newId << " cho doc gia "
              << member->getName() << ". Han tra: " << dueDate << "
";
    return true;
}

bool LoanManager::returnResource(const std::string& recordId,
                                 AbstractMember* member,
                                 AbstractLibraryResource* resource,
                                 const std::string& returnDate,
                                 ReservationQueue* reservationQueue) {
    LoanRecord* record = findRecordById(recordId);
    if (record == NULL) {
        std::cout << " [Loi] Khong tim thay phieu muon ma: " << recordId << "
";
        return false;
    }

    if (record->getIsReturned()) {
        std::cout << " [!] Phieu muon nay da duoc tra ngay " << record->getReturnDate() << ".
";
        return false;
    }

    // 1. Cap nhat trang thai phieu muon
    record->setReturnDate(returnDate);
    record->setIsReturned(true);

    // 2. Cap nhat trang thai tai nguyen & giam bo dem muon cua doc gia
    if (resource != NULL) {
        resource->setIsAvailable(true);
    }
    if (member != NULL) {
        member->decreaseBorrowed();
    }

    std::cout << "
[OK] Da ghi nhan tra tai nguyen cho phieu " << recordId << ".
";

    // 3. Thong bao cho nguoi tiep theo trong hang cho (neu co)
    if (resource != NULL && reservationQueue != NULL && !reservationQueue->isEmpty(resource->getId())) {
        AbstractMember* nextMember = reservationQueue->peek(resource->getId());
        if (nextMember != NULL) {
            std::cout << "[Thong bao] Tai nguyen " << resource->getId()
                      << " da san sang cho doc gia " << nextMember->getName()
                      << " (" << nextMember->getMemberID() << ").
";
        }
    }

    return true;
}

bool LoanManager::extendLoan(const std::string& recordId,
                             const std::string& newDueDate,
                             const ReservationQueue* reservationQueue) {
    LoanRecord* record = findRecordById(recordId);
    if (record == NULL) {
        std::cout << " [Loi] Khong tim thay phieu muon.
";
        return false;
    }
    if (record->getIsReturned()) {
        std::cout << " [Loi] Phieu muon da tra, khong the gia han.
";
        return false;
    }
    if (reservationQueue != NULL && !reservationQueue->isEmpty(record->getResourceId())) {
        std::cout << " [Loi] Tai nguyen dang co nguoi dat truoc, khong the gia han.
";
        return false;
    }
    record->setDueDate(newDueDate);
    std::cout << "
[OK] Da gia han phieu " << recordId << ". Han tra moi: " << newDueDate << "
";
    return true;
}

LoanRecord* LoanManager::findRecordById(const std::string& recordId) {
    for (size_t i = 0; i < loanRecords.size(); ++i) {
        if (loanRecords[i].getRecordId() == recordId) {
            return &loanRecords[i];
        }
    }
    return NULL;
}

bool LoanManager::isResourceOnLoan(const std::string& resourceId) const {
    for (size_t i = 0; i < loanRecords.size(); ++i) {
        if (loanRecords[i].getResourceId() == resourceId && !loanRecords[i].getIsReturned()) {
            return true;
        }
    }
    return false;
}

std::vector<LoanRecord> LoanManager::getActiveLoansByMember(const std::string& memberId) const {
    std::vector<LoanRecord> result;
    for (size_t i = 0; i < loanRecords.size(); ++i) {
        if (loanRecords[i].getMemberId() == memberId && !loanRecords[i].getIsReturned()) {
            result.push_back(loanRecords[i]);
        }
    }
    return result;
}

const std::vector<LoanRecord>& LoanManager::getAllRecords() const {
    return loanRecords;
}

void LoanManager::addLoadedRecord(const LoanRecord& record) {
    loanRecords.push_back(record);
    if (loanRecords.size() > static_cast<size_t>(recordCounter)) {
        recordCounter = static_cast<int>(loanRecords.size());
    }
}

void LoanManager::displayAllLoans() const {
    if (loanRecords.empty()) {
        std::cout << "  (Chua co phieu muon nao)
";
        return;
    }
    std::cout << std::left
              << std::setw(8) << "Ma PM"
              << std::setw(10) << "Doc gia"
              << std::setw(10) << "Tai lieu"
              << std::setw(12) << "Ngay muon"
              << std::setw(12) << "Han tra"
              << std::setw(12) << "Ngay tra"
              << "Trang thai
";
    std::cout << "-----------------------------------------------------------------------------
";
    for (size_t i = 0; i < loanRecords.size(); ++i) {
        loanRecords[i].displayInfo();
    }
}

void LoanManager::displayActiveLoans() const {
    bool found = false;
    for (size_t i = 0; i < loanRecords.size(); ++i) {
        if (!loanRecords[i].getIsReturned()) {
            if (!found) {
                std::cout << std::left
                          << std::setw(8) << "Ma PM"
                          << std::setw(10) << "Doc gia"
                          << std::setw(10) << "Tai lieu"
                          << std::setw(12) << "Ngay muon"
                          << std::setw(12) << "Han tra"
                          << std::setw(12) << "Ngay tra"
                          << "Trang thai
";
                std::cout << "-----------------------------------------------------------------------------
";
                found = true;
            }
            loanRecords[i].displayInfo();
        }
    }
    if (!found) {
        std::cout << "  (Khong co phieu muon nao dang hoat dong)
";
    }
}
