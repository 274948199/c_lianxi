#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

// Base64编码表
static const char base64_chars[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

/**
 * 将二进制数据转换为Base64编码
 * @param bytes_to_encode 输入的二进制数据
 * @param in_len 输入数据的长度
 * @return Base64编码后的字符串
 */
string base64_encode(unsigned char const* bytes_to_encode, unsigned int in_len) {
    string ret;
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    while (in_len--) {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for(i = 0; i < 4; i++)
                ret += base64_chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i) {
        for(j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;

        for (j = 0; j < i + 1; j++)
            ret += base64_chars[char_array_4[j]];

        while((i++ < 3))
            ret += '=';
    }

    return ret;
}

/**
 * 将文件转换为Base64编码并输出到文件
 * @param input_filename 输入文件名
 * @param output_filename 输出文件名
 * @return 是否成功
 */
bool convertFileToBase64(const char* input_filename, const char* output_filename) {
    // 打开输入文件（二进制模式）
    ifstream input_file(input_filename, ios::binary);
    if (!input_file.is_open()) {
        cerr << "错误: 无法打开输入文件: " << input_filename << endl;
        return false;
    }

    // 打开输出文件
    ofstream output_file(output_filename);
    if (!output_file.is_open()) {
        cerr << "错误: 无法创建输出文件: " << output_filename << endl;
        input_file.close();
        return false;
    }

    // 获取文件大小
    input_file.seekg(0, ios::end);
    streampos file_size = input_file.tellg();
    input_file.seekg(0, ios::beg);

    cout << "文件大小: " << file_size << " 字节" << endl;
    cout << "开始转换..." << endl;

    // 分块读取和编码（每次读取1MB）
    const int BUFFER_SIZE = 1024 * 1024; // 1MB
    vector<unsigned char> buffer(BUFFER_SIZE);

    streampos bytes_processed = 0;
    int progress_percent = 0;

    while (!input_file.eof()) {
        // 读取数据块
        input_file.read(reinterpret_cast<char*>(&buffer[0]), BUFFER_SIZE);
        streamsize bytes_read = input_file.gcount();

        if (bytes_read > 0) {
            // 编码当前块
            string encoded = base64_encode(&buffer[0], static_cast<unsigned int>(bytes_read));

            // 写入输出文件
            output_file << encoded;

            // 更新进度
            bytes_processed += bytes_read;
            int new_progress = static_cast<int>((bytes_processed * 100) / file_size);
            if (new_progress != progress_percent && new_progress % 10 == 0) {
                progress_percent = new_progress;
                cout << "进度: " << progress_percent << "%" << endl;
            }
        }
    }

    input_file.close();
    output_file.close();

    cout << "转换完成！" << endl;
    cout << "Base64编码已保存到: " << output_filename << endl;

    return true;
}

int main(int argc, char* argv[]) {
    cout << "=====================================" << endl;
    cout << "  文件转Base64编码工具 (VS2005兼容)" << endl;
    cout << "=====================================" << endl;
    cout << endl;

    string input_filename;
    string output_filename;

    // 如果命令行提供了参数，则使用命令行参数
    if (argc >= 2) {
        input_filename = argv[1];
        if (argc >= 3) {
            output_filename = argv[2];
        } else {
            output_filename = string(argv[1]) + ".base64.txt";
        }
    } else {
        // 否则交互式输入
        cout << "请输入要转换的文件路径: ";
        getline(cin, input_filename);

        cout << "请输入输出文件路径 (直接回车使用默认名称): ";
        getline(cin, output_filename);

        if (output_filename.empty()) {
            output_filename = input_filename + ".base64.txt";
        }
    }

    cout << endl;
    cout << "输入文件: " << input_filename << endl;
    cout << "输出文件: " << output_filename << endl;
    cout << endl;

    // 执行转换
    bool success = convertFileToBase64(input_filename.c_str(), output_filename.c_str());

    if (success) {
        cout << endl;
        cout << "操作成功完成！" << endl;
        return 0;
    } else {
        cout << endl;
        cout << "操作失败！" << endl;
        return 1;
    }
}
