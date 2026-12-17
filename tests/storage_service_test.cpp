#undef NDEBUG
#include "Book.h"
#include "EBook.h"
#include "FacultyMember.h"
#include "Journal.h"
#include "StorageService.h"
#include "StudentMember.h"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

namespace {
const char* const PATH = "storage_service_test.csv";

void writeFile(const std::string& text) {
    std::ofstream(PATH, std::ios::binary) << text;
}

// Tep sai phai bi tu choi va khong lam thay doi du lieu dang co
void assertRejected(const std::string& text) {
    writeFile(text);
    StorageService::ResourceList resources;
    StorageService::MemberList members;
    std::vector<LoanRecord> loans;
    ReservationQueue queue;
    double fines = 7.0;
    resources.emplace_back(new Book("OLD", "Old", "X", 2000, "CS", 1, "1"));
    bool rejected = false;
    try {
        StorageService(PATH).load(resources, members, loans, queue, fines);
    } catch (const std::runtime_error& e) {
        rejected = true;
        std::cout << e.what() << "\n";
    }
    assert(rejected);
    assert(resources.size() == 1 && resources[0]->getId() == "OLD" && fines == 7.0);
}
} // namespace

int main() {
    StorageService storage(PATH);
    StorageService::ResourceList resources;
    StorageService::MemberList members;
    std::vector<LoanRecord> loans;
    ReservationQueue queue;

    // Ky tu dac biet trong CSV va tieng Viet co dau
    const std::string title = "C++, \"nang cao\"\nTập 2";
    resources.emplace_back(new Book("B1", title, "Ân", 2020, "CS", 2, "97801"));
    resources.emplace_back(new EBook("E1", "Networks", "Bao", 2021, "CS", 1, "97802", 0.1));
    resources.emplace_back(new Journal("J1", "Computing", "Chi", 2022, "CS", 0, "1234-5679"));
    members.emplace_back(new StudentMember("SV1", "An", "an@x"));
    members.emplace_back(new FacultyMember("GV1", "Chi", "chi@x"));
    members.emplace_back(new StudentMember("SV2", "Binh", "binh@x"));
    loans.push_back(LoanRecord("PM001", "SV1", "B1", "01/12/2026", "15/12/2026", "20/12/2026", true));
    loans.push_back(LoanRecord("PM002", "SV1", "E1", "02/12/2026", "16/12/2026", "", false, 1));
    loans.push_back(LoanRecord("PM003", "SV1", "DELETED", "02/12/2026", "16/12/2026", "03/12/2026", true));
    resources[0]->incrementBorrowCount();
    resources[1]->incrementBorrowCount();
    resources[1]->setIsAvailable(false);
    members[0]->increaseBorrowed();
    queue.enqueue("E1", members[2].get());
    queue.enqueue("E1", members[1].get());

    storage.save(resources, members, loans, queue, 1500000.5);
    storage.save(resources, members, loans, queue, 1500000.5); // ghi de tep cu
    assert(storage.fileExists());
    std::ifstream saved(PATH, std::ios::binary);
    const std::string valid((std::istreambuf_iterator<char>(saved)), std::istreambuf_iterator<char>());
    saved.close();

    StorageService::ResourceList r;
    StorageService::MemberList m;
    std::vector<LoanRecord> l;
    ReservationQueue q;
    double fines = 0.0;
    storage.load(r, m, l, q, fines);

    assert(fines == 1500000.5);
    assert(r.size() == 3 && r[0]->getTitle() == title && r[0]->getAuthor() == "Ân");
    assert(r[0]->getAvailableCopies() == 2 && r[0]->getBorrowCount() == 1);
    const EBook* ebook = dynamic_cast<const EBook*>(r[1].get());
    assert(ebook && ebook->getFileSizeMB() == 0.1 && ebook->getISBN() == "97802");
    assert(!ebook->getIsAvailable() && ebook->getBorrowCount() == 1);
    const Journal* journal = dynamic_cast<const Journal*>(r[2].get());
    assert(journal && journal->getISSN() == "1234-5679" && journal->getTotalCopies() == 0);
    assert(m.size() == 3 && dynamic_cast<FacultyMember*>(m[1].get()));
    assert(m[0]->getBorrowedResourcesCount() == 1 && m[0]->getEmail() == "an@x");
    assert(l.size() == 3 && l[0].getIsReturned() && l[0].getReturnDate() == "20/12/2026");
    assert(!l[1].getIsReturned() && l[1].getDueDate() == "16/12/2026");
    assert(l[0].getExtensionCount() == 0 && l[1].getExtensionCount() == 1);
    // Hang cho giu dung thu tu va tro toi doc gia moi, khong phai doi tuong cu
    assert(q.getQueueSize("E1") == 2 && q.dequeue("E1") == m[2].get() && q.dequeue("E1") == m[1].get());

    // Tep sai (hoac tep cu)
    const std::string head = "SMARTLIBRARY,1\n";
    const std::string book = "RESOURCE,Book,B1,T,A,2020,CS,1,0,978,\n";
    const std::string student = "MEMBER,Student,SV1,An,an@x\n";
    const std::string loan = "LOAN,PM001,SV1,B1,01/12/2026,15/12/2026,\n";
    // Tep luu truoc khi co cot so lan gia han van tai duoc
    writeFile(head + book + student + loan + "END,3\n");
    storage.load(r, m, l, q, fines);
    assert(l.size() == 1 && l[0].getExtensionCount() == 0 && !l[0].getIsReturned());

    assertRejected("");
    assertRejected("SMARTLIBRARY,2\nEND,0\n");
    assertRejected(valid.substr(0, valid.size() / 2));
    assertRejected(valid.substr(0, valid.rfind("END")));
    assertRejected(head + book + "END,5\n");
    assertRejected(head + book + book + "END,2\n");
    assertRejected(head + "RESOURCE,Book,B1,T,A,nam,CS,1,0,978,\nEND,1\n");
    assertRejected(head + "RESOURCE,Book,B1,T,A,2020,CS,-1,0,978,\nEND,1\n");
    assertRejected(head + "RESOURCE,Book,B1,T,A,2020,CS,1,99999999999,978,\nEND,1\n");
    assertRejected(head + book + loan + "END,2\n");
    assertRejected(head + book + student + loan + "LOAN,PM002,SV1,B1,01/12/2026,15/12/2026,\nEND,4\n");
    assertRejected(head + book + "RESERVATION,B1,SV9\nEND,2\n");

    std::remove(PATH);
    assert(!storage.fileExists());
    bool missingRejected = false;
    try {
        storage.load(r, m, l, q, fines);
    } catch (const std::runtime_error&) {
        missingRejected = true;
    }
    assert(missingRejected);
}
