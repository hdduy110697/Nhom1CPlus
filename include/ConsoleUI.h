#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>
#include <vector>
#include <memory>
#include <climits>

#include "AbstractLibraryResource.h"
#include "AbstractMember.h"
#include "LoanRecord.h"
#include "ReservationQueue.h"
#include "FineCalculator.h"
#include "StorageService.h"

class ConsoleUI
{
public:
    ConsoleUI();
    ~ConsoleUI() = default;

    // ConsoleUI so huu du lieu -> khong cho phep sao chep
    ConsoleUI(const ConsoleUI &) = delete;
    ConsoleUI &operator=(const ConsoleUI &) = delete;

    // Vong lap dieu khien chinh cua ung dung
    void run();

    // Cac ham tien ich ho tro Nhap lieu an toan (Input Validation)
    static int getIntInput(const std::string &prompt, int minVal = INT_MIN, int maxVal = INT_MAX);
    static double getDoubleInput(const std::string &prompt, double minVal = 0.0, double maxVal = 1e12);
    static std::string getStringInput(const std::string &prompt);
    static std::string getDateInput(const std::string &prompt, bool allowEmptyAsToday = true);
    static void clearBuffer();
    static void clearScreen();
    static void pauseScreen();

private:
    static const double FINE_PER_DAY;  // Tien phat co ban moi ngay tre han (VND)
    static const int EXTEND_DAYS;      // So ngay duoc gia han moi lan

    // ---------- Du lieu tich hop tu cac Module ----------
    std::vector<std::unique_ptr<AbstractLibraryResource>> resources; // Module TV1
    std::vector<std::unique_ptr<AbstractMember>> members; // Module TV2
    std::vector<LoanRecord> loans;                        // Module TV3
    ReservationQueue reservations;                        // Module TV4
    FineCalculator fineCalculator;                        // Module TV5
    StorageService storage;                               // Module TV5
    bool syncedWithFile; // da luu hoac tai trong phien nay
    int nextLoanNumber;
    double totalFinesCollected;

    // ---------- Hien thi ----------
    void displayHeader(const std::string &title) const;
    void displayMainMenu() const;
    void displayLoanTableHeader() const;

    // ---------- Menu phan cap ----------
    void resourceManagementMenu();
    void memberManagementMenu();
    void borrowReturnMenu();
    void searchAndQueueMenu();
    void analyticsAndStorageMenu();

    // ---------- Chuc nang Tai nguyen ----------
    void addResource();
    void updateResource();
    void removeResource();
    void listResources() const;
    static void printResource(const AbstractLibraryResource &resource);

    // ---------- Chuc nang Doc gia ----------
    void registerMember(bool isFaculty);
    void showMemberDetail();
    void listMembers() const;

    // ---------- Chuc nang Muon / Tra ----------
    void borrowResource();
    void returnResource();
    void extendLoan();
    void listLoans() const;

    // ---------- Chuc nang Dat truoc ----------
    void reserveResource();
    void showReservationQueue() const;

    // ---------- Thong ke ----------
    void showStatistics() const;

    // ---------- Luu tru ----------
    void saveData();
    void loadData();

    // ---------- Tra cuu noi bo ----------
    AbstractLibraryResource *findResource(const std::string &resourceId) const;
    AbstractMember *findMember(const std::string &memberId) const;
    LoanRecord *findLoan(const std::string &recordId);
    bool isResourceOnLoan(const std::string &resourceId) const;

    // ---------- Xu ly ngay thang (dd/mm/yyyy) ----------
    static std::string todayString();
    static std::string addDays(const std::string &date, int days);
    static int daysBetween(const std::string &from, const std::string &to);
    static bool parseDate(const std::string &date, int &day, int &month, int &year);
};

#endif // CONSOLE_UI_H
