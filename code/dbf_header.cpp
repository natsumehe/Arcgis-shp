#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdint>


#pragma pack(push, 1)  // 取消结构体内填充，精确匹配 dbf 字节布局

struct DBFHeader {
    uint8_t version;
    uint8_t year;
    uint8_t month;
    uint8_t day;
    uint32_t numRecords;
    uint16_t headerLength;
    uint16_t recordLength;
    uint8_t reserved[20];
};

struct DBFField {
    char name[11];       // Field name
    char type;           // Field type: C, N, D, L, etc.
    uint32_t offset;     // Not always used
    uint8_t length;      // Field length
    uint8_t decimalCount;
    uint8_t reserved[14]; // Remaining bytes
};

#pragma pack(pop)

void readDBF(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "Cannot open file: " << path << std::endl;
        return;
    }

    // 读取文件头
    DBFHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(header));

    std::cout << "dBASE Version: " << std::hex << (int)header.version << std::dec << std::endl;
    std::cout << "Last Updated: " << (int)header.year + 1900 << "-"
              << (int)header.month << "-" << (int)header.day << std::endl;
    std::cout << "Number of Records: " << header.numRecords << std::endl;
    std::cout << "Header Length: " << header.headerLength << " bytes" << std::endl;
    std::cout << "Record Length: " << header.recordLength << " bytes" << std::endl;

    // 读取字段信息
    int numFields = (header.headerLength - sizeof(DBFHeader) - 1) / 32;
    std::vector<DBFField> fields(numFields);

    for (int i = 0; i < numFields; ++i) {
        file.read(reinterpret_cast<char*>(&fields[i]), sizeof(DBFField));
    }

    char terminator;
    file.read(&terminator, 1);  // Should be 0x0D

    std::cout << "\nFields (" << numFields << "):\n";
    std::cout << std::left << std::setw(12) << "Name" << std::setw(6) << "Type"
              << std::setw(8) << "Length" << std::setw(8) << "Decimal" << std::endl;

    for (const auto& f : fields) {
        std::cout << std::left << std::setw(12) << f.name
                  << std::setw(6) << f.type
                  << std::setw(8) << (int)f.length
                  << std::setw(8) << (int)f.decimalCount << std::endl;
    }

    file.close();
}

int main() {
    readDBF("../data/province.dbf");  // 替换为你的 dbf 文件路径
    return 0;
}
