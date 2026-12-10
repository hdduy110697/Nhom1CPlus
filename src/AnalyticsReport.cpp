#include "AnalyticsReport.h"
#include <algorithm>
#include <iostream>
#include <map>

std::vector<AnalyticsReport::ResourceBorrowCount> AnalyticsReport::getTopBorrowedResources(
    const std::vector<LoanRecord>& loans,
    int topN) {
    std::vector<ResourceBorrowCount> result;
    if (topN <= 0 || loans.empty()) {
        return result;
    }

    std::map<std::string, int> borrowCountByResource;
    for (const auto& loan : loans) {
        const std::string& resId = loan.getResourceId();
        if (!resId.empty()) {
            borrowCountByResource[resId] += 1;
        }
    }

    result.reserve(borrowCountByResource.size());
    for (const auto& entry : borrowCountByResource) {
        result.push_back(entry);
    }

    // Sắp xếp giảm dần theo số lượt mượn; nếu bằng nhau thì ưu tiên mã ID tăng dần
    std::sort(result.begin(), result.end(),
              [](const ResourceBorrowCount& a, const ResourceBorrowCount& b) {
                  if (a.second != b.second) {
                      return a.second > b.second;
                  }
                  return a.first < b.first;
              });

    if (static_cast<size_t>(topN) < result.size()) {
        result.resize(static_cast<size_t>(topN));
    }

    return result;
}

int AnalyticsReport::countReturnedLoans(const std::vector<LoanRecord>& loans) {
    int count = 0;
    for (const auto& loan : loans) {
        if (loan.getIsReturned()) {
            ++count;
        }
    }
    return count;
}

int AnalyticsReport::countActiveLoans(const std::vector<LoanRecord>& loans) {
    int count = 0;
    for (const auto& loan : loans) {
        if (!loan.getIsReturned()) {
            ++count;
        }
    }
    return count;
}

double AnalyticsReport::calculateTotalCollectedFines(const std::vector<double>& fines) {
    double total = 0.0;
    for (double fine : fines) {
        if (fine > 0.0) {
            total += fine;
        }
    }
    return total;
}

void AnalyticsReport::printSummaryReport(const std::vector<LoanRecord>& loans,
                                       const std::vector<double>& fines,
                                       int topN) {
    int totalLoans = static_cast<int>(loans.size());
    int returnedLoans = countReturnedLoans(loans);
    int activeLoans = countActiveLoans(loans);
    double totalFines = calculateTotalCollectedFines(fines);

    std::cout << "=== BAO CAO THONG KE THU VIEN ===\n";
    std::cout << "Tong so phieu muon : " << totalLoans << "\n";
    std::cout << "Da tra             : " << returnedLoans << "\n";
    std::cout << "Dang muon          : " << activeLoans << "\n";
    std::cout << "Tong phi phat      : " << totalFines << "\n";

    std::vector<ResourceBorrowCount> topResources = getTopBorrowedResources(loans, topN);
    std::cout << "--- Top " << topN << " tai nguyen muon nhieu nhat ---\n";
    if (topResources.empty()) {
        std::cout << "(Khong co du lieu)\n";
        return;
    }

    for (size_t i = 0; i < topResources.size(); ++i) {
        std::cout << (i + 1) << ". " << topResources[i].first
                  << " - " << topResources[i].second << " luot\n";
    }
}
