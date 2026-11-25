#include "BorrowRecord.h"

#include <ctime>
#include <string>

std::string formatDate(std::time_t timeValue)
{
    if (timeValue <= 0) {
        return "-";
    }
    std::tm localValue = {};
    if (localtime_s(&localValue, &timeValue) != 0) {
        return "-";
    }
    char buffer[16] = {0};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &localValue);
    return std::string(buffer);
}

int calculateOverdueDays(std::time_t dueTime, std::time_t returnTime)
{
    if (dueTime <= 0 || returnTime <= dueTime) {
        return 0;
    }
    // 按整日计算：超过应还时间不足 24 小时，不算一天
    double seconds = std::difftime(returnTime, dueTime);
    return static_cast<int>(seconds / 86400.0);
}

double calculateFine(std::time_t dueTime, std::time_t returnTime,
                     double finePerDay)
{
    return calculateOverdueDays(dueTime, returnTime) * finePerDay;
}
