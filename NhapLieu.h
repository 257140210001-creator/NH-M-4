#pragma once
#include <string>

// LÊ NGUYỄN HOÀI AN – Các hàm nhập liệu dùng chung cho menu.
bool docSoNguyen(const char* loiNhac, int min, int max, int& giaTri);
bool docSoThuc(const char* loiNhac, double min, double max, double& giaTri);
bool docChuoi(const char* loiNhac, std::string& giaTri);
