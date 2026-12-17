#include "ConsoleUI.h"
#include "AnalyticsReport.h"
#include "Book.h"
#include "EBook.h"
#include "Journal.h"
#include "StudentMember.h"
#include "FacultyMember.h"

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace
{
const int MAX_YEAR = 2100;
const double MIN_FILE_SIZE_MB = 0.01;
const int TOP_RESOURCES = 5; // so tai nguyen hien trong bang muon nhieu nhat
const char *const DATA_FILE = "data/library.csv";

// Doc ca dong va chi nhan khi toan bo dong la mot so (khong nhan "1abc" hay "2099.9" cho so nguyen)
template <typename T>
T readNumber(const std::string &prompt, T minVal, T maxVal, const char *typeName)
{
    std::string line;
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, line))
            std::exit(0);
        std::istringstream iss(line);
        T value;
        char extra;
        if (!(iss >> value) || iss >> extra)
            std::cout << " [Loi] Dinh dang khong hop le. Vui long nhap mot " << typeName << ".\n";
        else if (value < minVal || value > maxVal)
            std::cout << " [Loi] Gia tri phai nam trong khoang [" << minVal << " - " << maxVal << "]. Vui long nhap lai.\n";
        else
            return value;
    }
}
}

const double ConsoleUI::FINE_PER_DAY = 5000.0;
const int ConsoleUI::EXTEND_DAYS = 7;

ConsoleUI::ConsoleUI() : fineCalculator(FINE_PER_DAY), storage(DATA_FILE), syncedWithFile(false), hasUnsavedChanges(false),
                         totalFinesCollected(0.0) {}

// =====================================================================
//  Vong lap chinh
// =====================================================================
void ConsoleUI::run()
{
    bool running = true;
    while (running)
    {
        clearScreen();
        displayMainMenu();
        int choice = getIntInput("Chon chuc nang (0-5): ", 0, 5);

        switch (choice)
        {
        case 1:
            resourceManagementMenu();
            break;
        case 2:
            memberManagementMenu();
            break;
        case 3:
            borrowReturnMenu();
            break;
        case 4:
            searchAndQueueMenu();
            break;
        case 5:
            analyticsAndStorageMenu();
            break;
        case 0:
            if (!confirmExit())
                break;
            std::cout << "\n[!] Cam on ban da su dung He thong Quan ly Thu vien. Tam biet!\n";
            running = false;
            break;
        }
    }
}

// =====================================================================
//  Nhap lieu khang loi
// =====================================================================
int ConsoleUI::getIntInput(const std::string &prompt, int minVal, int maxVal)
{
    return readNumber<int>(prompt, minVal, maxVal, "so nguyen");
}

double ConsoleUI::getDoubleInput(const std::string &prompt, double minVal, double maxVal)
{
    return readNumber<double>(prompt, minVal, maxVal, "so thuc");
}

std::string ConsoleUI::getStringInput(const std::string &prompt)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, input))
            std::exit(0);
        // Bo khoang trang dau/cuoi
        size_t first = input.find_first_not_of(" \t\r");
        size_t last = input.find_last_not_of(" \t\r");
        if (first != std::string::npos)
            return input.substr(first, last - first + 1);
        std::cout << " [Loi] Du lieu khong duoc de trong. Vui long nhap lai.\n";
    }
}

std::string ConsoleUI::getDateInput(const std::string &prompt, bool allowEmptyAsToday)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, input))
            std::exit(0);
        if (input.empty() && allowEmptyAsToday)
            return todayString();
        int d, m, y;
        if (parseDate(input, d, m, y))
            return addDays(input, 0); // chuan hoa ve dd/mm/yyyy
        std::cout << " [Loi] Ngay khong hop le. Dinh dang dung: dd/mm/yyyy.\n";
    }
}

void ConsoleUI::clearScreen()
{
#if defined(_WIN32) || defined(_WIN64)
    std::system("cls");
#else
    std::system("clear");
#endif
}

void ConsoleUI::pauseScreen()
{
    std::cout << "\nNhan Enter de tiep tuc...";
    std::string ignored;
    std::getline(std::cin, ignored);
}

// =====================================================================
//  Hien thi
// =====================================================================
void ConsoleUI::displayHeader(const std::string &title) const
{
    std::cout << "===========================================================\n";
    std::cout << "   " << title << "\n";
    std::cout << "===========================================================\n";
}

