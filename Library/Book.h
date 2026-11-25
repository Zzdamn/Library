#pragma once

#include <string>

// ============================================================
// 抽象基类 Book：表示“一册可借阅的实体馆藏”，而不是书目
//
// 设计依据：
// 1. 条码号 barcode 唯一标识一册书，同一 ISBN/书名可以有多册；
// 2. 每册书只有“可借 / 已借出”两种状态，因此用 bool available；
// 3. 馆藏总册数、某 ISBN 的可借册数由 Library 统计，不再放进 Book；
// 4. 借还、续借都以 barcode 为键，ISBN 仅用于书目检索和展示。
//
// 派生类：GeneralBook（普通图书）、Magazine（杂志）、EBook（电子书）
// ============================================================
class Book {
protected:
    std::string bookName;       // 书名
    std::string isbn;           // ISBN，同一书目可对应多册
    std::string author;         // 作者
    std::string publisher;      // 出版社
    std::string barcode;        // 条码号，一册一个，唯一标识
    double price;               // 价格
    bool available;             // true=可借，false=已借出

    Book();

    Book(const std::string& n, const std::string& id,
         const std::string& aut, const std::string& pub,
         const std::string& code, double p, bool isAvailable = true);

    void printBaseInfo() const;

    // 归还时把状态恢复为可借；由子类 returnOne() 调用
    void markAvailable();

    // 供 clone() 给新副本设置条码
    void setBarcode(const std::string& code);

public:
    virtual ~Book();            // 基类指针删除派生类对象时必须虚析构

    std::string getIsbn() const;
    std::string getBookName() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    std::string getBarcode() const;
    double getPrice() const;

    bool isAvailable() const;    // 当前这一册是否可借
    bool getStatus() const;      // 兼容旧调用：等价于 isAvailable()

    void editInfo(const std::string& newName, const std::string& newAuthor,
                  const std::string& newPub, double newPrice);

    // 借出一册：三种资源逻辑一致，基类实现即可，不需要虚函数
    bool borrowOne();

    // 纯虚函数：不同资源归还后的处理不同，子类必须实现
    virtual void returnOne() = 0;

    // 纯虚函数：多态显示、类型识别
    virtual void print() const = 0;
    virtual std::string getType() const = 0;

    // 纯虚函数：复制一册并为新副本生成新的 barcode
    // 用于“按 ISBN 增加馆藏数量”，避免 Library 里按类型写分支
    virtual Book* clone(const std::string& newBarcode) const = 0;

    // ISBN：课程项目采用 4~17 位数字的简化规则
    static bool isValidIsbn(const std::string& code);

    // 条码号：非空、不超过 32 个字符、不含 '|' 和空白
    static bool isValidBarcode(const std::string& code);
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
                const std::string& code, double p, int pg,
                bool isAvailable = true);

    void print() const override;
    std::string getType() const override;
    void returnOne() override;
    Book* clone(const std::string& newBarcode) const override;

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
             const std::string& code, double p,
             const std::string& iss, bool isAvailable = true);

    void print() const override;
    std::string getType() const override;
    void returnOne() override;
    Book* clone(const std::string& newBarcode) const override;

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
          const std::string& code, double p,
          double fs, const std::string& fmt,
          bool isAvailable = true);

    void print() const override;
    std::string getType() const override;
    void returnOne() override;
    Book* clone(const std::string& newBarcode) const override;

    double getFileSize() const;
    std::string getFormat() const;
};
