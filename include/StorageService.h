#ifndef STORAGE_SERVICE_H
#define STORAGE_SERVICE_H

#include <memory>
#include <string>
#include <vector>

#include "AbstractLibraryResource.h"
#include "AbstractMember.h"
#include "LoanRecord.h"
#include "ReservationQueue.h"

// Luu va tai toan bo du lieu thu vien bang mot tep CSV.
// Moi dong bat dau bang loai ban ghi: RESOURCE, MEMBER, LOAN, RESERVATION, FINES.
// So ban con lai va so tai lieu dang muon khong luu, ma tinh lai tu cac phieu chua tra.
class StorageService {
public:
    using ResourceList = std::vector<std::unique_ptr<AbstractLibraryResource>>;
    using MemberList = std::vector<std::unique_ptr<AbstractMember>>;

    explicit StorageService(const std::string& filePath);

    const std::string& getFilePath() const;
    bool fileExists() const;

    // Ghi ra tep tam roi moi thay tep cu, nen loi giua chung khong lam hong du lieu da luu.
    // Nem std::runtime_error neu khong ghi duoc.
    void save(const ResourceList& resources, const MemberList& members,
              const std::vector<LoanRecord>& loans, const ReservationQueue& reservations,
              double totalFines) const;

    // Nem std::runtime_error neu khong doc duoc hoac tep sai; khi do cac tham so giu nguyen.
    void load(ResourceList& resources, MemberList& members,
              std::vector<LoanRecord>& loans, ReservationQueue& reservations,
              double& totalFines) const;

private:
    std::string filePath;
};

#endif // STORAGE_SERVICE_H