void ConsoleUI::displayMainMenu() const
{
    displayHeader("HE THONG QUAN LY THU VIEN THONG MINH (SMART LIBRARY)");
    std::cout << "  1. Quan ly Tai nguyen Thu vien (Book, EBook, Journal)\n";
    std::cout << "  2. Quan ly Doc gia & The Thu vien (Student, Faculty)\n";
    std::cout << "  3. Quan ly Luong Muon / Tra & Tinh Phat\n";
    std::cout << "  4. Tim kiem Tai nguyen & Dat truoc (Queue System)\n";
    std::cout << "  5. Thong ke Bieu do & Luu tru Du lieu (Persistence)\n";
    std::cout << "  0. Thoat chuong trinh\n";
    std::cout << "-----------------------------------------------------------\n";
}

void ConsoleUI::displayLoanTableHeader() const
{
    std::cout << std::left
              << std::setw(8) << "Ma PM"
              << std::setw(10) << "Doc gia"
              << std::setw(10) << "Tai lieu"
              << std::setw(12) << "Ngay muon"
              << std::setw(12) << "Han tra"
              << std::setw(12) << "Ngay tra"
              << "Trang thai\n";
    std::cout << "-----------------------------------------------------------------------------\n";
}

// =====================================================================
//  1. Menu Tai nguyen (Module TV1: Book / EBook / Journal)
// =====================================================================
void ConsoleUI::resourceManagementMenu()
{
    while (true)
    {
        clearScreen();
        displayHeader("QUAN LY TAI NGUYEN THU VIEN");
        std::cout << "  1. Them Tai nguyen moi (Sach in, Sach dien tu, Tap chi)\n";
        std::cout << "  2. Cap nhat thong tin Tai nguyen\n";
        std::cout << "  3. Xoa Tai nguyen khoi he thong\n";
        std::cout << "  4. Hien thi danh sach tat ca Tai nguyen\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chuc nang (0-4): ", 0, 4);
        switch (choice)
        {
        case 0:
            return;
        case 1:
            addResource();
            break;
        case 2:
            updateResource();
            break;
        case 3:
            removeResource();
            break;
        case 4:
            listResources();
            break;
        }
        pauseScreen();
    }
}

void ConsoleUI::addResource()
{
    std::cout << "\n  1. Sach in (Book)\n  2. Sach dien tu (EBook)\n  3. Tap chi (Journal)\n  0. Huy\n";
    int type = getIntInput("Loai tai nguyen (0-3): ", 0, 3);
    if (type == 0)
        return;

    std::string id = getStringInput("Ma tai nguyen: ");
    if (findResource(id) != nullptr)
    {
        std::cout << " [Loi] Ma tai nguyen \"" << id << "\" da ton tai.\n";
        return;
    }
    std::string title = getStringInput("Tieu de: ");
    std::string author = getStringInput("Tac gia: ");
    int year = getIntInput("Nam xuat ban: ", 1, MAX_YEAR);
    std::string genre = getStringInput("The loai: ");
    int copies = getIntInput("So ban: ", 1);
    std::string code = getStringInput(type == 3 ? "ISSN: " : "ISBN: ");

    try
    {
        std::unique_ptr<AbstractLibraryResource> resource;
        if (type == 1)
            resource.reset(new Book(id, title, author, year, genre, copies, code));
        else if (type == 2)
        {
            double fileSize = getDoubleInput("Dung luong (MB): ", MIN_FILE_SIZE_MB);
            resource.reset(new EBook(id, title, author, year, genre, copies, code, fileSize));
        }
        else
            resource.reset(new Journal(id, title, author, year, genre, copies, code));
        resources.push_back(std::move(resource));
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << " [Loi] Du lieu khong hop le: " << e.what() << "\n";
        return;
    }
    hasUnsavedChanges = true;
    std::cout << "\n[OK] Da them tai nguyen:\n";
    printResource(*resources.back());
}

