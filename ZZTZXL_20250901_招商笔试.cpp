#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

int main() {
    std::string id;
    std::cin >> id;

    if (validateID(id))
        std::cout << "true" << std::endl;
    else
        std::cout << "false" << std::endl;

    return 0;
}

bool validateID(const std::string& id) {
    if (id.size() != 20) return false;

    // 前6位必须数字
    for (int i = 0; i < 6; ++i)
        if (!isdigit(id[i])) return false;

    // 日期部分
    std::string dateStr = id.substr(6, 10); // YYYY-MM-DD
    if (!isValidDate(dateStr)) return false;

    // 最后4位必须数字
    for (int i = 16; i < 20; ++i)
        if (!isdigit(id[i])) return false;

    // 校验位计算
    std::vector<int> weights = {7,9,10,5,8,4,2,1,6,3,7,9,10,5,8,3,2};
    std::vector<int> digits;

    // 前6位
    for (int i = 0; i < 6; ++i) digits.push_back(id[i] - '0');
    // 日期数字部分8位（去掉'-'）
    digits.push_back(id[6] - '0');
    digits.push_back(id[7] - '0');
    digits.push_back(id[8] - '0');
    digits.push_back(id[9] - '0');
    digits.push_back(id[11] - '0');
    digits.push_back(id[12] - '0');
    digits.push_back(id[14] - '0');
    digits.push_back(id[15] - '0');
    // 日期后3位（16,17,18）
    digits.push_back(id[16] - '0');
    digits.push_back(id[17] - '0');
    digits.push_back(id[18] - '0');

    if (digits.size() != 17) return false;

    int sum = 0;
    for (int i = 0; i < 17; ++i)
        sum += digits[i] * weights[i];

    int M = sum % 10;
    std::vector<int> mapping = {1,0,9,8,7,6,5,4,3,2};
    int checkDigit = mapping[M];

    int lastDigit = id[19] - '0';
    return lastDigit == checkDigit;
}


//在运行看看
bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;

    std::string yearStr = date.substr(0, 4);
    std::string monthStr = date.substr(5, 2);
    std::string dayStr = date.substr(8, 2);

    for (char c : yearStr + monthStr + dayStr)
        if (!isdigit(c)) return false;

    int year = std::stoi(yearStr);
    int month = std::stoi(monthStr);
    int day = std::stoi(dayStr);

    if (month < 1 || month > 12) return false;

    int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    // 闰年判断
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1]) return false;

    return true;
}


