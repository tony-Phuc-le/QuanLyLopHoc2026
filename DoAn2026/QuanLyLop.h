#pragma once
#include <iostream>
#include <string>
#include "MangDong.h"
#include "CayAVL.h"
#include "CayOS.h"
using namespace std;

struct QuanLyLop {
	MangDong dsSinhVien;
	NutAVL* gocAVL = nullptr;
	CayOS cayXepHang;
	int soBuoi = 0;
};

void khoiTaoQuanLyLop(QuanLyLop& lop, int soBuoi);
bool themSVVaoLop(QuanLyLop& lop, SinhVien* sv);
bool xoaSVKhoiLop(QuanLyLop& lop, const string& mssv);
SinhVien* timSVTrongLop(const QuanLyLop& lop, const string& mssv);
bool diemDanhSVTrongLop(QuanLyLop& lop, const string& mssv, int buoi, bool coMat);
bool capNhatDiemSVTrongLop(QuanLyLop& lop, const string& mssv, double diemGK, double diemCK);
void sapXepXepHangLop(QuanLyLop& lop);
void inDanhSachLop(const QuanLyLop& lop);
void inCayXepHangLop(const QuanLyLop& lop);
void giaiPhongQuanLyLop(QuanLyLop& lop);
