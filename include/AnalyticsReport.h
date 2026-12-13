#ifndef ANALYTICS_REPORT_H
#define ANALYTICS_REPORT_H

#include <string>
#include <vector>
#include <utility>
#include "LoanRecord.h"

class AnalyticsReport {
public:
    using ResourceBorrowCount = std::pair<std::string, int>;

    // Đếm số lượt mượn theo từng resourceId từ danh sách phiếu mượn
    static std::vector<ResourceBorrowCount> getTopBorrowedResources(
        const std::vector<LoanRecord>& loans,
        int topN = 5);

    // Đếm tổng số phiếu mượn, số phiếu đã trả và số phiếu đang mượn
    static int countReturnedLoans(const std::vector<LoanRecord>& loans);
    static int countActiveLoans(const std::vector<LoanRecord>& loans);

    // Tính tổng phí phạt từ danh sách mức phạt đã tính cho từng phiếu mượn
    static double calculateTotalCollectedFines(const std::vector<double>& fines);

    // In báo cáo tổng hợp ra console
    static void printSummaryReport(const std::vector<LoanRecord>& loans,
                                   const std::vector<double>& fines,
                                   int topN = 5);
};

#endif // ANALYTICS_REPORT_H