void ConsoleUI::updateResource()
{
    std::string id = getStringInput("Ma tai nguyen can cap nhat: ");
    AbstractLibraryResource *current = findResource(id);
    if (current == nullptr)
    {
        std::cout << " [Loi] Khong tim thay tai nguyen \"" << id << "\".\n";
        return;
    }
    printResource(*current);

    const Book *book = dynamic_cast<const Book *>(current);
    const EBook *ebook = dynamic_cast<const EBook *>(current);
    const Journal *journal = dynamic_cast<const Journal *>(current);

    std::string title = current->getTitle();
    std::string author = current->getAuthor();
    int year = current->getYear();
    std::string genre = current->getGenre();
    int copies = current->getTotalCopies();
    std::string code = book ? book->getISBN() : ebook ? ebook->getISBN() : journal->getISSN();
    double fileSize = ebook ? ebook->getFileSizeMB() : 0.0;
    const int onLoan = current->getTotalCopies() - current->getAvailableCopies();

    std::cout << "\n  1. Tieu de\n  2. Tac gia\n  3. Nam xuat ban\n  4. The loai\n  5. So ban\n  6. "
              << (journal ? "ISSN" : "ISBN") << "\n";
    if (ebook)
        std::cout << "  7. Dung luong (MB)\n";
    std::cout << "  0. Huy\n";

    switch (getIntInput("Chon thong tin can sua: ", 0, ebook ? 7 : 6))
    {
    case 0:
        return;
    case 1:
        title = getStringInput("Tieu de moi: ");
        break;
    case 2:
        author = getStringInput("Tac gia moi: ");
        break;
    case 3:
        year = getIntInput("Nam xuat ban moi: ", 1, MAX_YEAR);
        break;
    case 4:
        genre = getStringInput("The loai moi: ");
        break;
    case 5:
        // Tong so ban khong duoc it hon so ban dang cho muon
        copies = getIntInput("So ban moi: ", onLoan > 0 ? onLoan : 1);
        break;
    case 6:
        code = getStringInput(journal ? "ISSN moi: " : "ISBN moi: ");
        break;
    case 7:
        fileSize = getDoubleInput("Dung luong moi (MB): ", MIN_FILE_SIZE_MB);
        break;
    }

    try
    {
        // Lop tai nguyen khong co setter -> tao doi tuong moi roi thay the doi tuong cu
        std::unique_ptr<AbstractLibraryResource> updated;
        if (book)
            updated.reset(new Book(id, title, author, year, genre, copies, code));
        else if (ebook)
            updated.reset(new EBook(id, title, author, year, genre, copies, code, fileSize));
        else
            updated.reset(new Journal(id, title, author, year, genre, copies, code));

        // Giu nguyen so ban dang cho muon va tong luot muon
        for (int i = 0; i < onLoan; ++i)
            updated->setIsAvailable(false);
        for (unsigned long long i = 0; i < current->getBorrowCount(); ++i)
            updated->incrementBorrowCount();

        for (auto &resource : resources)
            if (resource.get() == current)
            {
                resource = std::move(updated);
                break;
            }
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << " [Loi] Du lieu khong hop le: " << e.what() << "\n";
        return;
    }
    hasUnsavedChanges = true;
    std::cout << "\n[OK] Da cap nhat tai nguyen:\n";
    printResource(*findResource(id));
}

void ConsoleUI::removeResource()
{
    std::string id = getStringInput("Ma tai nguyen can xoa: ");
    const AbstractLibraryResource *resource = findResource(id);
    if (resource == nullptr)
    {
        std::cout << " [Loi] Khong tim thay tai nguyen \"" << id << "\".\n";
        return;
    }
    if (loanManager.isResourceOnLoan(id))
    {
        std::cout << " [Loi] Tai nguyen dang duoc muon, khong the xoa.\n";
        return;
    }
    if (!reservations.isEmpty(id))
    {
        std::cout << " [Loi] Tai nguyen dang co nguoi dat truoc, khong the xoa.\n";
        return;
    }
    printResource(*resource);
    if (getIntInput("Xac nhan xoa? (1 = Xoa, 0 = Huy): ", 0, 1) == 0)
        return;

    for (auto it = resources.begin(); it != resources.end(); ++it)
        if (it->get() == resource)
        {
            resources.erase(it);
            break;
        }
    hasUnsavedChanges = true;
    std::cout << "\n[OK] Da xoa tai nguyen \"" << id << "\".\n";
}

void ConsoleUI::listResources() const
{
    if (resources.empty())
    {
        std::cout << "  (Chua co tai nguyen nao)\n";
        return;
    }
    for (const auto &resource : resources)
        printResource(*resource);
}

