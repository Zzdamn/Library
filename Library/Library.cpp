#include "Library.h"

#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#include "Student.h"

// 文件内辅助函数：把字符串转成 int / double，
// 转换失败时返回 0，避免坏数据导致程序崩溃
static int toInt(const std::string& text)
{
    std::istringstream iss(text);
    int value = 0;
    iss >> value;
    return value;
}

static double toDouble(const std::string& text)
{
    std::istringstream iss(text);
    double value = 0.0;
    iss >> value;
    return value;
}

Library::Library() {}

Library::~Library()
{
    // Library 组合了所有 Book 对象，负责统一释放，避免内存泄漏
    for (Book* res : resourceList) {
        delete res;
    }
    resourceList.clear();
}

void Library::addResource(Book* res)
{
    if (res == nullptr) {
        return;
    }

    // 图书信息合法性校验
    if (!Book::isValidIsbn(res->getIsbn())) {
        std::cout << "添加失败：ISBN 必须是 4~17 位数字。" << std::endl;
        delete res;
        return;
    }
    if (res->getBookName().empty() || res->getAuthor().empty() ||
        res->getPublisher().empty() || res->getBarcode().empty()) {
        std::cout << "添加失败：书名、作者、出版社、条码号不能为空。" << std::endl;
        delete res;
        return;
    }
    if (res->getTotalCount() <= 0 || res->getPrice() < 0) {
        std::cout << "添加失败：数量必须大于 0，价格不能为负数。" << std::endl;
        delete res;
        return;
    }

    // ISBN 是唯一标识，重复添加会让查询和借还产生歧义
    if (findResource(res->getIsbn()) != nullptr) {
        std::cout << "添加失败：该 ISBN 已存在。" << std::endl;
        delete res;  // 指针所有权已经交给 Library，失败时由 Library 释放
        return;
    }
    resourceList.push_back(res);
    std::cout << "资源添加成功。" << std::endl;
}

Book* Library::findResource(const std::string& isbn) const
{
    for (Book* res : resourceList) {
        if (res->getIsbn() == isbn) {
            return res;
        }
    }
    return nullptr;
}

bool Library::addResourceCount(const std::string& isbn, int num)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源！" << std::endl;
        return false;
    }
    if (num <= 0) {
        std::cout << "增加失败：数量必须大于 0。" << std::endl;
        return false;
    }
    res->addCount(num);
    std::cout << "数量增加成功，可借数量已更新。" << std::endl;
    return true;
}

void Library::showResource(const std::string& isbn) const
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源！" << std::endl;
        return;
    }
    res->print();  // 多态调用：根据实际对象类型打印不同信息
}

void Library::showAllResources() const
{
    std::cout << "\n===== 全部馆藏 =====" << std::endl;
    if (resourceList.empty()) {
        std::cout << "馆藏为空。" << std::endl;
        return;
    }
    for (Book* res : resourceList) {
        res->print();  // 基类指针调用纯虚函数 print()，体现多态
        std::cout << "-------------------------" << std::endl;
    }
}

bool Library::reduceResourceCount(const std::string& isbn, int num)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源！" << std::endl;
        return false;
    }
    if (res->reduceCount(num)) {
        std::cout << "数量减少成功。" << std::endl;
        return true;
    }
    std::cout << "减少失败：可借数量不足。" << std::endl;
    return false;
}

bool Library::editResource(const std::string& isbn, const std::string& newName,
                           const std::string& newAuthor,
                           const std::string& newPub, double newPrice)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该图书。" << std::endl;
        return false;
    }
    if (newName.empty() || newAuthor.empty() || newPub.empty()) {
        std::cout << "修改失败：书名、作者、出版社不能为空。" << std::endl;
        return false;
    }
    if (newPrice < 0) {
        std::cout << "修改失败：价格不能为负数。" << std::endl;
        return false;
    }
    res->editInfo(newName, newAuthor, newPub, newPrice);
    std::cout << "图书信息修改成功。" << std::endl;
    return true;
}

