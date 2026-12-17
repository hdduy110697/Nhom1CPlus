#include "LoanManager.h"
#include "AbstractLibraryResource.h"
#include "AbstractMember.h"
#include "ReservationQueue.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>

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
    if (member == nullptr || resource == nullptr) {
        std::cout << " [Loi] Thong tin doc gia hoac tai nguyen khong hop le.\n";
        return false;
    }
    const std::string& resourceId = resource->getId();

    // 1. Kiem tra han muc muon toi da cua doc gia (AbstractMember::canBorrow)
    if (!member->canBorrow()) {
        std::cout << " [Loi] Doc gia " << member->getName()
                  << " da muon toi da " << member->getMaxBorrowLimit() << " tai lieu.\n";
        return false;
    }

    // 2. Kiem tra tai nguyen con ban nao san sang khong
    if (!resource->getIsAvailable()) {
        std::cout << " [!] Tat ca cac ban cua tai nguyen \"" << resourceId
                  << "\" dang duoc muon. Ban co the dat truoc trong hang cho.\n";
        if (reservationQueue != nullptr) {
            if (!reservationQueue->isMemberInQueue(resourceId, member->getMemberID())) {
                reservationQueue->enqueue(resourceId, member);
                std::cout << " [OK] Da them vao hang cho. Vi tri: "
                          << reservationQueue->getQueueSize(resourceId) << "\n";
            } else {
                std::cout << " [!] Doc gia da co trong hang cho cua tai nguyen nay.\n";
            }
        }
        return false;
    }

    // 3. Ban ranh duoc giu cho nhung nguoi dau hang cho; nguoi khac chi muon duoc ban du
    if (reservationQueue != nullptr) {
        if (!reservationQueue->canTakeCopy(resourceId, member->getMemberID(), resource->getAvailableCopies())) {
            std::cout << " [!] Cac ban con lai dang duoc giu cho nguoi dat truoc.\n";
            return false;
        }
        reservationQueue->remove(resourceId, member->getMemberID());
    }

    // 4. Tao phieu muon moi theo quy uoc PMxxx
    std::string newId = generateNextRecordId();
    LoanRecord record(newId, member->getMemberID(), resourceId, borrowDate, dueDate, "", false);
    loanRecords.push_back(record);

    // 5. Cap nhat so luong dang muon cua doc gia va so ban con lai
    member->increaseBorrowed();
    resource->setIsAvailable(false);
    resource->incrementBorrowCount();

    std::cout << "\n[OK] Da lap phieu muon " << newId << " cho doc gia "
              << member->getName() << ". Han tra: " << dueDate << "\n";
    return true;
}

bool LoanManager::returnResource(const std::string& recordId,
                                 AbstractMember* member,
                                 AbstractLibraryResource* resource,
                                 const std::string& returnDate,
                                 ReservationQueue* reservationQueue) {
    LoanRecord* record = findRecordById(recordId);
    if (record == nullptr) {
        std::cout << " [Loi] Khong tim thay phieu muon ma: " << recordId << "\n";
        return false;
    }

    if (record->getIsReturned()) {
        std::cout << " [!] Phieu muon nay da duoc tra ngay " << record->getReturnDate() << ".\n";
        return false;
    }

    if (member == nullptr || resource == nullptr) {
        std::cout << " [Loi] Thong tin doc gia hoac tai nguyen khong hop le.\n";
        return false;
    }

    // Kiem tra rang buoc: doc gia va tai nguyen phai khop voi phieu muon
    if (member->getMemberID() != record->getMemberId()) {
        std::cout << " [Loi] Doc gia " << member->getMemberID()
                  << " khong phai nguoi dung ten phieu muon " << recordId
                  << " (chu phieu: " << record->getMemberId() << ").\n";
        return false;
    }
    if (resource->getId() != record->getResourceId()) {
        std::cout << " [Loi] Tai nguyen " << resource->getId()
                  << " khong khop voi phieu muon " << recordId
                  << " (tai nguyen: " << record->getResourceId() << ").\n";
        return false;
    }

    // 1. Cap nhat trang thai phieu muon
    record->setReturnDate(returnDate);
    record->setIsReturned(true);

    // 2. Giam bo dem cua doc gia va tra lai mot ban
    member->decreaseBorrowed();
    resource->setIsAvailable(true);

    std::cout << "\n[OK] Da ghi nhan tra tai nguyen cho phieu " << recordId << ".\n";

    // 3. Thong bao cho nguoi vua den luot: them ban ranh thu N thi den nguoi thu N
    if (reservationQueue != nullptr) {
        const AbstractMember* nextMember = reservationQueue->peek(record->getResourceId(),
                                                                  resource->getAvailableCopies() - 1);
        if (nextMember != nullptr) {
            std::cout << "[Thong bao] Tai nguyen " << record->getResourceId()
                      << " da san sang cho doc gia " << nextMember->getName()
                      << " (" << nextMember->getMemberID() << ").\n";
        }
    }

    return true;
}

