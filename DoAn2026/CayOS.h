#pragma once
#include<iostream>
#include<string>
#include"SinhVien.h"
using namespace std;

// Order-Statistic Tree: cay AVL sap xep theo THU HANG (dungTruoc), moi nut luu them soLuongNut
struct NutOS {
	SinhVien* sv = nullptr;
	NutOS* trai = nullptr;
	NutOS* phai = nullptr;
	int ChieuCao = 1;
	int soLuongNut = 1;
};

struct CayOS {
	NutOS* goc = nullptr;
};

int layChieuCaoOS(const NutOS* nut);
int laySoLuongNutOS(const NutOS* nut);
void capNhatNutOS(NutOS* nut);
int canBangOS(const NutOS* nut);
NutOS* xoayPhaiOS(NutOS* nut);
NutOS* xoayTraiOS(NutOS* nut);
NutOS* canBangLaiOS(NutOS* goc);
NutOS* themNutOS(NutOS* goc, SinhVien* sv, bool& daThem);
void themSinhVienOS(CayOS& cay, SinhVien* sv);
NutOS* timNutNhoNhatOS(NutOS* goc);
NutOS* xoaNutOS(NutOS* goc, SinhVien* sv, bool& daXoa);
void xoaSinhVienOS(CayOS& cay, SinhVien* sv);
SinhVien* laySinhVienThuK(const NutOS* goc, int viTriThuK);
int layThuHangSV(const NutOS* goc, const SinhVien* sv);
void layTopKOS(const NutOS* goc, int K, SinhVien* ketQua[], int& daLay);
void duyetTrungThuTuOS(const NutOS* goc);
void giaiPhongNutOS(NutOS* nut);
void giaiPhongCayOS(CayOS& cay);

