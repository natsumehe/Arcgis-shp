#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

std::string readPrjFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << filePath << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();  // 读取整个文件内容到 buffer
    file.close();

    return buffer.str();
}

int main() {
    std::string prjFilePath = "../data/province.prj";  // 替换成你的.prj文件路径
    std::string prjContent = readPrjFile(prjFilePath);

    if (!prjContent.empty()) {
        std::cout << "读取的.prj内容：" << std::endl;
        std::cout << prjContent << std::endl;
    }

    return 0;
}