void ConsoleUI::printResource(const AbstractLibraryResource &resource)
{
    // Dung bo dem rieng de khong bi anh huong boi setprecision(0) da dat tren std::cout
    std::ostringstream oss;
    resource.displayInfo(oss); // Da hinh: moi loai tai nguyen tu hien thi
    std::cout << "  " << oss.str() << "\n";
}

// =====================================================================
//  2. Menu Doc gia (Module TV2: AbstractMember / StudentMember / FacultyMember)
// =====================================================================
void ConsoleUI::memberManagementMenu()
{
    while (true)
    {
        clearScreen();
        displayHeader("QUAN LY DOC GIA & THE THU VIEN");
        std::cout << "  1. Dang ky Doc gia Sinh vien (StudentMember)\n";
        std::cout << "  2. Dang ky Doc gia Giang vien (FacultyMember)\n";
        std::cout << "  3. Xem thong tin Doc gia & Lich su muon\n";
        std::cout << "  4. Hien thi danh sach Doc gia\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chuc nang (0-4): ", 0, 4);
        switch (choice)
        {
        case 0:
            return;
        case 1:
            registerMember(false);
            break;
        case 2:
            registerMember(true);
            break;
        case 3:
            showMemberDetail();
            break;
        case 4:
            listMembers();
            break;
        }
        pauseScreen();
    }
}

void ConsoleUI::registerMember(bool isFaculty)
{
    std::string id = getStringInput("Ma doc gia: ");
    if (findMember(id) != nullptr)
    {
        std::cout << " [Loi] Ma doc gia \"" << id << "\" da ton tai.\n";
        return;
    }
    std::string name = getStringInput("Ho ten: ");
    std::string email;
    while (true)
    {
        email = getStringInput("Email: ");
        if (email.find('@') != std::string::npos)
            break;
        std::cout << " [Loi] Email phai chua ky tu '@'.\n";
    }

    if (isFaculty)
        members.push_back(std::unique_ptr<AbstractMember>(new FacultyMember(id, name, email)));
    else
        members.push_back(std::unique_ptr<AbstractMember>(new StudentMember(id, name, email)));

    hasUnsavedChanges = true;
    const AbstractMember *m = members.back().get();
    std::cout << "\n[OK] Da dang ky " << m->getMemberType() << " \"" << m->getName()
              << "\" (muon toi da " << m->getMaxBorrowLimit() << " tai lieu, "
              << m->getLoanPeriodDays() << " ngay/lan).\n";
}

void ConsoleUI::showMemberDetail()
{
    std::string id = getStringInput("Nhap ma doc gia: ");
    AbstractMember *m = findMember(id);
    if (m == nullptr)
    {
        std::cout << " [Loi] Khong tim thay doc gia \"" << id << "\".\n";
        return;
    }
    std::cout << "\n  Ma doc gia : " << m->getMemberID()
              << "\n  Ho ten     : " << m->getName()
              << "\n  Email      : " << m->getEmail()
              << "\n  Loai       : " << m->getMemberType()
              << "\n  Dang muon  : " << m->getBorrowedResourcesCount() << "/" << m->getMaxBorrowLimit()
              << "\n\n  LICH SU MUON:\n";

    bool hasAny = false;
    for (const LoanRecord &loan : loanManager.getAllRecords())
    {
        if (loan.getMemberId() != id)
            continue;
        if (!hasAny)
            displayLoanTableHeader();
        loan.displayInfo();
        hasAny = true;
    }
    if (!hasAny)
        std::cout << "  (Chua co phieu muon nao)\n";
}

void ConsoleUI::listMembers() const
{
    if (members.empty())
    {
        std::cout << "  (Chua co doc gia nao)\n";
        return;
    }
    std::cout << std::left
              << std::setw(10) << "Ma DG"
              << std::setw(25) << "Ho ten"
              << std::setw(12) << "Loai"
              << "Dang muon\n";
    std::cout << "-----------------------------------------------------------\n";
    for (const auto &m : members)
    {
        std::cout << std::left
                  << std::setw(10) << m->getMemberID()
                  << std::setw(25) << m->getName()
                  << std::setw(12) << m->getMemberType()
                  << m->getBorrowedResourcesCount() << "/" << m->getMaxBorrowLimit() << "\n";
    }
}

