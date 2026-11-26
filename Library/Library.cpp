#include "Library.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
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

// 由基准条码生成副本条码，例如 BC1001-01 -> BC1001-06。
// 如果基准条码没有数字后缀，就直接在末尾追加。
static std::string makeCopyBarcode(const std::string& base, int seq)
{
    std::string prefix = base;
    std::size_t dash = base.find_last_of('-');
    if (dash != std::string::npos && dash + 1 < base.size()) {
        bool suffixIsDigits = true;
        for (std::size_t i = dash + 1; i < base.size(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(base[i]))) {
                suffixIsDigits = false;
                break;
            }
        }
        if (suffixIsDigits) {
            prefix = base.substr(0, dash);
        }
    }

    std::ostringstream oss;
    oss << prefix << '-' << std::setw(2) << std::setfill('0') << seq;
    return oss.str();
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

    if (!Book::isValidIsbn(res->getIsbn())) {
        std::cout << "添加失败：ISBN 必须是 4~17 位数字。" << std::endl;
        delete res;
        return;
    }
    if (!Book::isValidBarcode(res->getBarcode())) {
        std::cout << "添加失败：条码号不能为空、不能含空格或 '|'，长度不超过 32。"
                  << std::endl;
        delete res;
        return;
    }
    if (res->getBookName().empty() || res->getAuthor().empty() ||
        res->getPublisher().empty()) {
        std::cout << "添加失败：书名、作者、出版社不能为空。" << std::endl;
        delete res;
        return;
    }
    if (res->getPrice() < 0) {
        std::cout << "添加失败：价格不能为负数。" << std::endl;
        delete res;
        return;
    }

    // 子类专有字段校验：页数/期号/文件大小/格式
    if (GeneralBook* gb = dynamic_cast<GeneralBook*>(res)) {
        if (gb->getPageNum() <= 0) {
            std::cout << "添加失败：普通图书的页数必须大于 0。" << std::endl;
            delete res;
            return;
        }
    }
    else if (Magazine* mg = dynamic_cast<Magazine*>(res)) {
        if (mg->getIssue().empty()) {
            std::cout << "添加失败：杂志的期号不能为空。" << std::endl;
            delete res;
            return;
        }
    }
    else if (EBook* eb = dynamic_cast<EBook*>(res)) {
        if (eb->getFileSize() <= 0 || eb->getFormat().empty()) {
            std::cout << "添加失败：电子书的文件大小必须大于 0，格式不能为空。"
                      << std::endl;
            delete res;
            return;
        }
    }

    // barcode 是一册书的唯一标识；同一 ISBN/书名允许重复
    if (findByBarcode(res->getBarcode()) != nullptr) {
        std::cout << "添加失败：条码号 " << res->getBarcode()
                  << " 已存在。" << std::endl;
        delete res;
        return;
    }

    resourceList.push_back(res);
    std::cout << "资源添加成功：条码 " << res->getBarcode()
              << "，当前馆藏 " << resourceList.size() << " 册。" << std::endl;
}

bool Library::addCopiesByIsbn(const std::string& isbn, int num)
{
    if (num <= 0) {
        std::cout << "增加失败：数量必须大于 0。" << std::endl;
        return false;
    }

    Book* base = findFirstByIsbn(isbn);
    if (base == nullptr) {
        std::cout << "未找到 ISBN 为 " << isbn << " 的资源。" << std::endl;
        return false;
    }

    int seq = 1;
    int added = 0;
    for (int i = 0; i < num; ++i) {
        std::string newBarcode;
        do {
            newBarcode = makeCopyBarcode(base->getBarcode(), seq++);
        } while (findByBarcode(newBarcode) != nullptr);

        Book* copy = base->clone(newBarcode);
        if (copy == nullptr) {
            std::cout << "增加失败：复制资源时出错。" << std::endl;
            break;
        }
        resourceList.push_back(copy);
        ++added;
        std::cout << "  新增副本：" << newBarcode << std::endl;
    }

    if (added > 0) {
        std::cout << "数量增加成功：ISBN " << isbn << " 新增 " << added
                  << " 册，当前馆藏 " << resourceList.size() << " 册。"
                  << std::endl;
        return true;
    }
    return false;
}

