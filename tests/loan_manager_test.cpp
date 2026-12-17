#undef NDEBUG
#include "Book.h"
#include "FacultyMember.h"
#include "Fine.h"
#include "FineCalculator.h"
#include "LoanManager.h"
#include "ReservationQueue.h"
#include "StudentMember.h"

#include <cassert>

int main()
{
    const std::string borrowDate = "01/12/2026", dueDate = "15/12/2026";
    Book book("B1", "Algorithms", "An", 2020, "CS", 2, "97801");
    Book other("B2", "Networks", "Bao", 2021, "CS", 5, "97802");
    StudentMember an("SV1", "An", "an@x"), binh("SV2", "Binh", "binh@x");
    FacultyMember chi("GV1", "Chi", "chi@x");
    ReservationQueue queue;
    LoanManager manager;

    // Hai ban: hai nguoi muon duoc cung luc, nguoi thu ba vao hang cho
    assert(manager.borrowResource(&an, &book, borrowDate, dueDate, &queue));
    assert(manager.borrowResource(&binh, &book, borrowDate, dueDate, &queue));
    assert(!book.getIsAvailable() && book.getBorrowCount() == 2);
    assert(!manager.borrowResource(&chi, &book, borrowDate, dueDate, &queue));
    assert(queue.getQueueSize("B1") == 1 && chi.getBorrowedResourcesCount() == 0);

    // Gia han bi chan khi co nguoi dat truoc
    assert(!manager.extendLoan("PM001", "22/12/2026", &queue));

    // Sai doc gia, sai tai nguyen hoac thieu thong tin: khong thay doi gi
    assert(!manager.returnResource("PM001", &binh, &book, dueDate, &queue));
    assert(!manager.returnResource("PM001", &an, &other, dueDate, &queue));
    assert(!manager.returnResource("PM001", &an, nullptr, dueDate, &queue));
    assert(!manager.returnResource("PM999", &an, &book, dueDate, &queue));
    assert(!manager.findRecordById("PM001")->getIsReturned());
    assert(an.getBorrowedResourcesCount() == 1 && book.getAvailableCopies() == 0);

    // Tra dung: cap nhat ca doc gia lan so ban; khong tra duoc lan hai
    assert(manager.returnResource("PM001", &an, &book, dueDate, &queue));
    assert(an.getBorrowedResourcesCount() == 0 && book.getAvailableCopies() == 1);
    assert(!manager.returnResource("PM001", &an, &book, dueDate, &queue));

    // Chi nguoi dau hang cho moi duoc muon
    assert(!manager.borrowResource(&an, &book, borrowDate, dueDate, &queue));
    assert(manager.borrowResource(&chi, &book, borrowDate, dueDate, &queue));
    assert(queue.isEmpty("B1"));
    assert(manager.extendLoan("PM003", "22/12/2026", &queue));
    assert(manager.findRecordById("PM003")->getDueDate() == "22/12/2026");
    // Moi phieu chi gia han mot lan
    assert(!manager.extendLoan("PM003", "29/12/2026", &queue));
    assert(manager.findRecordById("PM003")->getDueDate() == "22/12/2026");

    // Het han muc muon
    for (int i = 0; i < 3; ++i)
        assert(manager.borrowResource(&an, &other, borrowDate, dueDate));
    assert(!manager.borrowResource(&an, &other, borrowDate, dueDate));

    // Hai ban ranh, mot nguoi cho: nguoi khac muon duoc ban du, khong lay mat ban dang giu
    Book shared("B3", "Databases", "Dung", 2022, "CS", 2, "97803");
    FacultyMember giang("GV2", "Giang", "g@x"), hoa("GV3", "Hoa", "h@x");
    queue.enqueue("B3", &binh);
    assert(manager.borrowResource(&giang, &shared, borrowDate, dueDate, &queue));
    assert(queue.getQueueSize("B3") == 1);
    assert(!manager.borrowResource(&hoa, &shared, borrowDate, dueDate, &queue));
    assert(shared.getAvailableCopies() == 1);

    // Hai ban giu cho hai nguoi dau hang: nguoi thu hai muon truoc cung duoc
    queue.enqueue("B3", &hoa);
    const std::string giangLoan = manager.getAllRecords().back().getRecordId();
    assert(manager.returnResource(giangLoan, &giang, &shared, dueDate, &queue));
    assert(manager.borrowResource(&hoa, &shared, borrowDate, dueDate, &queue));
    assert(queue.getQueueSize("B3") == 1 && queue.peek("B3") == &binh);

    // Huy dat truoc: ban dang giu duoc tha ra
    assert(!queue.remove("B3", "GV2") && queue.remove("B3", "SV2") && queue.isEmpty("B3"));
    assert(!queue.remove("B3", "SV2") && queue.peek("B3") == nullptr);
    assert(manager.borrowResource(&giang, &shared, borrowDate, dueDate, &queue));

    // Nap du lieu co ma khong lien tuc: ma moi khong trung
    LoanManager loaded;
    loaded.addLoadedRecord(LoanRecord("PM005", "SV9", "B9", borrowDate, dueDate));
    assert(loaded.borrowResource(&binh, &other, borrowDate, dueDate));
    assert(loaded.findRecordById("PM006") != nullptr);

    // Fine luu so tien do FineCalculator tinh, khong lam doi dinh dang std::cout
    FineCalculator calculator(5000.0);
    Fine fine("F001", "PM003", "GV1", 4, calculator.calculateFine(4, &chi));
    assert(fine.getTotalAmount() == 10000.0);
    const std::ios_base::fmtflags flags = std::cout.flags();
    const std::streamsize precision = std::cout.precision();
    fine.displayInfo();
    assert(std::cout.flags() == flags && std::cout.precision() == precision);
}