// =====================================================================
//  3. Menu Muon / Tra (Module TV3: LoanManager)
// =====================================================================
void ConsoleUI::borrowReturnMenu()
{
    while (true)
    {
        clearScreen();
        displayHeader("QUAN LY MUON / TRA & TINH PHAT");
        std::cout << "  1. Lap phieu Muon tai nguyen\n";
        std::cout << "  2. Xac nhan Tra tai nguyen & Tinh phi phat tre han\n";
        std::cout << "  3. Gia han thoi gian muon\n";
        std::cout << "  4. Hien thi danh sach phieu muon\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chuc nang (0-4): ", 0, 4);
        switch (choice)
        {
        case 0:
            return;
        case 1:
            borrowResource();
            break;
        case 2:
            returnResource();
            break;
        case 3:
            extendLoan();
            break;
        case 4:
            listLoans();
            break;
        }
        pauseScreen();
    }
}

void ConsoleUI::borrowResource()
{
    std::string memberId = getStringInput("Ma doc gia: ");
    AbstractMember *m = findMember(memberId);
    if (m == nullptr)
    {
        std::cout << " [Loi] Khong tim thay doc gia. Hay dang ky o Menu 2 truoc.\n";
        return;
    }
    if (!m->canBorrow())
    {
        std::cout << " [Loi] Doc gia da muon toi da " << m->getMaxBorrowLimit() << " tai lieu.\n";
        return;
    }

    std::string resourceId = getStringInput("Ma tai nguyen: ");
    AbstractLibraryResource *resource = findResource(resourceId);
    if (resource == nullptr)
    {
        std::cout << " [Loi] Khong tim thay tai nguyen. Hay them o Menu 1 truoc.\n";
        return;
    }
    if (!resource->getIsAvailable())
    {
        std::cout << " [!] Tat ca cac ban dang duoc muon. Ban co the dat truoc o Menu 4.\n";
        return;
    }
    // Bao som truoc khi hoi ngay; LoanManager van kiem tra lai va cap nhat hang cho
    if (!reservations.canTakeCopy(resourceId, memberId, resource->getAvailableCopies()))
    {
        std::cout << " [!] Cac ban con lai dang duoc giu cho nguoi dat truoc. Ban co the dat truoc o Menu 4.\n";
        return;
    }

    std::string borrowDate = getDateInput("Ngay muon (dd/mm/yyyy, Enter = hom nay): ");
    if (loanManager.borrowResource(m, resource, borrowDate, addDays(borrowDate, m->getLoanPeriodDays()), &reservations))
        hasUnsavedChanges = true;
}

void ConsoleUI::returnResource()
{
    std::string recordId = getStringInput("Ma phieu muon (vd: PM001): ");
    const LoanRecord *loan = loanManager.findRecordById(recordId);
    if (loan == nullptr)
    {
        std::cout << " [Loi] Khong tim thay phieu muon.\n";
        return;
    }
    if (loan->getIsReturned())
    {
        std::cout << " [!] Phieu muon nay da duoc tra ngay " << loan->getReturnDate() << ".\n";
        return;
    }

    std::string returnDate;
    while (true)
    {
        returnDate = getDateInput("Ngay tra (dd/mm/yyyy, Enter = hom nay): ");
        if (daysBetween(loan->getBorrowDate(), returnDate) >= 0)
            break;
        std::cout << " [Loi] Ngay tra khong duoc truoc ngay muon (" << loan->getBorrowDate() << ").\n";
    }

    AbstractMember *m = findMember(loan->getMemberId());
    if (!loanManager.returnResource(recordId, m, findResource(loan->getResourceId()), returnDate, &reservations))
        return;
    hasUnsavedChanges = true;

    int lateDays = daysBetween(loan->getDueDate(), returnDate);
    if (lateDays > 0)
    {
        // Da hinh: he so phat lay tu AbstractMember::getFineMultiplier() cua tung loai doc gia
        double fine = fineCalculator.calculateFine(lateDays, m);
        totalFinesCollected += fine;
        std::cout << "\n[!] Tre han " << lateDays << " ngay. Tien phat: "
                  << std::fixed << std::setprecision(0) << fine << " VND\n";
    }
    else
    {
        std::cout << "\n[OK] Tra dung han. Khong phat.\n";
    }
}

