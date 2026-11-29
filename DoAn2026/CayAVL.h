#pragma once
#include<iostream>
#include<string>
#include"SinhVien.h"

using namespace std;
struct NutAVL {
	SinhVien* sv = nullptr;
	NutAVL* trai = nullptr;
	NutAVL* phai = nullptr;
	int chieuCao = 1;
};
NutAVL* taoNutAVL(SinhVien* sv);
int chieuCaoAVL(const NutAVL* nut);
int canBangAVL(const NutAVL* nut);
void capNhatChieuCaoNut(NutAVL* nut);
NutAVL* xoayPhaiAVL(NutAVL* nut);
NutAVL* xoayTraiAVL(NutAVL* nut);
NutAVL* themAVL(NutAVL* goc, SinhVien* sv);
NutAVL* timNutNhoNhat(NutAVL* goc);
NutAVL* xoaAVL(NutAVL* goc, const string& mssv);
NutAVL* timAVL(const NutAVL* goc, const string& mssv);
void inThuTuAVL(const NutAVL* goc);
void giaiPhongAVL(NutAVL* goc);
void layTatCaSinhVienAVL(const NutAVL* goc, SinhVien* ds[], int& soLuong);