Book* Library::findByBarcode(const std::string& barcode) const
{
    for (Book* res : resourceList) {
        if (res->getBarcode() == barcode) {
            return res;
        }
    }
    return nullptr;
}

Book* Library::findFirstByIsbn(const std::string& isbn) const
{
    for (Book* res : resourceList) {
        if (res->getIsbn() == isbn) {
            return res;
        }
    }
    return nullptr;
}

std::vector<Book*> Library::findAllByIsbn(const std::string& isbn) const
{
    std::vector<Book*> result;
    for (Book* res : resourceList) {
        if (res->getIsbn() == isbn) {
            result.push_back(res);
        }
    }
    return result;
}

void Library::showResource(const std::string& barcode) const
{
    Book* res = findByBarcode(barcode);
    if (res == nullptr) {
        std::cout << "未找到条码号为 " << barcode << " 的资源。" << std::endl;
        return;
    }
    res->print();  // 多态调用：根据实际对象类型打印不同信息
}

void Library::showResourcesByIsbn(const std::string& isbn) const
{
    std::vector<Book*> copies = findAllByIsbn(isbn);
    if (copies.empty()) {
        std::cout << "未找到 ISBN 为 " << isbn << " 的资源。" << std::endl;
        return;
    }

    int availableCount = 0;
    std::cout << "\n===== ISBN " << isbn << " 的全部副本 =====" << std::endl;
    for (Book* res : copies) {
        res->print();
        if (res->isAvailable()) {
            ++availableCount;
        }
        std::cout << "-------------------------" << std::endl;
    }
    std::cout << "共 " << copies.size() << " 册，可借 " << availableCount
              << " 册。" << std::endl;
}

void Library::showAllResources() const
{
    std::cout << "\n===== 全部馆藏（按册） =====" << std::endl;
    if (resourceList.empty()) {
        std::cout << "馆藏为空。" << std::endl;
        return;
    }
    for (Book* res : resourceList) {
        res->print();  // 基类指针调用纯虚函数 print()，体现多态
        std::cout << "-------------------------" << std::endl;
    }
}

bool Library::reduceCopiesByIsbn(const std::string& isbn, int num)
{
    if (num <= 0) {
        std::cout << "减少失败：数量必须大于 0。" << std::endl;
        return false;
    }

    std::vector<Book*> availableCopies;
    for (Book* res : resourceList) {
        if (res->getIsbn() == isbn && res->isAvailable()) {
            availableCopies.push_back(res);
        }
    }
    if (static_cast<int>(availableCopies.size()) < num) {
        std::cout << "减少失败：ISBN " << isbn << " 当前只有 "
                  << availableCopies.size() << " 册可借，不能减少 " << num
                  << " 册。" << std::endl;
        return false;
    }

    for (int i = 0; i < num; ++i) {
        Book* target = availableCopies[i];
        for (auto it = resourceList.begin(); it != resourceList.end(); ++it) {
            if (*it == target) {
                std::cout << "  移除副本：" << target->getBarcode() << std::endl;
                delete target;
                resourceList.erase(it);
                break;
            }
        }
    }

    std::cout << "数量减少成功：ISBN " << isbn << " 减少 " << num
              << " 册，当前馆藏 " << resourceList.size() << " 册。" << std::endl;
    return true;
}

