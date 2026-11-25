#include "Book.h"

#include <iostream>

// ============================================================
// 基类 Book 的实现
// ============================================================
Book::Book() : price(0.0), totalCount(0), availableCount(0) {}

Book::Book(const std::string& n, const std::string& id,
           const std::string& aut, const std::string& pub,
           const std::string& code, double p, int total)
    : bookName(n), isbn(id), author(aut), publisher(pub), barcode(code),
      price(p), totalCount(total), availableCount(total)
{
}

Book::~Book() {}

std::string Book::getIsbn() const { return isbn; }
std::string Book::getBookName() const { return bookName; }
std::string Book::getAuthor() const { return author; }
std::string Book::getPublisher() const { return publisher; }
std::string Book::getBarcode() const { return barcode; }
double Book::getPrice() const { return price; }
int Book::getTotalCount() const { return totalCount; }
int Book::getAvailableCount() const { return availableCount; }
bool Book::getStatus() const { return availableCount > 0; }

void Book::editInfo(const std::string& newName, const std::string& newAuthor,
                    const std::string& newPub, double newPrice)
{
    bookName = newName;
    author = newAuthor;
    publisher = newPub;
    price = newPrice;
}

void Book::addCount(int num)
{
    totalCount += num;
    availableCount += num;
}

bool Book::reduceCount(int num)
{
    // 只允许减少“当前可借”的副本，避免把已借出的书减掉
    if (num < 0 || num > availableCount) {
        return false;
    }
    totalCount -= num;
    availableCount -= num;
    return true;
}

// 借阅：不是虚函数，三种资源共用这一份实现
bool Book::borrowOne()
{
    if (availableCount <= 0) {
        return false;
    }
    --availableCount;
    return true;
}

// 归还时的公共计数：三种资源都一样，子类 returnOne() 先调用它，
// 再执行各自的差异化处理。
void Book::restoreAvailableCount()
{
    if (availableCount < totalCount) {
        ++availableCount;
    }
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

void Book::printBaseInfo() const
{
    std::cout << "类型: " << getType() << std::endl;
    std::cout << "书名: " << bookName << std::endl;
    std::cout << "作者: " << author << std::endl;
    std::cout << "ISBN: " << isbn << std::endl;
    std::cout << "条码号: " << barcode << std::endl;
    std::cout << "出版社: " << publisher << std::endl;
    std::cout << "价格: " << price << " 元" << std::endl;
    std::cout << "馆藏总数: " << totalCount
              << "，可借数量: " << availableCount << std::endl;
    std::cout << "可借状态: " << (availableCount > 0 ? "可借" : "不可借") << std::endl;
}

// ============================================================
// 派生类 GeneralBook 的实现
// ============================================================
GeneralBook::GeneralBook() : pageNum(0) {}

GeneralBook::GeneralBook(const std::string& n, const std::string& id,
                         const std::string& aut, const std::string& pub,
                         const std::string& code, double p, int total, int pg)
    : Book(n, id, aut, pub, code, p, total), pageNum(pg)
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

// 普通图书归还：先恢复可借数量，再模拟检查并上架
void GeneralBook::returnOne()
{
    restoreAvailableCount();
    std::cout << "  >> 普通图书：已检查图书状态，上架到对应区域。" << std::endl;
}

int GeneralBook::getPageNum() const { return pageNum; }

// ============================================================
// 派生类 Magazine 的实现
// ============================================================
Magazine::Magazine() {}

Magazine::Magazine(const std::string& n, const std::string& id,
                   const std::string& aut, const std::string& pub,
                   const std::string& code, double p, int total,
                   const std::string& iss)
    : Book(n, id, aut, pub, code, p, total), issue(iss)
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

// 杂志归还：恢复可借数量，并归入期刊区
void Magazine::returnOne()
{
    restoreAvailableCount();
    std::cout << "  >> 杂志：已归还到期刊阅览区，按期号整理。" << std::endl;
}

std::string Magazine::getIssue() const { return issue; }

// ============================================================
// 派生类 EBook 的实现
// ============================================================
EBook::EBook() : fileSize(0.0) {}

EBook::EBook(const std::string& n, const std::string& id,
             const std::string& aut, const std::string& pub,
             const std::string& code, double p, int total,
             double fs, const std::string& fmt)
    : Book(n, id, aut, pub, code, p, total), fileSize(fs), format(fmt)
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

// 电子书归还：恢复可借数量，但不需要上架，只收回访问权限
void EBook::returnOne()
{
    restoreAvailableCount();
    std::cout << "  >> 电子资源：已收回访问权限，可立即再次借阅。" << std::endl;
}

double EBook::getFileSize() const { return fileSize; }
std::string EBook::getFormat() const { return format; }