bool Library::deleteResource(const std::string& isbn)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源，删除失败。" << std::endl;
        return false;
    }
    // 还有副本被借出时不能删除，否则借阅记录会指向不存在的图书
    if (res->getAvailableCount() < res->getTotalCount()) {
        std::cout << "删除失败：有副本正在借出中。" << std::endl;
        return false;
    }
    for (auto it = resourceList.begin(); it != resourceList.end(); ++it) {
        if (*it == res) {
            delete res;
            resourceList.erase(it);
            std::cout << "资源删除成功。" << std::endl;
            return true;
        }
    }
    return false;
}

// ============================================================
// 扩展功能：按书名/作者模糊查询
// ============================================================
void Library::searchResources(const std::string& keyword) const
{
    if (keyword.empty()) {
        std::cout << "查询关键词不能为空。" << std::endl;
        return;
    }

    std::cout << "\n===== 查询结果 =====" << std::endl;
    int foundCount = 0;
    for (Book* res : resourceList) {
        if (res->getBookName().find(keyword) != std::string::npos ||
            res->getAuthor().find(keyword) != std::string::npos) {
            res->print();
            std::cout << "-------------------------" << std::endl;
            ++foundCount;
        }
    }

    if (foundCount == 0) {
        std::cout << "未找到匹配的图书。" << std::endl;
    }
    else {
        std::cout << "共找到 " << foundCount << " 本匹配图书。" << std::endl;
    }
}

// ============================================================
// 扩展功能：馆藏统计
// ============================================================
void Library::showStatistics() const
{
    int generalTitles = 0, magazineTitles = 0, ebookTitles = 0;
    int generalTotal = 0, magazineTotal = 0, ebookTotal = 0;
    int generalAvailable = 0, magazineAvailable = 0, ebookAvailable = 0;

    for (Book* res : resourceList) {
        std::string type = res->getType();
        if (type == "普通图书") {
            ++generalTitles;
            generalTotal += res->getTotalCount();
            generalAvailable += res->getAvailableCount();
        }
        else if (type == "杂志") {
            ++magazineTitles;
            magazineTotal += res->getTotalCount();
            magazineAvailable += res->getAvailableCount();
        }
        else if (type == "电子书") {
            ++ebookTitles;
            ebookTotal += res->getTotalCount();
            ebookAvailable += res->getAvailableCount();
        }
    }

    int totalTitles = generalTitles + magazineTitles + ebookTitles;
    int totalCopies = generalTotal + magazineTotal + ebookTotal;
    int totalAvailable = generalAvailable + magazineAvailable + ebookAvailable;

    std::cout << "\n===== 馆藏统计 =====" << std::endl;
    std::cout << "普通图书: " << generalTitles << " 种，总藏 "
              << generalTotal << " 本，可借 " << generalAvailable << " 本" << std::endl;
    std::cout << "杂志: " << magazineTitles << " 种，总藏 "
              << magazineTotal << " 本，可借 " << magazineAvailable << " 本" << std::endl;
    std::cout << "电子书: " << ebookTitles << " 种，总藏 "
              << ebookTotal << " 本，可借 " << ebookAvailable << " 本" << std::endl;
    std::cout << "合计: " << totalTitles << " 种，总藏 "
              << totalCopies << " 本，可借 " << totalAvailable
              << " 本，借出 " << (totalCopies - totalAvailable) << " 本" << std::endl;
}

