#include "StorageService.h"

#include "Book.h"
#include "EBook.h"
#include "FacultyMember.h"
#include "Journal.h"
#include "StudentMember.h"

#include <filesystem>
#include <fstream>
#include <limits>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

const char* const FILE_HEADER = "SMARTLIBRARY";
const char* const FILE_VERSION = "1";

using Row = std::vector<std::string>;

// ---------- Ghi CSV ----------
std::string quote(const std::string& field) {
    if (field.find_first_of(",\"\r\n") == std::string::npos) return field;
    std::string quoted = "\"";
    for (char c : field) {
        if (c == '"') quoted += '"';
        quoted += c;
    }
    return quoted + '"';
}

void writeRow(std::ostream& out, const Row& row) {
    for (size_t i = 0; i < row.size(); ++i)
        out << (i > 0 ? "," : "") << quote(row[i]);
    out << '\n';
}

std::string doubleToText(double value) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out.precision(std::numeric_limits<double>::max_digits10);
    out << value;
    return out.str();
}

// ---------- Doc CSV ----------
// Doc mot ban ghi, ke ca khi truong trong ngoac kep co dau phay hoac xuong dong
bool readRow(std::istream& in, Row& row) {
    row.clear();
    std::string field;
    bool inQuotes = false, hasData = false;
    char c;
    while (in.get(c)) {
        hasData = true;
        if (inQuotes) {
            if (c != '"') field += c;
            else if (in.peek() == '"') field += static_cast<char>(in.get());
            else inQuotes = false;
        } else if (c == '"') {
            inQuotes = true;
        } else if (c == ',') {
            row.push_back(field);
            field.clear();
        } else if (c == '\n') {
            break;
        } else if (c != '\r') {
            field += c;
        }
    }
    if (inQuotes) throw std::runtime_error("thieu dau ngoac kep dong");
    if (hasData) row.push_back(field);
    return hasData;
}

// Chi nhan so khong am, viet day du trong ca truong
template <typename T>
T parseNumber(const std::string& text, const char* field) {
    std::istringstream in(text);
    in.imbue(std::locale::classic());
    T value;
    char extra;
    if (text.empty() || text[0] < '0' || text[0] > '9' || !(in >> value) || in >> extra)
        throw std::runtime_error(std::string(field) + " khong hop le: \"" + text + "\"");
    return value;
}

void requireColumns(const Row& row, size_t count) {
    if (row.size() != count) throw std::runtime_error("sai so cot cua ban ghi " + row[0]);
}

void requireText(const std::string& value, const char* field) {
    if (value.empty()) throw std::runtime_error(std::string(field) + " bi trong");
}

AbstractLibraryResource* findResource(const StorageService::ResourceList& resources, const std::string& id) {
    for (const auto& resource : resources)
        if (resource->getId() == id) return resource.get();
    return nullptr;
}

AbstractMember* findMember(const StorageService::MemberList& members, const std::string& id) {
    for (const auto& member : members)
        if (member->getMemberID() == id) return member.get();
    return nullptr;
}

// ---------- Chuyen doi doi tuong <-> ban ghi ----------
Row resourceToRow(const AbstractLibraryResource& resource) {
    std::string code, fileSize;
    if (const Book* book = dynamic_cast<const Book*>(&resource)) {
        code = book->getISBN();
    } else if (const EBook* ebook = dynamic_cast<const EBook*>(&resource)) {
        code = ebook->getISBN();
        fileSize = doubleToText(ebook->getFileSizeMB());
    } else if (const Journal* journal = dynamic_cast<const Journal*>(&resource)) {
        code = journal->getISSN();
    } else {
        throw std::runtime_error("Loai tai nguyen chua ho tro luu: " + resource.getId());
    }
    return {"RESOURCE", resource.getResourceType(), resource.getId(), resource.getTitle(),
            resource.getAuthor(), std::to_string(resource.getYear()), resource.getGenre(),
            std::to_string(resource.getTotalCopies()), std::to_string(resource.getBorrowCount()),
            code, fileSize};
}

