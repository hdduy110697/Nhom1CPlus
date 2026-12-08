#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <iomanip>

class ConsoleUI
{
public:
    ConsoleUI() = default;
    ~ConsoleUI() = default;

    // Vòng lặp điều khiển chính của ứng dụng
    void run()
    {
        bool running = true;
        while (running)
        {
            clearScreen();
            displayMainMenu();
            int choice = getIntInput("Chon chức năng (0-5): ", 0, 5);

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
                std::cout << "\n[!] Cam on ban da su dung He thong Quan ly Thu vien. Tam biệt!\n";
                running = false;
                break;
            }
        }
    }

    // Các hàm tiện ích hỗ trợ Nhập liệu an toàn (Input Validation)
    static int getIntInput(const std::string &prompt, int minVal = INT_MIN, int maxVal = INT_MAX)
    {
        int value;
        while (true)
        {
            std::cout << prompt;
            if (std::cin >> value)
            {
                if (value >= minVal && value <= maxVal)
                {
                    clearBuffer();
                    return value;
                }
                std::cout << " [Loi] Gia tri phai nằm trong khoảng [" << minVal << " - " << maxVal << "]. Vui long nhap lai.\n";
            }
            else
            {
                std::cout << " [Loi] Dinh dang khong hop le. Vui long nhap mot so nguyen.\n";
                std::cin.clear();
                clearBuffer();
            }
        }
    }

    static std::string getStringInput(const std::string &prompt)
    {
        std::string input;
        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, input);
            if (!input.empty())
            {
                return input;
            }
            std::cout << " [Loi] Du lieu khong duoc de trống. Vui long nhap lai.\n";
        }
    }

    static void clearBuffer()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    static void clearScreen()
    {
#if defined(_WIN32) || defined(_WIN64)
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    static void pauseScreen()
    {
        std::cout << "\nNhan Enter de tiep tuc...";
        std::cin.get();
    }

private:
    void displayHeader(const std::string &title) const
    {
        std::cout << "===========================================================\n";
        std::cout << "   " << title << "\n";
        std::cout << "===========================================================\n";
    }

    void displayMainMenu() const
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

    void resourceManagementMenu()
    {
        clearScreen();
        displayHeader("QUAN LY TAI NGUYEN THU VIEN");
        std::cout << "  1. Them Tai nguyen moi (Sach in, Sach dien tu, Tap chi)\n";
        std::cout << "  2. Cap nhat thong tin Tai nguyen\n";
        std::cout << "  3. Xoa Tai nguyen khoi he thong\n";
        std::cout << "  4. Hien thi danh sach tat ca Tai nguyen\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chức năng (0-4): ", 0, 4);
        if (choice == 0)
            return;

        std::cout << "\n[Chuc nang dang duoc ket noi toi Module cua Thanh vien 1...]\n";
        pauseScreen();
    }

    void memberManagementMenu()
    {
        clearScreen();
        displayHeader("QUAN LY DOC GIA & THE THU VIEN");
        std::cout << "  1. Dang ky Doc gia Sinh vien (StudentMember)\n";
        std::cout << "  2. Dang ky Doc gia Giang vien (FacultyMember)\n";
        std::cout << "  3. Xem thông tin Doc gia & Lich su muon\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chức năng (0-3): ", 0, 3);
        if (choice == 0)
            return;

        std::cout << "\n[Chuc nang dang duoc ket noi toi Module cua Thanh vien 2...]\n";
        pauseScreen();
    }

    void borrowReturnMenu()
    {
        clearScreen();
        displayHeader("QUAN LY MUON / TRA & TINH PHAT");
        std::cout << "  1. Lap phieu Muon tai nguyen\n";
        std::cout << "  2. Xac nhan Tra tai nguyen & Tinh phi phat tre han\n";
        std::cout << "  3. Gia han thoi gian muon\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chức năng (0-3): ", 0, 3);
        if (choice == 0)
            return;

        std::cout << "\n[Chuc nang dang duoc ket noi toi Module cua Thanh vien 3...]\n";
        pauseScreen();
    }

    void searchAndQueueMenu()
    {
        clearScreen();
        displayHeader("TIM KIEM & HANG CHO DAT TRUOC");
        std::cout << "  1. Tim kiem Tai nguyen (Theo Tieu de, Tac gia, ISBN)\n";
        std::cout << "  2. Dat truoc Tai nguyen dang duoc muon (Reservation Queue)\n";
        std::cout << "  3. Hien thi danh sach hang cho dat truoc\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chức năng (0-3): ", 0, 3);
        if (choice == 0)
            return;

        std::cout << "\n[Chuc nang dang duoc ket noi toi Module cua Thanh vien 4...]\n";
        pauseScreen();
    }

    void analyticsAndStorageMenu()
    {
        clearScreen();
        displayHeader("THONG KE & LUU TRU DU LIEU");
        std::cout << "  1. Hien thi thong ke luot muon va doanh thu phi phat\n";
        std::cout << "  2. Luu toan bo du lieu he thong ra tệp tin (File Save)\n";
        std::cout << "  3. Tải du lieu he thong tu tệp tin (File Load)\n";
        std::cout << "  0. Quay lai Menu chinh\n";
        std::cout << "-----------------------------------------------------------\n";

        int choice = getIntInput("Chon chức năng (0-3): ", 0, 3);
        if (choice == 0)
            return;

        std::cout << "\n[Chuc nang dang duoc ket noi toi Module cua Thanh vien 5...]\n";
        pauseScreen();
    }
};

#endif // CONSOLE_UI_H