// ============================================================
// 借书业务：查找、余量校验、借阅上限校验、更新数量、记录借阅
// ============================================================
bool Library::borrowResource(const std::string& isbn, Student& user)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源！" << std::endl;
        return false;
    }

    // 学生通道 / 教师通道的提示文字不同
    const std::string channel = user.getChannelName();

    if (!res->getStatus()) {
        std::cout << "[" << channel
                  << "] 借阅失败：该资源暂无可借副本。" << std::endl;
        return false;
    }
    if (!user.canBorrowMore()) {
        std::cout << "[" << channel
                  << "] 借阅失败：已达到最大借阅数量！" << std::endl;
        return false;
    }

    // borrowOne() 不是虚函数，三种资源共用基类实现
    if (!res->borrowOne()) {
        std::cout << "[" << channel
                  << "] 借阅失败：该资源暂无可借副本。" << std::endl;
        return false;
    }

    std::time_t now = std::time(nullptr);
    std::time_t dueTime = now
        + static_cast<std::time_t>(user.getLoanDays()) * 24 * 60 * 60;
    user.addBorrowRecord(res, user.getLoanDays(), now);

    std::cout << "[" << channel << "] 借阅成功！书名: "
              << res->getBookName() << std::endl;
    std::cout << "  借阅日期: " << formatDate(now)
              << "，应还日期: " << formatDate(dueTime) << std::endl;
    return true;
}

// ============================================================
// 还书业务：校验是否借过、恢复数量、计算逾期和罚款
// ============================================================
bool Library::returnResource(const std::string& isbn, Student& user)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源！" << std::endl;
        return false;
    }

    const std::string channel = user.getChannelName();
    BorrowRecord record;
    if (!user.findBorrowRecord(isbn, record)) {
        std::cout << "[" << channel
                  << "] 归还失败：你没有借阅该资源。" << std::endl;
        return false;
    }

    std::time_t now = std::time(nullptr);
    int overdueDays = calculateOverdueDays(record.dueTime, now);
    double fine = calculateFine(record.dueTime, now, FINE_PER_DAY);

    // returnOne() 是纯虚函数：普通图书、杂志、电子书必须各自实现归还流程
    res->returnOne();
    user.removeBorrowRecord(isbn, record);

    std::cout << "[" << channel << "] 归还成功！书名: "
              << res->getBookName() << std::endl;
    std::cout << "  归还日期: " << formatDate(now);
    if (overdueDays > 0) {
        std::cout << "，逾期 " << overdueDays << " 天，罚款 "
                  << fine << " 元。" << std::endl;
    }
    else {
        std::cout << "，未逾期，无罚款。" << std::endl;
    }
    return true;
}

// ============================================================
// 扩展功能：续借（未逾期且每本书只能续借一次）
// ============================================================
bool Library::renewResource(const std::string& isbn, Student& user)
{
    Book* res = findResource(isbn);
    if (res == nullptr) {
        std::cout << "未找到该资源！" << std::endl;
        return false;
    }

    const std::string channel = user.getChannelName();
    BorrowRecord record;
    if (!user.findBorrowRecord(isbn, record)) {
        std::cout << "[" << channel
                  << "] 续借失败：你没有借阅该资源。" << std::endl;
        return false;
    }

    std::time_t now = std::time(nullptr);
    if (calculateOverdueDays(record.dueTime, now) > 0) {
        std::cout << "[" << channel
                  << "] 续借失败：该图书已逾期，请先归还并缴纳罚款。"
                  << std::endl;
        return false;
    }
    if (record.renewCount >= 1) {
        std::cout << "[" << channel
                  << "] 续借失败：每本图书只能续借一次。" << std::endl;
        return false;
    }

    if (!user.renewBorrowRecord(isbn, user.getLoanDays())) {
        std::cout << "[" << channel << "] 续借失败。" << std::endl;
        return false;
    }

    std::time_t newDueTime = record.dueTime
        + static_cast<std::time_t>(user.getLoanDays()) * 24 * 60 * 60;
    std::cout << "[" << channel << "] 续借成功！书名: "
              << res->getBookName() << std::endl;
    std::cout << "  新应还日期: " << formatDate(newDueTime)
              << "，本次借阅已续借 1 次。" << std::endl;
    return true;
}

