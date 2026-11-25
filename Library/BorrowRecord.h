#pragma once

#include <ctime>
#include <string>

// 每逾期一天收取的罚款（元）
constexpr double FINE_PER_DAY = 0.5;

// ============================================================
// 一条借阅记录：
// - barcode：本次实际借出的那一册，借还/续借都以它为键；
// - isbn / bookName：借阅时的书目快照，便于显示和统计；
// - 只保存字符串和时间，不保存 Book*，避免图书删除后出现悬空指针。
// ============================================================
struct BorrowRecord {
    std::string barcode;        // 实际借出的副本条码号
    std::string isbn;           // 书目 ISBN（快照）
    std::string bookName;       // 借阅时的书名快照
    std::time_t borrowTime;     // 借阅时间
    std::time_t dueTime;        // 应还时间
    int renewCount;             // 已续借次数（每册最多续借 1 次）

    BorrowRecord() : borrowTime(0), dueTime(0), renewCount(0) {}
};

// 时间格式化，例如 2026-11-23
std::string formatDate(std::time_t timeValue);

// 计算逾期天数：按整日计算，未逾期返回 0
int calculateOverdueDays(std::time_t dueTime, std::time_t returnTime);

// 计算罚款：逾期天数 × 每天罚款
double calculateFine(std::time_t dueTime, std::time_t returnTime,
                     double finePerDay = FINE_PER_DAY);