bool Library::editResource(const std::string& barcode, const std::string& newName,
                           const std::string& newAuthor,
                           const std::string& newPub, double newPrice)
{
    Book* res = findByBarcode(barcode);
    if (res == nullptr) {
        std::cout << "未找到条码号为 " << barcode << " 的图书。" << std::endl;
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

bool Library::deleteResource(const std::string& barcode)
{
    Book* res = findByBarcode(barcode);
    if (res == nullptr) {
        std::cout << "未找到条码号为 " << barcode << " 的资源，删除失败。"
                  << std::endl;
        return false;
    }
    // 这一册正在借出时不能删除，否则借阅记录会指向不存在的实体
    if (!res->isAvailable()) {
        std::cout << "删除失败：该册正在借出中，请先归还。" << std::endl;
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
        std::cout << "共找到 " << foundCount << " 册匹配图书。" << std::endl;
    }
}

// ============================================================
// 扩展功能：馆藏统计
// “种”按 ISBN 去重，“册”按实体 Book 计数
// ============================================================
void Library::showStatistics() const
{
    std::set<std::string> generalIsbns, magazineIsbns, ebookIsbns;
    int generalCopies = 0, magazineCopies = 0, ebookCopies = 0;
    int generalAvailable = 0, magazineAvailable = 0, ebookAvailable = 0;

    for (Book* res : resourceList) {
        std::string type = res->getType();
        if (type == "普通图书") {
            generalIsbns.insert(res->getIsbn());
            ++generalCopies;
            if (res->isAvailable()) {
                ++generalAvailable;
            }
        }
        else if (type == "杂志") {
            magazineIsbns.insert(res->getIsbn());
            ++magazineCopies;
            if (res->isAvailable()) {
                ++magazineAvailable;
            }
        }
        else if (type == "电子书") {
            ebookIsbns.insert(res->getIsbn());
            ++ebookCopies;
            if (res->isAvailable()) {
                ++ebookAvailable;
            }
        }
    }

    int totalTitles = static_cast<int>(generalIsbns.size() + magazineIsbns.size() +
                                       ebookIsbns.size());
    int totalCopies = generalCopies + magazineCopies + ebookCopies;
    int totalAvailable = generalAvailable + magazineAvailable + ebookAvailable;

    std::cout << "\n===== 馆藏统计 =====" << std::endl;
    std::cout << "普通图书: " << generalIsbns.size() << " 种，馆藏 "
              << generalCopies << " 册，可借 " << generalAvailable << " 册"
              << std::endl;
    std::cout << "杂志: " << magazineIsbns.size() << " 种，馆藏 "
              << magazineCopies << " 册，可借 " << magazineAvailable << " 册"
              << std::endl;
    std::cout << "电子书: " << ebookIsbns.size() << " 种，馆藏 "
              << ebookCopies << " 册，可借 " << ebookAvailable << " 册"
              << std::endl;
    std::cout << "合计: " << totalTitles << " 种，馆藏 " << totalCopies
              << " 册，可借 " << totalAvailable
              << " 册，借出 " << (totalCopies - totalAvailable) << " 册"
              << std::endl;
}

// ============================================================
// 借书业务：按 barcode 找到“这一册”，校验状态和用户上限
// ============================================================
bool Library::borrowResource(const std::string& barcode, Student& user)
{
    Book* res = findByBarcode(barcode);
    if (res == nullptr) {
        std::cout << "未找到条码号为 " << barcode << " 的资源！" << std::endl;
        return false;
    }

    const std::string channel = user.getChannelName();

    if (!res->isAvailable()) {
        std::cout << "[" << channel
                  << "] 借阅失败：该册已借出。" << std::endl;
        return false;
    }
    if (!user.canBorrowMore()) {
        std::cout << "[" << channel
                  << "] 借阅失败：已达到最大借阅数量！" << std::endl;
        return false;
    }

    // borrowOne() 不是虚函数，三种资源共用“状态置为已借出”的基类实现
    if (!res->borrowOne()) {
        std::cout << "[" << channel
                  << "] 借阅失败：该册已借出。" << std::endl;
        return false;
    }

    std::time_t now = std::time(nullptr);
    std::time_t dueTime = now
        + static_cast<std::time_t>(user.getLoanDays()) * 24 * 60 * 60;
    user.addBorrowRecord(res, user.getLoanDays(), now);

    std::cout << "[" << channel << "] 借阅成功！书名: "
              << res->getBookName() << "，条码: " << res->getBarcode()
              << std::endl;
    std::cout << "  借阅日期: " << formatDate(now)
              << "，应还日期: " << formatDate(dueTime) << std::endl;
    return true;
}

// ============================================================
// 还书业务：按 barcode 找到借阅记录，恢复状态并计算逾期
// ============================================================
bool Library::returnResource(const std::string& barcode, Student& user)
{
    Book* res = findByBarcode(barcode);
    if (res == nullptr) {
        std::cout << "未找到条码号为 " << barcode << " 的资源！" << std::endl;
        return false;
    }

    const std::string channel = user.getChannelName();
    BorrowRecord record;
    if (!user.findBorrowRecord(barcode, record)) {
        std::cout << "[" << channel
                  << "] 归还失败：你没有借阅这一册。" << std::endl;
        return false;
    }

    std::time_t now = std::time(nullptr);
    int overdueDays = calculateOverdueDays(record.dueTime, now);
    double fine = calculateFine(record.dueTime, now, FINE_PER_DAY);

    // returnOne() 是纯虚函数：普通图书、杂志、电子书各自实现归还流程
    res->returnOne();
    user.removeBorrowRecord(barcode, record);

    std::cout << "[" << channel << "] 归还成功！书名: "
              << res->getBookName() << "，条码: " << res->getBarcode()
              << std::endl;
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
// 扩展功能：续借（未逾期且每册只能续借一次）
// ============================================================
bool Library::renewResource(const std::string& barcode, Student& user)
{
    Book* res = findByBarcode(barcode);
    if (res == nullptr) {
        std::cout << "未找到条码号为 " << barcode << " 的资源！" << std::endl;
        return false;
    }

    const std::string channel = user.getChannelName();
    BorrowRecord record;
    if (!user.findBorrowRecord(barcode, record)) {
        std::cout << "[" << channel
                  << "] 续借失败：你没有借阅这一册。" << std::endl;
        return false;
    }

    std::time_t now = std::time(nullptr);
    if (calculateOverdueDays(record.dueTime, now) > 0) {
        std::cout << "[" << channel
                  << "] 续借失败：该册已逾期，请先归还并缴纳罚款。"
                  << std::endl;
        return false;
    }
    if (record.renewCount >= 1) {
        std::cout << "[" << channel
                  << "] 续借失败：每册只能续借一次。" << std::endl;
        return false;
    }

    if (!user.renewBorrowRecord(barcode, user.getLoanDays())) {
        std::cout << "[" << channel << "] 续借失败。" << std::endl;
        return false;
    }

    std::time_t newDueTime = record.dueTime
        + static_cast<std::time_t>(user.getLoanDays()) * 24 * 60 * 60;
    std::cout << "[" << channel << "] 续借成功！书名: "
              << res->getBookName() << "，条码: " << res->getBarcode()
              << std::endl;
    std::cout << "  新应还日期: " << formatDate(newDueTime)
              << "，本次借阅已续借 1 次。" << std::endl;
    return true;
}

// ============================================================
// 文件持久化（新格式）
// 第一行：#FMT2
// 每行：类型|ISBN|条码号|书名|作者|出版社|价格|可借(0/1)|类型专属字段
// ============================================================
void Library::saveToFile(const std::string& filename) const
{
    std::cout << "正在保存图书数据到文件: " << filename << std::endl;
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "保存失败：无法打开文件。" << std::endl;
        return;
    }

    outFile << "#FMT2" << std::endl;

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
                << (res->isAvailable() ? 1 : 0) << "|";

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
    bool newFormat = false;
    bool firstLine = true;

    while (std::getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();  // 兼容 Windows 换行
        }
        // 去掉 UTF-8 BOM，避免第一行的标记/类型字段解析失败
        if (line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        if (line.empty()) {
            continue;
        }
        if (firstLine && line == "#FMT2") {
            newFormat = true;
            firstLine = false;
            continue;
        }
        firstLine = false;

        // 按 '|' 拆分一行数据
        std::vector<std::string> fields;
        std::string field;
        std::istringstream lineStream(line);
        while (std::getline(lineStream, field, '|')) {
            fields.push_back(field);
        }

        int typeId = fields.empty() ? 0 : toInt(fields[0]);
        if (typeId < 1 || typeId > 3) {
            continue;
        }

        if (newFormat) {
            // type|isbn|barcode|name|author|pub|price|available|extra...
            if (fields.size() < 8) {
                continue;
            }
            std::string isbn = fields[1];
            std::string barcode = fields[2];
            std::string name = fields[3];
            std::string author = fields[4];
            std::string pub = fields[5];
            double price = toDouble(fields[6]);
            bool available = toInt(fields[7]) != 0;

            if (!Book::isValidIsbn(isbn) || !Book::isValidBarcode(barcode) ||
                name.empty() || findByBarcode(barcode) != nullptr) {
                continue;
            }

            Book* newBook = nullptr;
            if (typeId == 1 && fields.size() >= 9) {
                newBook = new GeneralBook(name, isbn, author, pub, barcode,
                                          price, toInt(fields[8]), available);
            }
            else if (typeId == 2 && fields.size() >= 9) {
                newBook = new Magazine(name, isbn, author, pub, barcode,
                                       price, fields[8], available);
            }
            else if (typeId == 3 && fields.size() >= 10) {
                newBook = new EBook(name, isbn, author, pub, barcode,
                                    price, toDouble(fields[8]), fields[9],
                                    available);
            }

            if (newBook != nullptr) {
                resourceList.push_back(newBook);
                ++loadedCount;
            }
        }
        else {
            // 旧格式：type|isbn|barcode|name|author|pub|price|total|available|extra...
            // 为了兼容旧数据，按 total 展开成多册，前 available 册可借。
            if (fields.size() < 9) {
                continue;
            }
            std::string isbn = fields[1];
            std::string baseBarcode = fields[2];
            std::string name = fields[3];
            std::string author = fields[4];
            std::string pub = fields[5];
            double price = toDouble(fields[6]);
            int total = toInt(fields[7]);
            int available = toInt(fields[8]);

            if (!Book::isValidIsbn(isbn) || !Book::isValidBarcode(baseBarcode) ||
                name.empty() || total <= 0) {
                continue;
            }
            if (available < 0) {
                available = 0;
            }
            if (available > total) {
                available = total;
            }

            for (int i = 0; i < total; ++i) {
                std::string barcode = (total == 1)
                    ? baseBarcode
                    : makeCopyBarcode(baseBarcode, i + 1);
                int seq = i + 1;
                while (findByBarcode(barcode) != nullptr) {
                    barcode = makeCopyBarcode(baseBarcode, ++seq);
                }

                bool copyAvailable = (i < available);
                Book* newBook = nullptr;
                if (typeId == 1 && fields.size() >= 10) {
                    newBook = new GeneralBook(name, isbn, author, pub, barcode,
                                              price, toInt(fields[9]),
                                              copyAvailable);
                }
                else if (typeId == 2 && fields.size() >= 10) {
                    newBook = new Magazine(name, isbn, author, pub, barcode,
                                           price, fields[9], copyAvailable);
                }
                else if (typeId == 3 && fields.size() >= 11) {
                    newBook = new EBook(name, isbn, author, pub, barcode,
                                        price, toDouble(fields[9]), fields[10],
                                        copyAvailable);
                }

                if (newBook != nullptr) {
                    resourceList.push_back(newBook);
                    ++loadedCount;
                }
            }
        }
    }

    inFile.close();

    if (loadedCount == 0) {
        std::cout << "加载失败：没有有效记录，将加载默认样例数据。" << std::endl;
        return false;
    }
    std::cout << "图书数据加载成功，共 " << loadedCount << " 册。" << std::endl;
    return true;
}

void Library::loadDefaultData()
{
    if (!resourceList.empty()) {
        return;
    }

    // 默认样例馆藏：每个 ISBN 对应多册实体书，每册有独立条码
    struct DefaultBook {
        int type;
        const char* isbn;
        const char* baseBarcode;
        const char* name;
        const char* author;
        const char* publisher;
        double price;
        int copies;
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
        for (int i = 0; i < record.copies; ++i) {
            std::string barcode = makeCopyBarcode(record.baseBarcode, i + 1);
            if (record.type == 1) {
                resourceList.push_back(new GeneralBook(
                    record.name, record.isbn, record.author, record.publisher,
                    barcode, record.price, toInt(record.extra1), true));
            }
            else if (record.type == 2) {
                resourceList.push_back(new Magazine(
                    record.name, record.isbn, record.author, record.publisher,
                    barcode, record.price, record.extra1, true));
            }
            else if (record.type == 3) {
                resourceList.push_back(new EBook(
                    record.name, record.isbn, record.author, record.publisher,
                    barcode, record.price, toDouble(record.extra1),
                    record.extra2, true));
            }
        }
    }

    std::cout << "默认样例数据加载完成，共 " << resourceList.size() << " 册。"
              << std::endl;
}
