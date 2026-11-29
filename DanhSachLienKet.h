#pragma once
#include<iostream>
using namespace std;
struct BuoiDiemDanh {
	int buoi;
	bool coMat;
	BuoiDiemDanh* next;
};
struct DanhSachLienKet {
	BuoiDiemDanh* dau = nullptr;
	BuoiDiemDanh* cuoi = nullptr;
};
bool daCoBuoi(const DanhSachLienKet& ds, int buoi);
bool themBuoi(DanhSachLienKet& ds, int buoi, bool coMat);
bool capNhatBuoi(DanhSachLienKet& ds, int buoi, bool coMatMoi);
int demTongBuoi(const DanhSachLienKet& ds);
int demSoCoMat(const DanhSachLienKet& ds);
int soBuoiVang(const DanhSachLienKet& ds);
double tinhPhanTram(const DanhSachLienKet& ds);
void xoaTatCa(DanhSachLienKet& ds);


