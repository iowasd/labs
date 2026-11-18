#pragma once

#include <cstdint>
#include <istream>
#include <ostream>
#include <string>

using namespace std;

// Бинарный формат: числа — 4 байта little-endian, строка — длина и байты
void WriteU32(ostream& out, uint32_t value);
bool ReadU32(istream& in, uint32_t& value);
void WriteI32(ostream& out, int32_t value);
bool ReadI32(istream& in, int32_t& value);
void WriteString(ostream& out, const string& value);
bool ReadString(istream& in, string& value);

// Сигнатура в начале данных: по ней проверяется, что читается тот же тип
void WriteMagic(ostream& out, const string& magic);
bool ReadMagic(istream& in, const string& magic);

