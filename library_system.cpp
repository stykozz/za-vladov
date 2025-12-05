#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

class Author {
private:
    std::string authorName;
    int authorBirthYear;
public:
    Author(const std::string& name = "Unknown", int birthYear = 1900)
        : authorName(name) {
        setBirthYear(birthYear);
    }
    const std::string& getName() const { return authorName; }
    int getBirthYear() const { return authorBirthYear; }
    void setBirthYear(int y) {
        if (y < 1850 || y > 2025)
            throw std::invalid_argument("Invalid birth year");
        authorBirthYear = y;
    }
    std::string to_string() const {
        return "Author: " + authorName + " (" + std::to_string(authorBirthYear) + ")";
    }
};

class Book {
private:
    std::string bookTitle;
    Author bookAuthor;
    int publishYear;
    double bookPrice;
    std::string bookISBN;
public:
    static int totalBooks;
    Book()
        : bookTitle("Untitled"), bookAuthor(), publishYear(2000), bookPrice(0.0), bookISBN("0000") {
        totalBooks++;
    }
    Book(const std::string& title, const Author& author,
         int year, double price, const std::string& isbn)
        : bookTitle(title), bookAuthor(author), publishYear(year), bookPrice(price), bookISBN(isbn) {
        setYear(year);
        setPrice(price);
        totalBooks++;
    }
    Book(const Book&) = default;
    Book(Book&&) noexcept = default;
    Book& operator=(const Book&) = default;
    Book& operator=(Book&&) noexcept = default;
    ~Book() = default;
    const std::string& getTitle() const { return bookTitle; }
    const Author& getAuthor() const { return bookAuthor; }
    int getYear() const { return publishYear; }
    double getPrice() const { return bookPrice; }
    const std::string& getISBN() const { return bookISBN; }
    void setYear(int y) {
        if (y < 1500 || y > 2025) throw std::invalid_argument("Invalid year");
        publishYear = y;
    }
    void setPrice(double p) {
        if (p < 0) throw std::invalid_argument("Price cannot be negative");
        bookPrice = p;
    }
    std::string to_string() const {
        return bookTitle + " (" + bookISBN + ")";
    }
    static int getTotalBooks() { return totalBooks; }
};

int Book::totalBooks = 0;

class Member {
private:
    std::string memberName;
    std::string memberCode;
    int joinYear;
public:
    Member(const std::string& name = "Unknown",
           const std::string& id = "none",
           int yearJoined = 2000)
        : memberName(name), memberCode(id), joinYear(yearJoined) {
        if (id.empty()) throw std::invalid_argument("memberId cannot be empty");
    }
    const std::string& getName() const { return memberName; }
    const std::string& getId() const { return memberCode; }
    std::string to_string() const {
        return "Member: " + memberName + " (" + memberCode + ")";
    }
};

class Loan {
private:
    std::string loanISBN;
    std::string loanMemberId;
    std::string loanStartDate;
    std::string loanDueDate;
    bool loanReturned;
public:
    Loan(const std::string& isbn, const std::string& memberId,
         const std::string& start, const std::string& due)
        : loanISBN(isbn), loanMemberId(memberId), loanStartDate(start), loanDueDate(due), loanReturned(false) {
        if (due < start)
            throw std::invalid_argument("dueDate cannot be earlier than startDate");
    }
    void markReturned() { loanReturned = true; }
    bool isReturned() const { return loanReturned; }
    bool isOverdue(const std::string& today) const {
        return (!loanReturned && today > loanDueDate);
    }
    const std::string& getISBN() const { return loanISBN; }
    const std::string& getMemberId() const { return loanMemberId; }
    std::string to_string() const {
        return loanISBN + " loaned to " + loanMemberId + (loanReturned ? " [Returned]" : " [Active]");
    }
};

class Library {
private:
    std::vector<Book> libraryBooks;
    std::vector<Member> libraryMembers;
    std::vector<Loan> libraryLoans;
public:
    void addBook(const Book& b) { libraryBooks.push_back(b); }
    void addMember(const Member& m) { libraryMembers.push_back(m); }
    bool hasBook(const std::string& isbn) const {
        for (const auto& b : libraryBooks)
            if (b.getISBN() == isbn) return true;
        return false;
    }
    bool isBookAvailable(const std::string& isbn) const {
        for (const auto& l : libraryLoans)
            if (l.getISBN() == isbn && !l.isReturned()) return false;
        return true;
    }
    bool loanBook(const std::string& isbn, const std::string& memberId,
                  const std::string& start, const std::string& due) {
        if (!hasBook(isbn) || !isBookAvailable(isbn))
            return false;
        libraryLoans.emplace_back(isbn, memberId, start, due);
        return true;
    }
    bool returnBook(const std::string& isbn, const std::string& memberId) {
        for (auto& l : libraryLoans)
            if (l.getISBN() == isbn && l.getMemberId() == memberId && !l.isReturned()) {
                l.markReturned();
                return true;
            }
        return false;
    }
    std::vector<Book> findByAuthor(const std::string& name) const {
        std::vector<Book> result;
        for (const auto& b : libraryBooks)
            if (b.getAuthor().getName() == name)
                result.push_back(b);
        return result;
    }
    std::string to_string() const {
        int active = 0;
        for (const auto& l : libraryLoans) if (!l.isReturned()) active++;
        return "Library: " + std::to_string(libraryBooks.size()) + " books, " +
               std::to_string(libraryMembers.size()) + " members, " +
               std::to_string(active) + " active loans";
    }
    void printLoans() const {
        for (const auto& l : libraryLoans)
            std::cout << l.to_string() << "\n";
    }
};

int main() {
    Library lib;
    Author rowling("J. K. Rowling", 1965);
    Author tolkien("J. R. R. Tolkien", 1892);
    Book hp1("Harry Potter and the Philosopher's Stone", rowling, 1997, 20.0, "HP001");
    Book hp2("Harry Potter and the Chamber of Secrets", rowling, 1998, 22.0, "HP002");
    Book lotr("The Lord of the Rings", tolkien, 1954, 30.0, "LOTR001");
    lib.addBook(hp1);
    lib.addBook(hp2);
    lib.addBook(lotr);
    Member m1("Ivan Ivanov", "M001", 2020);
    Member m2("Maria Petrova", "M002", 2021);
    lib.addMember(m1);
    lib.addMember(m2);
    std::cout << lib.to_string() << "\n\n";
    lib.loanBook("HP001", "M001", "2025-12-01", "2025-12-15");
    lib.loanBook("LOTR001", "M002", "2025-12-02", "2025-12-20");
    std::cout << "After loans:\n" << lib.to_string() << "\n";
    lib.printLoans();
    std::cout << "\n";
    if (!lib.loanBook("HP001", "M002", "2025-12-05", "2025-12-20"))
        std::cout << "Book HP001 is already loaned. Cannot loan to M002.\n\n";
    lib.returnBook("HP001", "M001");
    std::cout << "After returning HP001:\n" << lib.to_string() << "\n";
    lib.printLoans();
    std::cout << "\n";
    std::vector<Book> rowlingBooks = lib.findByAuthor("J. K. Rowling");
    std::cout << "Books by J. K. Rowling:\n";
    for (const auto& b : rowlingBooks)
        std::cout << "- " << b.to_string() << "\n";
    return 0;
}