void ConsoleUI::extendLoan()
{
    std::string recordId = getStringInput("Ma phieu muon can gia han: ");
    const LoanRecord *loan = loanManager.findRecordById(recordId);
    if (loan != nullptr && !loan->getIsReturned() && daysBetween(loan->getDueDate(), todayString()) > 0)
    {
        std::cout << " [Loi] Phieu muon da qua han tu " << loan->getDueDate() << ", khong the gia han.\n";
        return;
    }
    // LoanManager kiem tra cac dieu kien con lai va bao loi, ke ca khi khong co phieu
    std::string newDueDate = (loan != nullptr) ? addDays(loan->getDueDate(), EXTEND_DAYS) : "";
    if (loanManager.extendLoan(recordId, newDueDate, &reservations))
        hasUnsavedChanges = true;
}

void ConsoleUI::listLoans() const
{
    loanManager.displayAllLoans();
}

// =====================================================================
//  4. Menu Tim kiem & Dat truoc (Module TV4: ReservationQueue)
// =====================================================================
void ConsoleUI::searchAndQueueMenu()
{
    while (true)
    {
        clearScreen();
        displayHeader("TIM KIEM & HANG CHO DAT TRUOC");
        std::cout << "  1. Tim kiem Tai nguyen (Theo Tieu de, Tac gia, ISBN)\n";
        std::cout << "  2. Dat truoc Tai nguyen dang duoc muon (Reservation Queue)\n";
        std::cout << "  3. Hien thi danh sach hang cho dat truoc\n";
        std::cout << "  4. Huy dat truoc\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chuc nang (0-4): ", 0, 4);
        switch (choice)
        {
        case 0:
            return;
        case 1:
            std::cout << "\n[Chuc nang dang cho SearchEngine cua Thanh vien 4 (feature/search-queue-system)...]\n";
            break;
        case 2:
            reserveResource();
            break;
        case 3:
            showReservationQueue();
            break;
        case 4:
            cancelReservation();
            break;
        }
        pauseScreen();
    }
}

void ConsoleUI::reserveResource()
{
    std::string memberId = getStringInput("Ma doc gia: ");
    AbstractMember *m = findMember(memberId);
    if (m == nullptr)
    {
        std::cout << " [Loi] Khong tim thay doc gia.\n";
        return;
    }
    std::string resourceId = getStringInput("Ma tai nguyen can dat truoc: ");
    const AbstractLibraryResource *resource = findResource(resourceId);
    if (resource == nullptr)
    {
        std::cout << " [Loi] Khong tim thay tai nguyen.\n";
        return;
    }
    if (reservations.canTakeCopy(resourceId, memberId, resource->getAvailableCopies()))
    {
        std::cout << " [!] Dang co ban san sang cho ban, ban co the muon truc tiep o Menu 3.\n";
        return;
    }
    if (reservations.isMemberInQueue(resourceId, memberId))
    {
        std::cout << " [!] Doc gia da co trong hang cho cua tai nguyen nay.\n";
        return;
    }
    reservations.enqueue(resourceId, m);
    hasUnsavedChanges = true;
    std::cout << "\n[OK] Da dat truoc. Vi tri trong hang cho: " << reservations.getQueueSize(resourceId) << "\n";
}

void ConsoleUI::cancelReservation()
{
    std::string memberId = getStringInput("Ma doc gia: ");
    std::string resourceId = getStringInput("Ma tai nguyen can huy dat truoc: ");
    const int position = reservations.getPosition(resourceId, memberId);
    if (!reservations.remove(resourceId, memberId))
    {
        std::cout << " [Loi] Doc gia khong co trong hang cho cua tai nguyen nay.\n";
        return;
    }
    hasUnsavedChanges = true;
    std::cout << "\n[OK] Da huy dat truoc.\n";

    // Nguoi vua huy dang duoc giu ban -> ban do chuyen cho nguoi tiep theo
    const int available = findResource(resourceId)->getAvailableCopies();
    const AbstractMember *next = reservations.peek(resourceId, available - 1);
    if (position < available && next != nullptr)
        std::cout << "[Thong bao] Tai nguyen " << resourceId << " da san sang cho doc gia "
                  << next->getName() << " (" << next->getMemberID() << ").\n";
}

void ConsoleUI::showReservationQueue() const
{
    std::string resourceId = getStringInput("Ma tai nguyen: ");
    std::cout << "\nHang cho cua tai nguyen " << resourceId << ":\n";
    reservations.displayQueue(resourceId);
}

