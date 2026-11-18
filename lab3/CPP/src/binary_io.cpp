#include "binary_io.h"

#include <array>

using namespace std;

void WriteU32(ostream& out, uint32_t value) {
    array<char, 4> bytes{};
    for (int i = 0; i < 4; i++) {
        bytes.at(i) = static_cast<char>((value >> (8 * i)) & 0xFFU);
    }
    out.write(bytes.data(), 4);
}

bool ReadU32(istream& in, uint32_t& value) {
    array<char, 4> bytes{};
    if (!in.read(bytes.data(), 4)) {
        return false;
    }
    value = 0;
    for (int i = 0; i < 4; i++) {
        value |= static_cast<uint32_t>(static_cast<unsigned char>(bytes.at(i))) << (8 * i);
    }
    return true;
}

void WriteI32(ostream& out, int32_t value) {
    WriteU32(out, static_cast<uint32_t>(value));
}

bool ReadI32(istream& in, int32_t& value) {
    uint32_t raw = 0;
    if (!ReadU32(in, raw)) {
        return false;
    }
    value = static_cast<int32_t>(raw);
    return true;
}

void WriteString(ostream& out, const string& value) {
    WriteU32(out, static_cast<uint32_t>(value.size()));
    out.write(value.data(), static_cast<streamsize>(value.size()));
}

bool ReadString(istream& in, string& value) {
    uint32_t length = 0;
    if (!ReadU32(in, length)) {
        return false;
    }
    // Защита от повреждённых данных с огромной длиной строки
    if (length > (1U << 26U)) {
        return false;
    }
    value.assign(length, '\0');
    return length == 0 || static_cast<bool>(in.read(value.data(), static_cast<streamsize>(length)));
}

void WriteMagic(ostream& out, const string& magic) {
    out.write(magic.data(), static_cast<streamsize>(magic.size()));
}

bool ReadMagic(istream& in, const string& magic) {
    string got(magic.size(), '\0');
    if (!in.read(got.data(), static_cast<streamsize>(got.size()))) {
        return false;
    }
    return got == magic;
}