std::unique_ptr<AbstractLibraryResource> rowToResource(const Row& row) {
    const std::string& type = row[1];
    const int year = parseNumber<int>(row[5], "Nam xuat ban");
    const int copies = parseNumber<int>(row[7], "So ban");
    std::unique_ptr<AbstractLibraryResource> resource;
    if (type == "Book")
        resource.reset(new Book(row[2], row[3], row[4], year, row[6], copies, row[9]));
    else if (type == "EBook")
        resource.reset(new EBook(row[2], row[3], row[4], year, row[6], copies, row[9],
                                 parseNumber<double>(row[10], "Dung luong")));
    else if (type == "Journal")
        resource.reset(new Journal(row[2], row[3], row[4], year, row[6], copies, row[9]));
    else
        throw std::runtime_error("loai tai nguyen la: " + type);
    return resource;
}

std::unique_ptr<AbstractMember> rowToMember(const Row& row) {
    requireText(row[2], "Ma doc gia");
    if (row[1] == "Student")
        return std::unique_ptr<AbstractMember>(new StudentMember(row[2], row[3], row[4]));
    if (row[1] == "Faculty")
        return std::unique_ptr<AbstractMember>(new FacultyMember(row[2], row[3], row[4]));
    throw std::runtime_error("loai doc gia la: " + row[1]);
}

} // namespace

StorageService::StorageService(const std::string& filePath) : filePath(filePath) {}

const std::string& StorageService::getFilePath() const { return filePath; }

bool StorageService::fileExists() const {
    std::error_code error;
    return std::filesystem::exists(filePath, error);
}

void StorageService::save(const ResourceList& resources, const MemberList& members,
                          const std::vector<LoanRecord>& loans, const ReservationQueue& reservations,
                          double totalFines) const {
    std::vector<Row> rows;
    rows.push_back({"FINES", doubleToText(totalFines)});
    for (const auto& resource : resources)
        rows.push_back(resourceToRow(*resource));
    for (const auto& member : members) {
        const bool isFaculty = dynamic_cast<const FacultyMember*>(member.get()) != nullptr;
        rows.push_back({"MEMBER", isFaculty ? "Faculty" : "Student", member->getMemberID(),
                        member->getName(), member->getEmail()});
    }
    for (const LoanRecord& loan : loans)
        rows.push_back({"LOAN", loan.getRecordId(), loan.getMemberId(), loan.getResourceId(),
                        loan.getBorrowDate(), loan.getDueDate(),
                        loan.getIsReturned() ? loan.getReturnDate() : "",
                        std::to_string(loan.getExtensionCount())});
    for (const auto& resource : resources)
        for (const std::string& memberId : reservations.getMemberIds(resource->getId()))
            rows.push_back({"RESERVATION", resource->getId(), memberId});

    const std::filesystem::path target(filePath);
    const std::filesystem::path temporary(filePath + ".tmp");
    std::error_code error;
    if (target.has_parent_path())
        std::filesystem::create_directories(target.parent_path(), error);

    std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
    writeRow(out, {FILE_HEADER, FILE_VERSION});
    for (const Row& row : rows)
        writeRow(out, row);
    writeRow(out, {"END", std::to_string(rows.size())}); // de phat hien tep bi cat
    out.close();
    if (!out) {
        std::filesystem::remove(temporary, error);
        throw std::runtime_error("Khong ghi duoc tep " + filePath);
    }

    std::filesystem::rename(temporary, target, error);
    if (error) {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        throw std::runtime_error("Khong thay duoc tep " + filePath);
    }
}

