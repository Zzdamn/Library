#include "Book.h"

#include <cctype>
#include <iostream>

// ============================================================
// 基类 Book：一册实体馆藏的公共实现
// ============================================================
Book::Book() : price(0.0), available(true) {}

Book::Book(const std::string& n, const std::string& id,
           const std::string& aut, const std::string& pub,
           const std::string& code, double p, bool isAvailable)
    : bookName(n), isbn(id), author(aut), publisher(pub), barcode(code),
      price(p), available(isAvailable)
{
}

Book::~Book() {}

void Book::markAvailable()
{
    available = true;
}

void Book::setBarcode(const std::string& code)
{
    barcode = code;
}

std::string Book::getIsbn() const { return isbn; }
std::string Book::getBookName() const { return bookName; }
std::string Book::getAuthor() const { return author; }
std::string Book::getPublisher() const { return publisher; }
std::string Book::getBarcode() const { return barcode; }
double Book::getPrice() const { return price; }
bool Book::isAvailable() const { return available; }
bool Book::getStatus() const { return available; }

void Book::editInfo(const std::string& newName, const std::string& newAuthor,
                    const std::string& newPub, double newPrice)
{
    bookName = newName;
    author = newAuthor;
    publisher = newPub;
    price = newPrice;
}

// 借出一册：状态从“可借”变为“已借出”
bool Book::borrowOne()
{
    if (!available) {
        return false;
    }
    available = false;
    return true;
}

bool Book::isValidIsbn(const std::string& code)
{
    // 课程项目采用简化规则：4~17 位数字，兼容 1001 这类自编书号和标准 ISBN
    if (code.size() < 4 || code.size() > 17) {
        return false;
    }
    for (char ch : code) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool Book::isValidBarcode(const std::string& code)
{
    if (code.empty() || code.size() > 32) {
        return false;
    }
    for (unsigned char ch : code) {
        if (ch == '|' || std::isspace(ch)) {
            return false;
        }
    }
    return true;
}

void Book::printBaseInfo() const
{
    std::cout << "类型: " << getType() << std::endl;
    std::cout << "书名: " << bookName << std::endl;
    std::cout << "作者: " << author << std::endl;
    std::cout << "ISBN: " << isbn << std::endl;
    std::cout << "条码号: " << barcode << std::endl;
    std::cout << "出版社: " << publisher << std::endl;
    std::cout << "价格: " << price << " 元" << std::endl;
    std::cout << "状态: " << (available ? "可借" : "已借出") << std::endl;
}

// ============================================================
// 派生类 GeneralBook
// ============================================================
GeneralBook::GeneralBook() : pageNum(0) {}

GeneralBook::GeneralBook(const std::string& n, const std::string& id,
                         const std::string& aut, const std::string& pub,
                         const std::string& code, double p, int pg,
                         bool isAvailable)
    : Book(n, id, aut, pub, code, p, isAvailable), pageNum(pg)
{
}

std::string GeneralBook::getType() const
{
    return "普通图书";
}

void GeneralBook::print() const
{
    std::cout << "===== 普通图书 =====" << std::endl;
    printBaseInfo();
    std::cout << "页数: " << pageNum << std::endl;
}

void GeneralBook::returnOne()
{
    markAvailable();
    std::cout << "  >> 普通图书：已检查图书状态，上架到对应区域。" << std::endl;
}

Book* GeneralBook::clone(const std::string& newBarcode) const
{
    GeneralBook* copy = new GeneralBook(*this);
    copy->setBarcode(newBarcode);
    copy->markAvailable();
    return copy;
}

int GeneralBook::getPageNum() const { return pageNum; }

// ============================================================
// 派生类 Magazine
// ============================================================
Magazine::Magazine() {}

Magazine::Magazine(const std::string& n, const std::string& id,
                   const std::string& aut, const std::string& pub,
                   const std::string& code, double p,
                   const std::string& iss, bool isAvailable)
    : Book(n, id, aut, pub, code, p, isAvailable), issue(iss)
{
}

std::string Magazine::getType() const
{
    return "杂志";
}

void Magazine::print() const
{
    std::cout << "===== 杂志 =====" << std::endl;
    printBaseInfo();
    std::cout << "期号: " << issue << std::endl;
}

void Magazine::returnOne()
{
    markAvailable();
    std::cout << "  >> 杂志：已归还到期刊阅览区，按期号整理。" << std::endl;
}

Book* Magazine::clone(const std::string& newBarcode) const
{
    Magazine* copy = new Magazine(*this);
    copy->setBarcode(newBarcode);
    copy->markAvailable();
    return copy;
}

std::string Magazine::getIssue() const { return issue; }

// ============================================================
// 派生类 EBook
// ============================================================
EBook::EBook() : fileSize(0.0) {}

EBook::EBook(const std::string& n, const std::string& id,
             const std::string& aut, const std::string& pub,
             const std::string& code, double p,
             double fs, const std::string& fmt, bool isAvailable)
    : Book(n, id, aut, pub, code, p, isAvailable), fileSize(fs), format(fmt)
{
}

std::string EBook::getType() const
{
    return "电子书";
}

void EBook::print() const
{
    std::cout << "===== 电子书 =====" << std::endl;
    printBaseInfo();
    std::cout << "文件大小: " << fileSize << " MB" << std::endl;
    std::cout << "文件格式: " << format << std::endl;
}

void EBook::returnOne()
{
    markAvailable();
    std::cout << "  >> 电子资源：已收回访问权限，可立即再次借阅。" << std::endl;
}

Book* EBook::clone(const std::string& newBarcode) const
{
    EBook* copy = new EBook(*this);
    copy->setBarcode(newBarcode);
    copy->markAvailable();
    return copy;
}

double EBook::getFileSize() const { return fileSize; }
std::string EBook::getFormat() const { return format; }
