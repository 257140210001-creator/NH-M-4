#pragma once
#include <string>

// Các hàm nhập và kiểm tra dữ liệu đầu vào.
bool docSoNguyen(const char* loiNhac, int min, int max, int& giaTri);
bool docSoThuc(const char* loiNhac, double min, double max, double& giaTri);
bool docChuoi(const char* loiNhac, std::string& giaTri);
