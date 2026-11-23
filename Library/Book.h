#pragma once

#include <string>

// ============================================================
// 抽象基类 Book：封装所有馆藏资源的公共属性和公共操作
// 派生类：GeneralBook（普通图书）、Magazine（杂志）、EBook（电子书）
// ============================================================
class Book {
protected:
    std::string bookName;       // 书名
    std::string isbn;           // ISBN，唯一标识
    std::string author;         // 作者
    std::string publisher;      // 出版社
    std::string barcode;        // 图书条码号
    double price;               // 价格
    int totalCount;             // 馆藏总本数
    int availableCount;         // 当前可借数量

    // 默认构造函数：供派生类默认构造使用
    Book();

    // 带参构造函数：供派生类构造函数初始化公共数据
    Book(const std::string& n, const std::string& id,
         const std::string& aut, const std::string& pub,
         const std::string& code, double p, int total);

    // 打印三种资源共有的信息，供子类 print() 复用
    void printBaseInfo() const;

    // 归还时的公共计数逻辑：三种资源都一样，供子类 returnOne() 调用
    void restoreAvailableCount();

public:
    virtual ~Book();            // 用基类指针删除派生类对象时需要虚析构函数

    // 常用 getter
    std::string getIsbn() const;
    std::string getBookName() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    std::string getBarcode() const;
    double getPrice() const;
    int getTotalCount() const;
    int getAvailableCount() const;
    bool getStatus() const;      // 是否还有可借副本

    // 修改图书信息：三种资源处理方式相同，不需要设为虚函数
    void editInfo(const std::string& newName, const std::string& newAuthor,
                  const std::string& newPub, double newPrice);

    // 增加 / 减少馆藏数量
    void addCount(int num);
    bool reduceCount(int num);

    // 借阅一本：三种资源都是“可借数减 1”，逻辑完全一致，
    // 因此不设为虚函数，只在基类实现，子类不重复编写。
    bool borrowOne();

    // 归还一本：不同资源归还后的处理不同，设为纯虚函数，
    // 强制每个子类实现，避免子类漏写时静默使用基类版本。
    virtual void returnOne() = 0;

    // 纯虚函数：每个子类必须自己实现，用于多态打印和类型识别
    virtual void print() const = 0;
    virtual std::string getType() const = 0;

    // ISBN 合法性校验：4~17 位数字
    static bool isValidIsbn(const std::string& code);
};

// ------------------------------------------------------------
// 派生类 1：普通图书
// ------------------------------------------------------------
class GeneralBook : public Book {
private:
    int pageNum;                // 页数

public:
    GeneralBook();

    GeneralBook(const std::string& n, const std::string& id,
                const std::string& aut, const std::string& pub,
                const std::string& code, double p, int total, int pg);

    void print() const override;
    std::string getType() const override;
    void returnOne() override;  // 普通图书归还后需要检查并上架

    int getPageNum() const;
};

// ------------------------------------------------------------
// 派生类 2：杂志
// ------------------------------------------------------------
class Magazine : public Book {
private:
    std::string issue;          // 期号

public:
    Magazine();

    Magazine(const std::string& n, const std::string& id,
             const std::string& aut, const std::string& pub,
             const std::string& code, double p, int total,
             const std::string& iss);

    void print() const override;
    std::string getType() const override;
    void returnOne() override;  // 杂志归还后需要归到期刊区

    std::string getIssue() const;
};

// ------------------------------------------------------------
// 派生类 3：电子书（电子资源）
// ------------------------------------------------------------
class EBook : public Book {
private:
    double fileSize;            // 文件大小（MB）
    std::string format;         // 文件格式，如 PDF

public:
    EBook();

    EBook(const std::string& n, const std::string& id,
          const std::string& aut, const std::string& pub,
          const std::string& code, double p, int total,
          double fs, const std::string& fmt);

    void print() const override;
    std::string getType() const override;
    void returnOne() override;  // 电子书归还后不需要上架

    double getFileSize() const;
    std::string getFormat() const;
};
