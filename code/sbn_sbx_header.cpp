#include <iostream>
#include <fstream>
#include <cstdint>

using namespace std;

int main() {
    const char* filename = "../data/province.sbn";  // 替换为实际文件路径
    ifstream file(filename, ios::binary);
    
    if (!file.is_open()) {
        cerr << "无法打开文件：" << filename << endl;
        return 1;
    }

    int32_t fileCode, reserved, recordCount;
    double xmin, ymin, xmax, ymax;

    file.read(reinterpret_cast<char*>(&fileCode), 4);
    file.read(reinterpret_cast<char*>(&reserved), 4);
    file.read(reinterpret_cast<char*>(&recordCount), 4);
    file.read(reinterpret_cast<char*>(&xmin), 8);
    file.read(reinterpret_cast<char*>(&ymin), 8);
    file.read(reinterpret_cast<char*>(&xmax), 8);
    file.read(reinterpret_cast<char*>(&ymax), 8);

    cout << "File code: " << fileCode << endl;
    cout << "Record count: " << recordCount << endl;
    cout << "Xmin: " << xmin << ", Ymin: " << ymin << endl;
    cout << "Xmax: " << xmax << ", Ymax: " << ymax << endl;

    file.close();
    return 0;
}
    