// ============================================================
// 文件持久化
// 每行格式：
// 类型|ISBN|条码号|书名|作者|出版社|价格|总数|可借数|类型专属字段
// 使用 '|' 分隔，书名、作者、出版社、期号里可以包含空格
// ============================================================
void Library::saveToFile(const std::string& filename) const
{
    std::cout << "正在保存图书数据到文件: " << filename << std::endl;
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "保存失败：无法打开文件。" << std::endl;
        return;
    }

    for (Book* res : resourceList) {
        std::string type = res->getType();
        int typeId = 1;
        if (type == "杂志") {
            typeId = 2;
        }
        else if (type == "电子书") {
            typeId = 3;
        }

        outFile << typeId << "|"
                << res->getIsbn() << "|"
                << res->getBarcode() << "|"
                << res->getBookName() << "|"
                << res->getAuthor() << "|"
                << res->getPublisher() << "|"
                << res->getPrice() << "|"
                << res->getTotalCount() << "|"
                << res->getAvailableCount() << "|";

        if (typeId == 1) {
            GeneralBook* gb = dynamic_cast<GeneralBook*>(res);
            if (gb != nullptr) {
                outFile << gb->getPageNum();
            }
        }
        else if (typeId == 2) {
            Magazine* mg = dynamic_cast<Magazine*>(res);
            if (mg != nullptr) {
                outFile << mg->getIssue();
            }
        }
        else if (typeId == 3) {
            EBook* eb = dynamic_cast<EBook*>(res);
            if (eb != nullptr) {
                outFile << eb->getFileSize() << "|" << eb->getFormat();
            }
        }
        outFile << std::endl;
    }

    outFile.close();
    std::cout << "图书数据保存成功。" << std::endl;
}

bool Library::loadFromFile(const std::string& filename)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cout << "提示：未找到图书数据文件，将加载默认样例数据。" << std::endl;
        return false;
    }

    // 加载前先清空旧数据，防止重复
    for (Book* res : resourceList) {
        delete res;
    }
    resourceList.clear();

    std::string line;
    int loadedCount = 0;

    while (std::getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();  // 兼容 Windows 换行
        }
        // 去掉 UTF-8 BOM，避免第一行的类型字段解析失败
        if (line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        if (line.empty()) {
            continue;
        }

        // 按 '|' 拆分一行数据
        std::vector<std::string> fields;
        std::string field;
        std::istringstream lineStream(line);
        while (std::getline(lineStream, field, '|')) {
            fields.push_back(field);
        }

        // 新格式至少要有 9 个公共字段
        if (fields.size() < 9) {
            continue;
        }

        int typeId = toInt(fields[0]);
        std::string isbn = fields[1];
        std::string barcode = fields[2];
        std::string name = fields[3];
        std::string author = fields[4];
        std::string pub = fields[5];
        double price = toDouble(fields[6]);
        int total = toInt(fields[7]);
        int available = toInt(fields[8]);

        if (!Book::isValidIsbn(isbn) || total <= 0 || name.empty()) {
            continue;
        }
        if (available < 0) {
            available = 0;
        }
        if (available > total) {
            available = total;
        }

        Book* newBook = nullptr;

        if (typeId == 1 && fields.size() >= 10) {
            newBook = new GeneralBook(name, isbn, author, pub, barcode,
                                      price, total, toInt(fields[9]));
        }
        else if (typeId == 2 && fields.size() >= 10) {
            newBook = new Magazine(name, isbn, author, pub, barcode,
                                   price, total, fields[9]);
        }
        else if (typeId == 3 && fields.size() >= 11) {
            newBook = new EBook(name, isbn, author, pub, barcode,
                                price, total, toDouble(fields[9]), fields[10]);
        }

        if (newBook != nullptr) {
            // 构造函数默认全部可借，这里把“已借出”的副本补扣掉
            for (int i = available; i < total; ++i) {
                newBook->borrowOne();
            }
            resourceList.push_back(newBook);
            ++loadedCount;
        }
    }

    inFile.close();

    if (loadedCount == 0) {
        std::cout << "加载失败：没有有效记录，将加载默认样例数据。" << std::endl;
        return false;
    }
    std::cout << "图书数据加载成功。" << std::endl;
    return true;
}

