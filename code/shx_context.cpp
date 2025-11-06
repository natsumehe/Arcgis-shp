#include <iostream>
#include <fstream>
#include <cstdint>

using namespace std;

int main() {
    ifstream file("../data/province.shx", ios::binary);
    if (!file) {
        cerr << "无法打开 .shx 文件" << endl;
        return 1;
    }

    // 跳过 100 字节头部
    file.seekg(100, ios::beg);

    int32_t offset, length;
    int recordNum = 0;

    while (file.read(reinterpret_cast<char*>(&offset), 4) &&
           file.read(reinterpret_cast<char*>(&length), 4)) {
        // Big endian 转换
        offset = ((offset & 0xFF) << 24) | ((offset >> 8 & 0xFF) << 16) |
                 ((offset >> 16 & 0xFF) << 8) | ((offset >> 24) & 0xFF);

        length = ((length & 0xFF) << 24) | ((length >> 8 & 0xFF) << 16) |
                 ((length >> 16 & 0xFF) << 8) | ((length >> 24) & 0xFF);

        cout << "Record #" << recordNum++
             << ": Offset = " << offset * 2
             << ", Length = " << length * 2 << " bytes" << endl;
    }

    file.close();
    return 0;
}