// =====================================================================
//  5. Menu Thong ke & Luu tru (cho Module TV5)
// =====================================================================
void ConsoleUI::analyticsAndStorageMenu()
{
    while (true)
    {
        clearScreen();
        displayHeader("THONG KE & LUU TRU DU LIEU");
        std::cout << "  1. Hien thi thong ke luot muon va doanh thu phi phat\n";
        std::cout << "  2. Luu toan bo du lieu he thong ra tep tin (File Save)\n";
        std::cout << "  3. Tai du lieu he thong tu tep tin (File Load)\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chuc nang (0-3): ", 0, 3);
        switch (choice)
        {
        case 0:
            return;
        case 1:
            showStatistics();
            break;
        case 2:
            saveData();
            break;
        case 3:
            loadData();
            break;
        }
        pauseScreen();
    }
}

void ConsoleUI::showStatistics() const
{
    const std::vector<LoanRecord> &loans = loanManager.getAllRecords();
    int overdue = 0;
    std::string today = todayString();
    for (const LoanRecord &loan : loans)
        if (!loan.getIsReturned() && daysBetween(loan.getDueDate(), today) > 0)
            overdue++;

    std::cout << "\n  Tong so doc gia        : " << members.size()
              << "\n  Tong so luot muon      : " << loans.size()
              << "\n    - Dang muon          : " << AnalyticsReport::countActiveLoans(loans)
              << "\n    - Da tra             : " << AnalyticsReport::countReturnedLoans(loans)
              << "\n    - Qua han (chua tra) : " << overdue
              << "\n  Doanh thu phi phat     : " << std::fixed << std::setprecision(0)
              << totalFinesCollected << " VND\n";

    std::cout << "\n  TAI NGUYEN MUON NHIEU NHAT (toi da " << TOP_RESOURCES << "):\n";
    const auto topResources = AnalyticsReport::getTopBorrowedResources(loans, TOP_RESOURCES);
    if (topResources.empty())
        std::cout << "  (Chua co luot muon nao)\n";
    int rank = 1;
    for (const auto &entry : topResources)
    {
        // Phieu cu van con sau khi tai nguyen bi xoa
        const AbstractLibraryResource *resource = findResource(entry.first);
        std::cout << "  " << rank++ << ". [" << entry.first << "] "
                  << (resource != nullptr ? resource->getTitle() : "(da xoa)")
                  << " - " << entry.second << " luot\n";
    }
}

void ConsoleUI::saveData()
{
    // Tranh ghi de du lieu cu khi nguoi dung quen tai len truoc
    if (!syncedWithFile && storage.fileExists())
    {
        std::cout << "\n [!] Tep " << storage.getFilePath() << " da co du lieu ma ban chua tai len.\n";
        if (getIntInput("Ghi de du lieu cu? (1 = Ghi de, 0 = Huy): ", 0, 1) == 0)
            return;
    }
    try
    {
        storage.save(resources, members, loanManager.getAllRecords(), reservations, totalFinesCollected);
    }
    catch (const std::runtime_error &e)
    {
        std::cout << " [Loi] " << e.what() << "\n";
        return;
    }
    syncedWithFile = true;
    hasUnsavedChanges = false;
    std::cout << "\n[OK] Da luu " << resources.size() << " tai nguyen, " << members.size() << " doc gia, "
              << loanManager.getAllRecords().size() << " phieu muon vao " << storage.getFilePath() << "\n";
}

bool ConsoleUI::confirmExit()
{
    if (!hasUnsavedChanges)
        return true;
    std::cout << "\n [!] Co thay doi chua luu.\n";
    switch (getIntInput("1 = Luu roi thoat, 2 = Thoat khong luu, 0 = O lai: ", 0, 2))
    {
    case 1:
        saveData();
        if (!hasUnsavedChanges)
            return true;
        pauseScreen(); // chua luu duoc -> o lai de nguoi dung doc thong bao
        return false;
    case 2:
        return true;
    default:
        return false;
    }
}

