#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cstdint>
#include <stdexcept>

uint32_t utf8ToUnicode(const std::string& str) {
    if (str.empty()) {
        return 0;
    }
    const unsigned char* ptr = reinterpret_cast<const unsigned char*>(str.c_str());
    const unsigned char* end = ptr + str.length();
    unsigned char c = static_cast<unsigned char>(*ptr);
    uint32_t codepoint = 0;
    int bytes_needed = 0;
    if (c < 0x80) { 
        return static_cast<uint32_t>(c); 
    } else if ((c & 0xE0) == 0xC0) { 
        codepoint = c & 0x1F; 
        bytes_needed = 2; 
    } else if ((c & 0xF0) == 0xE0) { 
        codepoint = c & 0x0F; 
        bytes_needed = 3; 
    } else if ((c & 0xF8) == 0xF0) { 
        codepoint = c & 0x07; 
        bytes_needed = 4; 
    } else { 
        throw std::invalid_argument("Invalid UTF-8");
    }
    if ((ptr + bytes_needed) > end) {
        throw std::invalid_argument("Invalid UTF-8");
    }
    for (int i = 1; i < bytes_needed; ++i) {
        unsigned char next_byte = ptr[i];
        if ((next_byte & 0xC0) != 0x80) {
            throw std::invalid_argument("Invalid UTF-8");
        }
        codepoint = (codepoint << 6) | (next_byte & 0x3F);
    }
    if (codepoint > 0x10FFFF || (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {
        throw std::invalid_argument("Invalid UTF-8");
    }
    return codepoint;
}

std::string unicodeToUtf8(std::uint32_t codepoint) {
    std::string result;
    if (codepoint > 0x10FFFF || (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {
        throw std::invalid_argument("Invalid Unicode codepoint");
    }
    if (codepoint <= 0x7F) {
        result.push_back(static_cast<char>(codepoint));
    } 
    else if (codepoint <= 0x7FF) {
        result.push_back(static_cast<char>(0xC0 | ((codepoint >> 6) & 0x1F)));
        result.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
    } 
    else if (codepoint <= 0xFFFF) {
        result.push_back(static_cast<char>(0xE0 | ((codepoint >> 12) & 0x0F)));
        result.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
        result.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
    } 
    else {
        result.push_back(static_cast<char>(0xF0 | ((codepoint >> 18) & 0x07)));
        result.push_back(static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F)));
        result.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
        result.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
    }
    return result;
}
class Braindamn {
private:
    static const uint32_t TAPE_SIZE = 65536;
    std::vector<uint32_t> cells;
    size_t ptr; // 不要动类型
    // 获取值
    std::pair<uint32_t, size_t> getVal(const std::string& code, size_t start_idx) {
        int offset = 0;
        size_t idx = start_idx;
        while (idx < code.size() && (code[idx] == 'L' || code[idx] == 'R' || code[idx] == 'S' || code[idx] == 'p')) {
            if (code[idx] == 'L') offset -= 1;
            else if (code[idx] == 'R') offset += 1;
            else if (code[idx] == 'p') {
                return std::make_pair(ptr, idx - start_idx);
            }
            idx++;
        }
        size_t target_ptr = ptr + offset;
        target_ptr = target_ptr % TAPE_SIZE;
        return std::make_pair(cells[target_ptr], idx - start_idx);
    }
    // 构建括号映射表
    std::unordered_map<size_t, size_t> buildBracketMap(const std::string& code) {
        std::unordered_map<size_t, size_t> bracket_map;
        std::vector<size_t> stack;
        
        for (size_t idx = 0; idx < code.size(); idx++) {
            char c = code[idx];
            if (c == '[') {
                stack.push_back(idx);
            } else if (c == ']') {
                if (stack.empty()) {
                    throw std::runtime_error("']' cannot open");
                }
                size_t start = stack.back();
                stack.pop_back();
                bracket_map[start] = idx;
                bracket_map[idx] = start;
            }
        }
        if (!stack.empty()) {
            throw std::runtime_error("'[' cannot close");
        }
        return bracket_map;
    }

public:
    Braindamn() : cells(TAPE_SIZE, 0), ptr(0) {}
    // 运行代码
    void run(const std::string& code) {
        auto bracket_map = buildBracketMap(code);
        uint32_t pc = 0; // 程序计数器
        while (pc < code.size()) {
            char cmd = code[pc];
            if (cmd == '+' || cmd == '-' || cmd == '*' || cmd == '/' || cmd == '%') {
                uint32_t current = cells[ptr];
                uint32_t val = 1;
                size_t step = 0;
                if (pc + 1 < code.size() && (code[pc + 1] == 'L' || code[pc + 1] == 'S' || code[pc + 1] == 'R')) {
                    auto result = getVal(code, pc + 1);
                    val = result.first;
                    step = result.second;
                }
                pc += step;
                if (cmd == '+') {
                    cells[ptr] += val;
                } else if (cmd == '-') {
                    cells[ptr] -= val;
                } else if (cmd == '*') {
                    cells[ptr] *= val;
                } else if (cmd == '/') {
                    if (val != 0) {
                        cells[ptr] = current / val;
                    } else {
                        throw std::runtime_error("Cannot Divide 0");
                    }
                } else if (cmd == '%') {
                    if (val != 0) {
                        cells[ptr] = current % val;
                    } else {
                        throw std::runtime_error("Cannot Divide 0");
                    }
                }
            } else if (cmd == '=' || cmd == '~') {
                char next_char = (pc + 1 < code.size()) ? code[pc + 1] : '\0';
                uint32_t val = 0;
                size_t step = 0;

                if (next_char == 'L' || next_char == 'S' || next_char == 'R' || next_char == 'p') {
                    auto result = getVal(code, pc + 1);
                    val = result.first;
                    step = result.second;
                    pc += step;
                }
                if (cmd == '=') {
                    cells[ptr] = val;
                } else if (cmd == '~') {
                    cells[ptr] = ~val;
                }
            } else if (cmd == ';') {
                std::string input_line;
                std::getline(std::cin, input_line);
                size_t pos;
                int64_t input_num = std::stoll(input_line, &pos);
                if (pos != 0) {
                    cells[ptr] = static_cast<uint32_t>(input_num); // 转换为 uint32_t 惩罚输入负数的用户
                }
                else {
                    cells[ptr] = 0;
                }
            } else if (cmd == ':') {
                std::cout << cells[ptr];
            } else if (cmd == '.') {
                std::cout << unicodeToUtf8(cells[ptr]);
                std::cout.flush();
            } else if (cmd == ',') {
                std::string input_line;
                std::getline(std::cin, input_line);
                if (!input_line.empty()) {
                    cells[ptr] = utf8ToUnicode(input_line);
                } else {
                    cells[ptr] = 0;
                }
            } else if (cmd == 'n') {
                std::cout << std::endl;
            } else if (cmd == '<') {
                ptr = (ptr - 1) % TAPE_SIZE;
            } else if (cmd == '>') {
                ptr = (ptr + 1) % TAPE_SIZE;
            } else if (cmd == '[') {
                if (cells[ptr] == 0) {
                    pc = bracket_map[pc];
                }
            } else if (cmd == ']') {
                if (cells[ptr] != 0) {
                    pc = bracket_map[pc] - 1;
                }
            }
            pc++;
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: <filename>" << std::endl;
        return 1;
    }
    Braindamn bd;
    std::string code;
    std::ifstream file(argv[1]);
    if (file.is_open()) {
        std::ostringstream oss;
        oss << file.rdbuf();
        code = oss.str();
        file.close();
    } else {
        std::cout << "Cannot open file" << std::endl;
    }
    try {
        bd.run(code);
    }
    catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
