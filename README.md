# Nhom1C-
Nhom1 môn C++ — Smart Library & Resource Management System (OOP C++, Chủ đề 4)

## Cấu trúc thư mục
```
include/   Header (.h) của các lớp
src/       Mã nguồn (.cpp), main.cpp
data/      Tệp dữ liệu CSV/Text (Persistence)
```

## Biên dịch & chạy
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o SmartLibrary
./SmartLibrary
```

### Dữ liệu mẫu
Chép tệp mẫu rồi chọn menu 5 → 3 để tải (lệnh này ghi đè `data/library.csv` đang có):
```bash
cp data/library_mau.csv data/library.csv
```
Dữ liệu giả định gồm 12 tài nguyên, 9 độc giả, 21 phiếu mượn, 4 lượt đặt trước.

## Trạng thái tích hợp module
| Module | Nhánh | Trạng thái trong ConsoleUI |
| --- | --- | --- |
| TV1 Resource (Book, EBook, Journal) | feature/resource-hierarchy | Đã nối (menu 1, 3, 4) |
| TV2 Member (AbstractMember, Student, Faculty) | feature/member-hierarchy | Đã nối (menu 2) |
| TV3 Borrow/Return (LoanManager, LoanRecord, Fine) | feature/borrow-return-engine | Đã nối (menu 3); `Fine` chưa dùng |
| TV4 Search & Reservation (ReservationQueue) | feature/search-queue-system | Đã nối đặt trước; Search chờ code |
| TV5 Persistence & Analytics | feature/persistence-storage | Lưu/tải đã nối (menu 5, tệp `data/library.csv`); thống kê và top tài nguyên dùng `AnalyticsReport` |

## Quy trình Git
1. Rẽ nhánh `feature/...` từ `main`, commit rõ ràng, push lên nhánh của mình.
2. Tạo Pull Request vào `main`, gán Hà Bảo Ân làm Reviewer.
3. PR phải biên dịch được (0 warning/error) và tuân thủ OOP (không dùng struct, có kế thừa/đa hình, đóng gói).
4. Không push trực tiếp vào `main`.
