#pragma once
#include<iostream>
#include"SinhVien.h"
using namespace std;

struct MangDong {
	SinhVien** ds = nullptr;
	int soLuong = 0;
	int sucChua = 0;
};

SinhVien* laySinhVienTai(const MangDong& md, int viTri);
void moRongMangDong(MangDong& md, int sucChuaMoi);
bool themSinhVien(MangDong& md, SinhVien* sv);
int timViTriTheoMSSV(const MangDong& md, const string& mssv);
bool xoaSinhVienTheoMSSV(MangDong& md, const string& mssv, bool giaiPhongVungNho = true);
void giaiPhongMangDong(MangDong& md);