void Library::loadDefaultData()
{
    if (!resourceList.empty()) {
        return;
    }

    // 默认样例馆藏：
    // 类型、ISBN、条码号、书名、作者、出版社、价格、总数、专属字段1、专属字段2
    struct DefaultBook {
        int type;
        const char* isbn;
        const char* barcode;
        const char* name;
        const char* author;
        const char* publisher;
        double price;
        int total;
        const char* extra1;
        const char* extra2;
    };

    static const DefaultBook defaultBooks[] = {
        {1, "1001", "BC1001", "C++ Programming Basics", "Bjarne Stroustrup", "PT Press", 49.5, 5, "514", ""},
        {1, "1002", "BC1002", "Data Structures and Algorithms", "Mark Allen Weiss", "Higher Education Press", 45.0, 4, "420", ""},
        {1, "1003", "BC1003", "Operating System Concepts", "Abraham Silberschatz", "Machinery Industry Press", 68.0, 3, "560", ""},
        {1, "1004", "BC1004", "Computer Networks", "Andrew Tanenbaum", "Posts and Telecom Press", 55.0, 4, "480", ""},
        {1, "1005", "BC1005", "Database System Concepts", "Abraham Silberschatz", "McGraw-Hill", 72.0, 3, "610", ""},
        {1, "1006", "BC1006", "Software Engineering", "Ian Sommerville", "Tsinghua University Press", 39.8, 2, "380", ""},
        {2, "2001", "BC2001", "Computer Journal", "CS Society", "CS Society", 30.0, 3, "2024 Issue 10", ""},
        {2, "2002", "BC2002", "Software Engineer Monthly", "Software Press", "Software Press", 25.0, 2, "2024 Issue 9", ""},
        {2, "2003", "BC2003", "AI Frontier", "AI Society", "AI Society", 35.0, 2, "2024 Issue 8", ""},
        {2, "2004", "BC2004", "Network Security Weekly", "Security Press", "Security Press", 18.0, 4, "2024 Issue 12", ""},
        {3, "3001", "BC3001", "Data Structures (eBook)", "Mark Allen Weiss", "Higher Education Press", 20.0, 10, "15.6", "PDF"},
        {3, "3002", "BC3002", "Python Programming (eBook)", "Eric Matthes", "People's Posts Press", 25.0, 8, "12.3", "EPUB"},
        {3, "3003", "BC3003", "Machine Learning Basics (eBook)", "Tom Mitchell", "Springer", 30.0, 6, "22.0", "PDF"},
        {3, "3004", "BC3004", "Linux Command Reference (eBook)", "Daniel Barrett", "O'Reilly", 18.0, 7, "8.5", "EPUB"},
        {3, "3005", "BC3005", "Algorithm Design (eBook)", "Jon Kleinberg", "Pearson", 28.0, 5, "18.2", "PDF"}
    };

    for (const DefaultBook& record : defaultBooks) {
        if (record.type == 1) {
            resourceList.push_back(new GeneralBook(
                record.name, record.isbn, record.author, record.publisher,
                record.barcode, record.price, record.total,
                toInt(record.extra1)));
        }
        else if (record.type == 2) {
            resourceList.push_back(new Magazine(
                record.name, record.isbn, record.author, record.publisher,
                record.barcode, record.price, record.total, record.extra1));
        }
        else if (record.type == 3) {
            resourceList.push_back(new EBook(
                record.name, record.isbn, record.author, record.publisher,
                record.barcode, record.price, record.total,
                toDouble(record.extra1), record.extra2));
        }
    }

    std::cout << "默认样例数据加载完成。" << std::endl;
}