bool LoanManager::extendLoan(const std::string& recordId,
                             const std::string& newDueDate,
                             const ReservationQueue* reservationQueue) {
    LoanRecord* record = findRecordById(recordId);
    if (record == nullptr) {
        std::cout << " [Loi] Khong tim thay phieu muon.\n";
        return false;
    }
    if (record->getIsReturned()) {
        std::cout << " [Loi] Phieu muon da tra, khong the gia han.\n";
        return false;
    }
    if (reservationQueue != nullptr && !reservationQueue->isEmpty(record->getResourceId())) {
        std::cout << " [Loi] Tai nguyen dang co nguoi dat truoc, khong the gia han.\n";
        return false;
    }
    if (record->getExtensionCount() >= MAX_EXTENSIONS) {
        std::cout << " [Loi] Moi phieu chi duoc gia han toi da " << MAX_EXTENSIONS << " lan.\n";
        return false;
    }
    record->setDueDate(newDueDate);
    record->setExtensionCount(record->getExtensionCount() + 1);
    std::cout << "\n[OK] Da gia han phieu " << recordId << ". Han tra moi: " << newDueDate << "\n";
    return true;
}

LoanRecord* LoanManager::findRecordById(const std::string& recordId) {
    for (size_t i = 0; i < loanRecords.size(); ++i) {
        if (loanRecords[i].getRecordId() == recordId) {
            return &loanRecords[i];
        }
    }
    return nullptr;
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

    // Parse so thu tu lon nhat tu ma PMxxx (tranh trung ma neu du lieu khong lien tuc)
    const std::string& id = record.getRecordId();
    if (id.size() > 2 && id[0] == 'P' && id[1] == 'M') {
        int num = std::atoi(id.substr(2).c_str());
        if (num > recordCounter) {
            recordCounter = num;
        }
    } else if (static_cast<int>(loanRecords.size()) > recordCounter) {
        recordCounter = static_cast<int>(loanRecords.size());
    }
}

void LoanManager::displayAllLoans() const {
    if (loanRecords.empty()) {
        std::cout << "  (Chua co phieu muon nao)\n";
        return;
    }
    std::cout << std::left
              << std::setw(8) << "Ma PM"
              << std::setw(10) << "Doc gia"
              << std::setw(10) << "Tai lieu"
              << std::setw(12) << "Ngay muon"
              << std::setw(12) << "Han tra"
              << std::setw(12) << "Ngay tra"
              << "Trang thai\n";
    std::cout << "-----------------------------------------------------------------------------\n";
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
                          << "Trang thai\n";
                std::cout << "-----------------------------------------------------------------------------\n";
                found = true;
            }
            loanRecords[i].displayInfo();
        }
    }
    if (!found) {
        std::cout << "  (Khong co phieu muon nao dang hoat dong)\n";
    }
}