void ConsoleUI::loadData()
{
    if (!storage.fileExists())
    {
        std::cout << "\n [!] Chua co tep du lieu " << storage.getFilePath() << ".\n";
        return;
    }
    if (!resources.empty() || !members.empty())
    {
        std::cout << "\n [!] Du lieu dang co trong chuong trinh se bi thay bang du lieu trong tep.\n";
        if (getIntInput("Tiep tuc? (1 = Tai, 0 = Huy): ", 0, 1) == 0)
            return;
    }

    StorageService::ResourceList newResources;
    StorageService::MemberList newMembers;
    std::vector<LoanRecord> newLoans;
    LoanManager newLoanManager;
    ReservationQueue newReservations;
    double newFines = 0.0;
    try
    {
        storage.load(newResources, newMembers, newLoans, newReservations, newFines);
        for (const LoanRecord &loan : newLoans)
        {
            int d, m, y;
            if (!parseDate(loan.getBorrowDate(), d, m, y) || !parseDate(loan.getDueDate(), d, m, y) ||
                (loan.getIsReturned() && !parseDate(loan.getReturnDate(), d, m, y)))
                throw std::runtime_error("Phieu muon " + loan.getRecordId() + " co ngay khong hop le");

            // LoanManager dua vao so trong ma PMxxx de sinh ma moi khong trung
            int number = 0;
            char first = 0, second = 0;
            std::istringstream idStream(loan.getRecordId());
            if (!(idStream >> first >> second >> number) || first != 'P' || second != 'M' ||
                number < 1 || !idStream.eof())
                throw std::runtime_error("Ma phieu muon khong hop le: " + loan.getRecordId());
            newLoanManager.addLoadedRecord(loan);
        }
    }
    catch (const std::runtime_error &e)
    {
        std::cout << " [Loi] " << e.what() << "\n       Du lieu hien tai duoc giu nguyen.\n";
        return;
    }

    resources.swap(newResources);
    members.swap(newMembers);
    std::swap(loanManager, newLoanManager);
    std::swap(reservations, newReservations);
    totalFinesCollected = newFines;
    syncedWithFile = true;
    hasUnsavedChanges = false;
    std::cout << "\n[OK] Da tai " << resources.size() << " tai nguyen, " << members.size() << " doc gia, "
              << loanManager.getAllRecords().size() << " phieu muon tu " << storage.getFilePath() << "\n";
}

// =====================================================================
//  Tra cuu noi bo
// =====================================================================
AbstractLibraryResource *ConsoleUI::findResource(const std::string &resourceId) const
{
    for (const auto &resource : resources)
        if (resource->getId() == resourceId)
            return resource.get();
    return nullptr;
}

AbstractMember *ConsoleUI::findMember(const std::string &memberId) const
{
    for (const auto &m : members)
        if (m->getMemberID() == memberId)
            return m.get();
    return nullptr;
}

// =====================================================================
//  Xu ly ngay thang
// =====================================================================
bool ConsoleUI::parseDate(const std::string &date, int &day, int &month, int &year)
{
    char sep1, sep2;
    std::istringstream iss(date);
    if (!(iss >> day >> sep1 >> month >> sep2 >> year) || sep1 != '/' || sep2 != '/')
        return false;
    std::string rest;
    if (iss >> rest)
        return false;
    if (year < 1900 || year > 2100 || month < 1 || month > 12 || day < 1)
        return false;
    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (month == 2 && leap)
        maxDay = 29;
    return day <= maxDay;
}

std::string ConsoleUI::todayString()
{
    std::time_t now = std::time(nullptr);
    std::tm *t = std::localtime(&now);
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << t->tm_mday << "/"
        << std::setw(2) << (t->tm_mon + 1) << "/" << (t->tm_year + 1900);
    return oss.str();
}

std::string ConsoleUI::addDays(const std::string &date, int days)
{
    int d, m, y;
    if (!parseDate(date, d, m, y))
        return date;
    std::tm t = {};
    t.tm_mday = d + days;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12; // tranh lech ngay do DST
    std::mktime(&t);
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << t.tm_mday << "/"
        << std::setw(2) << (t.tm_mon + 1) << "/" << (t.tm_year + 1900);
    return oss.str();
}

int ConsoleUI::daysBetween(const std::string &from, const std::string &to)
{
    int d1, m1, y1, d2, m2, y2;
    if (!parseDate(from, d1, m1, y1) || !parseDate(to, d2, m2, y2))
        return 0;
    std::tm a = {}, b = {};
    a.tm_mday = d1; a.tm_mon = m1 - 1; a.tm_year = y1 - 1900; a.tm_hour = 12;
    b.tm_mday = d2; b.tm_mon = m2 - 1; b.tm_year = y2 - 1900; b.tm_hour = 12;
    double seconds = std::difftime(std::mktime(&b), std::mktime(&a));
    return static_cast<int>(seconds / 86400.0 + (seconds >= 0 ? 0.5 : -0.5));
}
