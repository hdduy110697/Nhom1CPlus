#undef NDEBUG
#include "AnalyticsReport.h"

#include <cassert>

int main()
{
    std::vector<LoanRecord> loans;
    assert(AnalyticsReport::getTopBorrowedResources(loans, 5).empty());

    const std::string resourceIds[] = {"B2", "B3", "B1", "B3", "B2", "B3", "B1"};
    for (const std::string& id : resourceIds)
        loans.push_back(LoanRecord("PM", "SV1", id, "01/12/2026", "15/12/2026"));
    loans[0].setIsReturned(true);
    loans[1].setIsReturned(true);
    assert(AnalyticsReport::countReturnedLoans(loans) == 2);
    assert(AnalyticsReport::countActiveLoans(loans) == 5);

    // Nhieu luot nhat dung dau; bang luot thi xep theo ma
    const auto all = AnalyticsReport::getTopBorrowedResources(loans, 5);
    assert(all.size() == 3);
    assert(all[0].first == "B3" && all[0].second == 3);
    assert(all[1].first == "B1" && all[1].second == 2);
    assert(all[2].first == "B2" && all[2].second == 2);
    assert(AnalyticsReport::getTopBorrowedResources(loans, 2).size() == 2);
    assert(AnalyticsReport::getTopBorrowedResources(loans, 0).empty());
}