void StorageService::load(ResourceList& resources, MemberList& members,
                          std::vector<LoanRecord>& loans, ReservationQueue& reservations,
                          double& totalFines) const {
    std::ifstream in(filePath, std::ios::binary);
    if (!in) throw std::runtime_error("Khong mo duoc tep " + filePath);

    ResourceList newResources;
    MemberList newMembers;
    std::vector<LoanRecord> newLoans;
    ReservationQueue newReservations;
    double newFines = 0.0;
    std::map<std::string, unsigned long long> borrowCounts; // theo ma tai nguyen
    std::map<std::string, unsigned long long> loanCounts;

    size_t rowNumber = 1;
    try {
        Row row;
        if (!readRow(in, row) || row != Row{FILE_HEADER, FILE_VERSION})
            throw std::runtime_error("khong phai tep du lieu SmartLibrary phien ban " + std::string(FILE_VERSION));

        bool ended = false;
        while (!ended) {
            ++rowNumber;
            if (!readRow(in, row)) throw std::runtime_error("tep bi thieu phan cuoi");

            const std::string& kind = row[0];
            if (kind == "RESOURCE") {
                requireColumns(row, 11);
                if (findResource(newResources, row[2])) throw std::runtime_error("trung ma tai nguyen " + row[2]);
                newResources.push_back(rowToResource(row));
                borrowCounts[row[2]] = parseNumber<unsigned long long>(row[8], "Luot muon");
            } else if (kind == "MEMBER") {
                requireColumns(row, 5);
                if (findMember(newMembers, row[2])) throw std::runtime_error("trung ma doc gia " + row[2]);
                newMembers.push_back(rowToMember(row));
            } else if (kind == "LOAN") {
                if (row.size() == 7) row.push_back("0"); // tep cu chua co cot so lan gia han
                requireColumns(row, 8);
                requireText(row[1], "Ma phieu muon");
                for (const LoanRecord& loan : newLoans)
                    if (loan.getRecordId() == row[1]) throw std::runtime_error("trung ma phieu muon " + row[1]);
                AbstractMember* member = findMember(newMembers, row[2]);
                if (member == nullptr) throw std::runtime_error("khong co doc gia " + row[2]);

                const bool isReturned = !row[6].empty();
                if (!isReturned) {
                    // Phieu da tra co the thuoc tai nguyen da bi xoa; phieu dang muon thi khong
                    AbstractLibraryResource* resource = findResource(newResources, row[3]);
                    if (resource == nullptr) throw std::runtime_error("khong co tai nguyen " + row[3]);
                    if (!resource->getIsAvailable())
                        throw std::runtime_error("so phieu dang muon vuot so ban cua " + row[3]);
                    if (!member->canBorrow())
                        throw std::runtime_error("doc gia " + row[2] + " vuot han muc muon");
                    resource->setIsAvailable(false);
                    member->increaseBorrowed();
                }
                ++loanCounts[row[3]];
                newLoans.push_back(LoanRecord(row[1], row[2], row[3], row[4], row[5], row[6], isReturned,
                                              parseNumber<int>(row[7], "So lan gia han")));
            } else if (kind == "RESERVATION") {
                requireColumns(row, 3);
                AbstractMember* member = findMember(newMembers, row[2]);
                if (findResource(newResources, row[1]) == nullptr || member == nullptr)
                    throw std::runtime_error("dat truoc sai tai nguyen hoac doc gia");
                if (newReservations.isMemberInQueue(row[1], row[2]))
                    throw std::runtime_error("trung dat truoc cua doc gia " + row[2]);
                newReservations.enqueue(row[1], member);
            } else if (kind == "FINES") {
                requireColumns(row, 2);
                newFines = parseNumber<double>(row[1], "Tong phi phat");
            } else if (kind == "END") {
                requireColumns(row, 2);
                if (parseNumber<size_t>(row[1], "So ban ghi") != rowNumber - 2)
                    throw std::runtime_error("so ban ghi khong khop");
                ended = true;
            } else {
                throw std::runtime_error("loai ban ghi la: " + kind);
            }
        }

        for (const auto& resource : newResources) {
            const unsigned long long count = borrowCounts[resource->getId()];
            if (count > loanCounts[resource->getId()])
                throw std::runtime_error("luot muon cua " + resource->getId() + " nhieu hon so phieu");
            for (unsigned long long i = 0; i < count; ++i)
                resource->incrementBorrowCount();
        }
    } catch (const std::exception& e) {
        throw std::runtime_error("Tep " + filePath + " bi loi o ban ghi " + std::to_string(rowNumber)
                                 + ": " + e.what());
    }

    // Moi thu hop le -> moi thay du lieu hien tai
    resources.swap(newResources);
    members.swap(newMembers);
    loans.swap(newLoans);
    std::swap(reservations, newReservations);
    totalFines = newFines;
}
