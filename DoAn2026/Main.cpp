// ============================================================================
// MAIN KIEM THU - DA-030: Quan ly diem danh va xep hang hoc tap bang AVL + OS-Tree
// Chay tu dong, in [PASS]/[FAIL] cho tung yeu cau cua de, cuoi cung tong ket.
// Yeu cau cac file: SinhVien, DanhSachLienKet, MangDong, CayAVL, CayOS, QuanLyLop
// ============================================================================
#ifdef _MSC_VER
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>        // phat hien ro ri bo nho tren Visual Studio (Debug)
#endif

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include "QuanLyLop.h"
using namespace std;

// ---------------------------------------------------------------------------
// Bo dem ket qua
// ---------------------------------------------------------------------------
static int tongKiemThu = 0;
static int soDat = 0;

static void ktra(bool dieuKien, const string& ten) {
	tongKiemThu++;
	if (dieuKien) {
		soDat++;
		cout << "  [PASS] " << ten << endl;
	}
	else {
		cout << "  [FAIL] " << ten << endl;
	}
}

static bool gan(double a, double b) {
	return fabs(a - b) < 0.001;
}

static void tieuDe(const string& s) {
	cout << "\n=== " << s << " ===" << endl;
}

// ---------------------------------------------------------------------------
// Ham kiem tra cau truc cay (khong nam trong do an, chi dung de kiem thu)
// ---------------------------------------------------------------------------
// Cay AVL: dung thu tu MSSV tang dan, chieu cao luu dung, moi nut lech toi da 1
static bool kiemTraNutAVL(const NutAVL* n, int& cao, const SinhVien*& truoc) {
	if (n == nullptr) {
		cao = 0;
		return true;
	}
	int caoT = 0, caoP = 0;
	if (!kiemTraNutAVL(n->trai, caoT, truoc)) return false;
	if (truoc != nullptr && !(truoc->mssv < n->sv->mssv)) return false;
	truoc = n->sv;
	if (!kiemTraNutAVL(n->phai, caoP, truoc)) return false;
	cao = 1 + max(caoT, caoP);
	if (abs(caoT - caoP) > 1) return false;
	return n->chieuCao == cao;
}
static bool cayAVLHopLe(const NutAVL* goc) {
	int cao = 0;
	const SinhVien* truoc = nullptr;
	return kiemTraNutAVL(goc, cao, truoc);
}

// Cay OS: dung thu tu xep hang (dungTruoc), chieu cao + soLuongNut luu dung, can bang
static bool kiemTraNutOS(const NutOS* n, int& cao, int& sl, const SinhVien*& truoc) {
	if (n == nullptr) {
		cao = 0;
		sl = 0;
		return true;
	}
	int caoT = 0, caoP = 0, slT = 0, slP = 0;
	if (!kiemTraNutOS(n->trai, caoT, slT, truoc)) return false;
	if (truoc != nullptr && !dungTruoc(truoc, n->sv)) return false;
	truoc = n->sv;
	if (!kiemTraNutOS(n->phai, caoP, slP, truoc)) return false;
	cao = 1 + max(caoT, caoP);
	sl = 1 + slT + slP;
	if (abs(caoT - caoP) > 1) return false;
	return n->ChieuCao == cao && n->soLuongNut == sl;
}
static bool cayOSHopLe(const CayOS& cay) {
	int cao = 0, sl = 0;
	const SinhVien* truoc = nullptr;
	return kiemTraNutOS(cay.goc, cao, sl, truoc);
}

// Thu hang dem thu cong (O(n)): so nguoi dung truoc x + 1
static int hangThuCong(SinhVien* ds[], int n, const SinhVien* x) {
	int hang = 1;
	for (int i = 0; i < n; i++) {
		if (ds[i] != x && dungTruoc(ds[i], x)) hang++;
	}
	return hang;
}

// ---------------------------------------------------------------------------
// Ham ho tro cho kiem thu lop
// ---------------------------------------------------------------------------
static SinhVien* themMoi(QuanLyLop& lop, const string& mssv, const string& ten, double gk, double ck) {
	SinhVien* sv = new SinhVien;
	khoiTaoSinhVien(*sv, mssv, ten, gk, ck);
	if (!themSVVaoLop(lop, sv)) {
		delete sv;
		return nullptr;
	}
	return sv;
}

static int hangCua(QuanLyLop& lop, const string& mssv) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr) return -1;
	return layThuHangSV(lop.cayXepHang.goc, sv);
}

// ---------------------------------------------------------------------------
// File I/O (xuat/nhap du lieu qua file) - dung API cua do an
// ---------------------------------------------------------------------------
static bool luuLop(const QuanLyLop& lop, const string& fileSV, const string& fileDD) {
	ofstream f1(fileSV.c_str());
	ofstream f2(fileDD.c_str());
	if (!f1 || !f2) return false;
	for (int i = 0; i < lop.dsSinhVien.soLuong; i++) {
		const SinhVien* sv = lop.dsSinhVien.ds[i];
		f1 << sv->mssv << "," << sv->hoTen << "," << sv->diemGK << "," << sv->diemCK << "\n";
	}
	f2 << "sessions," << lop.soBuoi << "\n";
	for (int i = 0; i < lop.dsSinhVien.soLuong; i++) {
		const SinhVien* sv = lop.dsSinhVien.ds[i];
		for (BuoiDiemDanh* p = sv->lichSu.dau; p != nullptr; p = p->next) {
			f2 << sv->mssv << "," << p->buoi << "," << (p->coMat ? 1 : 0) << "\n";
		}
	}
	return true;
}

static bool docLop(QuanLyLop& lop, const string& fileSV, const string& fileDD) {
	ifstream f1(fileSV.c_str());
	ifstream f2(fileDD.c_str());
	if (!f1 || !f2) return false;
	string dong, a, b, c, d;

	int soBuoi = 0;
	if (!getline(f2, dong)) return false;
	{
		stringstream ss(dong);
		getline(ss, a, ',');
		getline(ss, b, ',');
		if (a != "sessions") return false;
		soBuoi = atoi(b.c_str());
	}
	giaiPhongQuanLyLop(lop);
	khoiTaoQuanLyLop(lop, soBuoi);

	while (getline(f1, dong)) {
		if (dong.empty()) continue;
		stringstream ss(dong);
		getline(ss, a, ',');
		getline(ss, b, ',');
		getline(ss, c, ',');
		getline(ss, d, ',');
		themMoi(lop, a, b, atof(c.c_str()), atof(d.c_str()));
	}
	while (getline(f2, dong)) {
		if (dong.empty()) continue;
		stringstream ss(dong);
		getline(ss, a, ',');
		getline(ss, b, ',');
		getline(ss, c, ',');
		diemDanhSVTrongLop(lop, a, atoi(b.c_str()), c == "1");
	}
	return true;
}

// Bao cao hoc vu: lay tung thu hang bang Select(k), khong can sap xep lai
static bool xuatBaoCao(const QuanLyLop& lop, const string& tenFile) {
	ofstream f(tenFile.c_str());
	if (!f) return false;
	f << "Hang,MSSV,HoTen,ChuyenCan(0-10),GiuaKy,CuoiKy,TongKet,XepLoai\n";
	int n = laySoLuongNutOS(lop.cayXepHang.goc);
	for (int k = 1; k <= n; k++) {
		SinhVien* sv = laySinhVienThuK(lop.cayXepHang.goc, k);
		f << k << "," << sv->mssv << "," << sv->hoTen << "," << tinhDiemChuyenCan(*sv) << ","
			<< sv->diemGK << "," << sv->diemCK << "," << sv->tongKet << ","
			<< xepLoaiHocLuc(*sv) << "\n";
	}
	return true;
}

// ===========================================================================
// 1. DANH SACH LIEN KET
// ===========================================================================
static void kiemThuDanhSachLienKet() {
	tieuDe("1. DANH SACH LIEN KET (lich su diem danh)");
	DanhSachLienKet ds;
	ktra(themBuoi(ds, 1, true), "them buoi 1 (co mat)");
	ktra(themBuoi(ds, 2, false), "them buoi 2 (vang)");
	ktra(themBuoi(ds, 3, true), "them buoi 3 (co mat)");
	ktra(!themBuoi(ds, 2, true), "tu choi them trung so buoi");
	ktra(ds.dau != nullptr && ds.dau->buoi == 1 && ds.cuoi != nullptr && ds.cuoi->buoi == 3,
		"giu dung thu tu them (dau = buoi 1, cuoi = buoi 3)");
	ktra(demTongBuoi(ds) == 3 && demSoCoMat(ds) == 2 && soBuoiVang(ds) == 1,
		"dem tong buoi = 3, co mat = 2, vang = 1");
	ktra(gan(tinhPhanTram(ds), 66.6667), "ty le chuyen can = 66.67%");
	ktra(capNhatBuoi(ds, 2, true) && demSoCoMat(ds) == 3, "sua buoi 2 thanh co mat -> co mat = 3");
	ktra(!capNhatBuoi(ds, 9, true), "sua buoi khong ton tai tra ve false");
	xoaTatCa(ds);
	ktra(ds.dau == nullptr && demTongBuoi(ds) == 0 && gan(tinhPhanTram(ds), 0), "xoaTatCa giai phong danh sach");
}

// ===========================================================================
// 2. MANG DONG (danh sach dac)
// ===========================================================================
static void kiemThuMangDong() {
	tieuDe("2. MANG DONG (danh sach dac)");
	MangDong md;
	bool themDu = true;
	for (int i = 0; i < 1000; i++) {
		SinhVien* sv = new SinhVien;
		khoiTaoSinhVien(*sv, "SV" + to_string(10000 + i), "Ten", 5, 5);
		if (!themSinhVien(md, sv)) {
			themDu = false;
			delete sv;
		}
	}
	ktra(themDu && md.soLuong == 1000, "them 1000 sinh vien (tu mo rong khi day)");
	ktra(md.sucChua >= md.soLuong && md.sucChua < 2 * md.soLuong, "suc chua tang theo kieu nhan doi");

	SinhVien* trung = new SinhVien;
	khoiTaoSinhVien(*trung, "SV10005", "Trung", 0, 0);
	ktra(!themSinhVien(md, trung), "tu choi them trung MSSV");
	delete trung;

	ktra(timViTriTheoMSSV(md, "SV10500") == 500, "tim MSSV SV10500 o vi tri 500");
	ktra(timViTriTheoMSSV(md, "KHONG_CO") == -1, "tim MSSV khong ton tai tra ve -1");
	ktra(laySinhVienTai(md, 3) != nullptr && laySinhVienTai(md, 3)->mssv == "SV10003", "laySinhVienTai(3) dung");
	ktra(laySinhVienTai(md, -1) == nullptr && laySinhVienTai(md, 1000) == nullptr, "vi tri sai tra ve nullptr");

	ktra(xoaSinhVienTheoMSSV(md, "SV10010", true) && md.soLuong == 999, "xoa SV10010 -> con 999");
	ktra(timViTriTheoMSSV(md, "SV10010") == -1 && md.ds[10]->mssv == "SV10011", "mang don lai sau khi xoa");
	ktra(!xoaSinhVienTheoMSSV(md, "SV10010", true), "xoa lai MSSV da xoa tra ve false");

	giaiPhongMangDong(md);
	ktra(md.ds == nullptr && md.soLuong == 0 && md.sucChua == 0, "giaiPhongMangDong dua ve trang thai rong");
}

// ===========================================================================
// 3. SINH VIEN (diem danh, tong ket, quy tac xep hang)
// ===========================================================================
static void kiemThuSinhVien() {
	tieuDe("3. SINH VIEN (diem danh, tong ket, xep loai)");
	SinhVien sv;
	khoiTaoSinhVien(sv, "X1", "Nguyen Van X", 8, 9);
	ktra(diemDanhSV(sv, 1, true), "diemDanhSV buoi 1 (them buoi moi)");
	ktra(!diemDanhSV(sv, 1, true), "diemDanhSV buoi 1 lan 2 bi tu choi (trung buoi)");
	ktra(diemDanhSV(sv, 2, false), "diemDanhSV buoi 2 (vang)");
	ktra(suaDiemDanhSV(sv, 2, true), "suaDiemDanhSV buoi 2 -> co mat");
	ktra(sv.soBuoiCoMat == 2, "soBuoiCoMat = 2 sau khi cap nhat thong ke");
	// chuyen can 100% -> 10 diem; tong ket = 10*0.2 + 8*0.3 + 9*0.5 = 8.9
	ktra(gan(tinhDiemChuyenCan(sv), 10.0), "diem chuyen can = 10");
	ktra(gan(sv.tongKet, 8.9), "tong ket = 20% CC + 30% GK + 50% CK = 8.9");
	ktra(xepLoaiHocLuc(sv) == "Gioi", "xep loai 8.9 = Gioi");
	xoaDuLieuSV(sv);

	SinhVien a, b;
	a.mssv = "A1"; a.tongKet = 8.0;
	b.mssv = "A2"; b.tongKet = 7.0;
	ktra(dungTruoc(&a, &b) && !dungTruoc(&b, &a), "dungTruoc: diem cao dung truoc");
	b.tongKet = 8.0;
	ktra(dungTruoc(&a, &b) && !dungTruoc(&b, &a), "dungTruoc: bang diem thi MSSV nho dung truoc");
}

// ===========================================================================
// 4. CAY AVL CO BAN
// ===========================================================================
static void kiemThuCayAVL() {
	tieuDe("4. CAY AVL CO BAN (theo MSSV)");
	const int n = 5000;
	SinhVien* ds = new SinhVien[n];
	NutAVL* goc = nullptr;
	// chen MSSV tang dan: truong hop te nhat cua cay nhi phan thuong (thanh duong thang)
	for (int i = 0; i < n; i++) {
		ds[i].mssv = "SV" + to_string(100000 + i);
		goc = themAVL(goc, &ds[i]);
	}
	int cao = chieuCaoAVL(goc);
	ktra(cayAVLHopLe(goc), "sau 5000 lan chen: dung thu tu, chieu cao luu dung, moi nut lech <= 1");
	ktra(cao <= (int)(1.45 * log2(n + 2.0)), "chieu cao " + to_string(cao) + " <= 1.45*log2(n) (khong bi suy bien)");

	themAVL(goc, &ds[10]);   // chen trung
	SinhVien** tatCa = new SinhVien * [n + 10];
	int dem = 0;
	layTatCaSinhVienAVL(goc, tatCa, dem);
	bool tang = true;
	for (int i = 1; i < dem; i++) if (!(tatCa[i - 1]->mssv < tatCa[i]->mssv)) tang = false;
	ktra(dem == n && tang, "chen trung MSSV bi bo qua; duyet trung thu tu ra MSSV tang dan");
	delete[] tatCa;

	bool timDung = true;
	for (int i = 0; i < n; i += 97) {
		NutAVL* nut = timAVL(goc, ds[i].mssv);
		if (nut == nullptr || nut->sv != &ds[i]) timDung = false;
	}
	ktra(timDung, "timAVL tim thay dung sinh vien");
	ktra(timAVL(goc, "SV_KHONG_CO") == nullptr, "timAVL MSSV khong ton tai tra ve nullptr");

	for (int i = 0; i < n; i += 2) goc = xoaAVL(goc, ds[i].mssv);
	bool xoaDung = (cayAVLHopLe(goc));
	for (int i = 0; i < n; i++) {
		bool coNut = (timAVL(goc, ds[i].mssv) != nullptr);
		if (coNut != (i % 2 == 1)) xoaDung = false;
	}
	ktra(xoaDung, "xoa 2500 nut: cay van can bang, nut con lai tim thay, nut da xoa khong con");
	giaiPhongAVL(goc);
	delete[] ds;
}

// ===========================================================================
// 5. ORDER-STATISTIC TREE: Select(k) va Rank(x)
// ===========================================================================
static void kiemThuCayOS() {
	tieuDe("5. ORDER-STATISTIC TREE (Select / Rank)");
	srand(12345);
	const int n = 3000;
	SinhVien* ds = new SinhVien[n];
	SinhVien** conTro = new SinhVien * [n];
	CayOS cay;
	for (int i = 0; i < n; i++) {
		ds[i].mssv = "SV" + to_string(100000 + i);
		ds[i].tongKet = (rand() % 101) / 10.0;     // nhieu sinh vien trung diem
		conTro[i] = &ds[i];
		themSinhVienOS(cay, &ds[i]);
	}
	ktra(laySoLuongNutOS(cay.goc) == n, "cay co 3000 nut");
	ktra(cayOSHopLe(cay), "cau truc hop le: thu tu xep hang, soLuongNut, chieu cao, can bang");
	ktra(layChieuCaoOS(cay.goc) <= (int)(1.45 * log2(n + 2.0)), "chieu cao cay OS la O(log n)");

	bool rankDung = true, selectDung = true, khuuHai = true;
	for (int i = 0; i < n; i++) {
		int hangCay = layThuHangSV(cay.goc, &ds[i]);
		if (hangCay != hangThuCong(conTro, n, &ds[i])) rankDung = false;
		if (laySinhVienThuK(cay.goc, hangCay) != &ds[i]) selectDung = false;
	}
	for (int k = 1; k <= n; k++) {
		SinhVien* sv = laySinhVienThuK(cay.goc, k);
		if (sv == nullptr || layThuHangSV(cay.goc, sv) != k) khuuHai = false;
	}
	ktra(rankDung, "Rank(x) khop 100% voi cach dem thu cong (ke ca truong hop trung diem)");
	ktra(selectDung, "Select(Rank(x)) = x voi moi sinh vien");
	ktra(khuuHai, "Rank(Select(k)) = k voi moi k = 1..n");
	ktra(laySinhVienThuK(cay.goc, 0) == nullptr && laySinhVienThuK(cay.goc, n + 1) == nullptr,
		"Select ngoai khoang 1..n tra ve nullptr");

	SinhVien la;
	la.mssv = "NGOAI_CAY"; la.tongKet = 5;
	ktra(layThuHangSV(cay.goc, &la) == -1, "Rank cua sinh vien khong co trong cay tra ve -1");

	// Top K khong can sap xep lai
	SinhVien* top[20];
	int daLay = 0;
	layTopKOS(cay.goc, 20, top, daLay);
	bool topDung = (daLay == 20);
	for (int k = 1; k <= 20 && topDung; k++) {
		if (top[k - 1] != laySinhVienThuK(cay.goc, k)) topDung = false;
	}
	ktra(topDung, "Top 20 = Select(1..20), dung thu tu");
	daLay = 0;
	SinhVien* top2[5000];
	layTopKOS(cay.goc, 5000, top2, daLay);
	ktra(daLay == n, "Top K voi K > n chi tra ve n nguoi");

	// Cap nhat dong: xoa -> doi diem -> chen lai, lap lai nhieu lan
	bool capNhatDung = true;
	for (int lan = 0; lan < 2000; lan++) {
		SinhVien* sv = &ds[rand() % n];
		xoaSinhVienOS(cay, sv);
		sv->tongKet = (rand() % 101) / 10.0;
		themSinhVienOS(cay, sv);
		if (laySoLuongNutOS(cay.goc) != n) capNhatDung = false;
	}
	ktra(capNhatDung && cayOSHopLe(cay), "2000 lan doi diem (xoa -> doi -> chen lai): cay van hop le, du 3000 nut");
	bool rank2 = true;
	for (int i = 0; i < n; i += 7) {
		if (layThuHangSV(cay.goc, &ds[i]) != hangThuCong(conTro, n, &ds[i])) rank2 = false;
	}
	ktra(rank2, "sau khi cap nhat: Rank van khop cach dem thu cong");

	for (int i = 0; i < n; i += 3) xoaSinhVienOS(cay, &ds[i]);
	ktra(laySoLuongNutOS(cay.goc) == n - 1000 && cayOSHopLe(cay), "xoa 1000 nut: con 2000, cay van hop le");

	giaiPhongCayOS(cay);
	ktra(cay.goc == nullptr, "giaiPhongCayOS dua cay ve rong");
	delete[] conTro;
	delete[] ds;
}

// ===========================================================================
// 6. QUAN LY LOP: kich ban co ket qua tinh san
// ===========================================================================
static void kiemThuKichBanLop() {
	tieuDe("6. QUAN LY LOP - kich ban co dap an tinh san (lop 4 buoi)");
	QuanLyLop lop;
	khoiTaoQuanLyLop(lop, 4);

	ktra(themMoi(lop, "A", "An", 8, 9) != nullptr, "them SV A (GK 8, CK 9)");
	ktra(themMoi(lop, "B", "Binh", 7, 7) != nullptr, "them SV B (GK 7, CK 7)");
	ktra(themMoi(lop, "C", "Chi", 10, 10) != nullptr, "them SV C (GK 10, CK 10)");
	ktra(themMoi(lop, "A", "Trung", 0, 0) == nullptr, "tu choi them trung MSSV");

	for (int b = 1; b <= 4; b++) diemDanhSVTrongLop(lop, "A", b, true);   // A: 4/4
	diemDanhSVTrongLop(lop, "B", 1, true);
	diemDanhSVTrongLop(lop, "B", 2, true);                                // B: 2/4
	// C: 0/4

	SinhVien* a = timSVTrongLop(lop, "A");
	SinhVien* b = timSVTrongLop(lop, "B");
	SinhVien* c = timSVTrongLop(lop, "C");
	ktra(a != nullptr && b != nullptr && c != nullptr, "tim thay A, B, C theo MSSV");
	ktra(a && gan(a->tongKet, 8.9), "tong ket A = 2.0 + 2.4 + 4.5 = 8.9");
	ktra(b && gan(b->tongKet, 6.6), "tong ket B = 1.0 + 2.1 + 3.5 = 6.6");
	ktra(c && gan(c->tongKet, 8.0), "tong ket C = 0.0 + 3.0 + 5.0 = 8.0 (vang het van hang 2)");
	ktra(hangCua(lop, "A") == 1 && hangCua(lop, "C") == 2 && hangCua(lop, "B") == 3,
		"xep hang: A (8.9) > C (8.0) > B (6.6)");
	ktra(laySinhVienThuK(lop.cayXepHang.goc, 2) == c, "Select(2) = C");
	ktra(a && b && c && xepLoaiHocLuc(*a) == "Gioi" && xepLoaiHocLuc(*c) == "Kha" && xepLoaiHocLuc(*b) == "Trung binh",
		"xep loai: Gioi / Kha / Trung binh");

	ktra(!diemDanhSVTrongLop(lop, "A", 0, true) && !diemDanhSVTrongLop(lop, "A", 5, true),
		"diem danh buoi ngoai khoang 1..4 bi tu choi");
	ktra(!diemDanhSVTrongLop(lop, "KHONG_CO", 1, true) && !capNhatDiemSVTrongLop(lop, "KHONG_CO", 5, 5),
		"thao tac tren MSSV khong ton tai bi tu choi");

	// B nang cuoi ky len 10 -> tong ket 1.0 + 2.1 + 5.0 = 8.1 > 8.0 => B vuot C
	ktra(capNhatDiemSVTrongLop(lop, "B", 7, 10), "nhap lai diem B (CK = 10)");
	ktra(gan(b->tongKet, 8.1) && hangCua(lop, "B") == 2 && hangCua(lop, "C") == 3,
		"thu hang cap nhat ngay, khong sap xep lai: B (8.1) vuot C (8.0)");

	// B di hoc not 2 buoi con lai -> 4/4
	diemDanhSVTrongLop(lop, "B", 3, true);
	diemDanhSVTrongLop(lop, "B", 4, true);
	ktra(gan(b->tongKet, 2.0 + 2.1 + 5.0) && hangCua(lop, "B") == 1 && hangCua(lop, "A") == 2,
		"B co mat du 4/4 -> 9.1, vuot A (8.9) len hang 1");
	// A bi sua diem danh: buoi 4 chuyen thanh vang
	diemDanhSVTrongLop(lop, "A", 4, false);
	ktra(a && a->soBuoiCoMat == 3 && gan(a->tongKet, 7.5 * 0.2 + 2.4 + 4.5),
		"sua diem danh A buoi 4 thanh vang -> chuyen can 7.5, tong ket 8.4");

	// Quy tac phan hoa: bang diem thi MSSV nho dung truoc (chen D2 truoc D1)
	themMoi(lop, "D2", "Dung 2", 5, 5);
	themMoi(lop, "D1", "Dung 1", 5, 5);
	ktra(hangCua(lop, "D1") + 1 == hangCua(lop, "D2"), "bang diem: D1 (MSSV nho) dung ngay truoc D2");

	// Xoa sinh vien
	ktra(xoaSVKhoiLop(lop, "B"), "xoa SV B khoi lop");
	ktra(timSVTrongLop(lop, "B") == nullptr && laySoLuongNutOS(lop.cayXepHang.goc) == 4 && lop.dsSinhVien.soLuong == 4,
		"B bien mat khoi mang + cay; si so con 4");
	ktra(!xoaSVKhoiLop(lop, "B"), "xoa lai B tra ve false");
	ktra(hangCua(lop, "A") == 1 && hangCua(lop, "C") == 2, "thu hang cac SV con lai doi dung sau khi xoa");

	ktra(cayOSHopLe(lop.cayXepHang), "cay xep hang van hop le sau toan bo kich ban");
	giaiPhongQuanLyLop(lop);
	ktra(lop.cayXepHang.goc == nullptr && lop.dsSinhVien.ds == nullptr && lop.soBuoi == 0, "giai phong lop ve trang thai rong");
}

// ===========================================================================
// 7. QUAN LY LOP: kiem thu ngau nhien (nhieu thao tac tron lan)
// ===========================================================================
static void kiemThuNgauNhienLop() {
	tieuDe("7. QUAN LY LOP - 4000 thao tac ngau nhien tron lan");
	srand(2026);
	QuanLyLop lop;
	khoiTaoQuanLyLop(lop, 10);
	for (int i = 0; i < 300; i++) {
		themMoi(lop, "SV" + to_string(2000 + i), "Ten" + to_string(i), rand() % 11, rand() % 11);
	}
	int moi = 300;
	for (int lan = 0; lan < 4000; lan++) {
		int loai = rand() % 40;
		if (lop.dsSinhVien.soLuong == 0) break;
		SinhVien* sv = lop.dsSinhVien.ds[rand() % lop.dsSinhVien.soLuong];
		string mssv = sv->mssv;
		if (loai < 18) {
			capNhatDiemSVTrongLop(lop, mssv, rand() % 11, rand() % 11);
		}
		else if (loai < 37) {
			diemDanhSVTrongLop(lop, mssv, 1 + rand() % 10, rand() % 2 == 0);
		}
		else if (loai < 39) {
			xoaSVKhoiLop(lop, mssv);
		}
		else {
			themMoi(lop, "SV" + to_string(2000 + moi), "Moi", rand() % 11, rand() % 11);
			moi++;
		}
	}
	int n = lop.dsSinhVien.soLuong;
	ktra(laySoLuongNutOS(lop.cayXepHang.goc) == n, "so nut cay xep hang = so phan tu mang dong (" + to_string(n) + ")");
	ktra(cayOSHopLe(lop.cayXepHang), "cay xep hang hop le sau 4000 thao tac");

	bool diemNhatQuan = true, rankDung = true, selectDung = true, timDung = true;
	for (int i = 0; i < n; i++) {
		SinhVien* sv = lop.dsSinhVien.ds[i];
		if (fabs(tinhDiemTongKet(*sv) - sv->tongKet) > 1e-9) diemNhatQuan = false;
		int hang = layThuHangSV(lop.cayXepHang.goc, sv);
		if (hang != hangThuCong(lop.dsSinhVien.ds, n, sv)) rankDung = false;
		if (laySinhVienThuK(lop.cayXepHang.goc, hang) != sv) selectDung = false;
		if (timSVTrongLop(lop, sv->mssv) != sv) timDung = false;
	}
	ktra(diemNhatQuan, "tongKet luu trong SV luon bang diem tinh lai tu du lieu goc");
	ktra(rankDung, "Rank khop cach dem thu cong cho moi SV");
	ktra(selectDung, "Select(Rank(x)) = x cho moi SV");
	ktra(timDung, "timSVTrongLop tim dung moi SV");
	giaiPhongQuanLyLop(lop);
}

// ===========================================================================
// 8. FILE: luu / doc / xuat bao cao
// ===========================================================================
static void kiemThuFile() {
	tieuDe("8. XUAT / NHAP FILE");
	QuanLyLop lop;
	khoiTaoQuanLyLop(lop, 6);
	srand(77);
	for (int i = 0; i < 40; i++) {
		themMoi(lop, "SV" + to_string(3000 + i), "Nguyen Van " + to_string(i), rand() % 11, rand() % 11);
	}
	for (int i = 0; i < 40; i++) {
		for (int b = 1; b <= 6; b++) {
			diemDanhSVTrongLop(lop, "SV" + to_string(3000 + i), b, rand() % 3 != 0);
		}
	}
	const string fSV = "test_students.csv", fDD = "test_attendance.csv";
	ktra(luuLop(lop, fSV, fDD), "luu students.csv + attendance.csv");

	QuanLyLop lop2;
	khoiTaoQuanLyLop(lop2, 0);
	ktra(docLop(lop2, fSV, fDD), "doc lai du lieu vao lop moi");
	bool giongNhau = (lop2.soBuoi == lop.soBuoi) && (lop2.dsSinhVien.soLuong == lop.dsSinhVien.soLuong);
	for (int k = 1; k <= laySoLuongNutOS(lop.cayXepHang.goc) && giongNhau; k++) {
		SinhVien* s1 = laySinhVienThuK(lop.cayXepHang.goc, k);
		SinhVien* s2 = laySinhVienThuK(lop2.cayXepHang.goc, k);
		if (s1 == nullptr || s2 == nullptr || s1->mssv != s2->mssv || s1->hoTen != s2->hoTen ||
			!gan(s1->tongKet, s2->tongKet) || s1->soBuoiCoMat != s2->soBuoiCoMat) giongNhau = false;
	}
	ktra(giongNhau, "lop doc lai giong het lop goc: so buoi, si so, bang xep hang, diem, chuyen can");
	ktra(cayOSHopLe(lop2.cayXepHang), "cay xep hang cua lop doc lai hop le");

	ktra(xuatBaoCao(lop2, "report.csv"), "xuat bao cao hoc vu report.csv");
	ifstream f("report.csv");
	string tieuDeCot, dong1;
	getline(f, tieuDeCot);
	getline(f, dong1);
	SinhVien* nhat = laySinhVienThuK(lop2.cayXepHang.goc, 1);
	ktra(nhat != nullptr && dong1.compare(0, nhat->mssv.size() + 2, "1," + nhat->mssv) == 0,
		"bao cao: dong dau la hang 1 = " + (nhat ? nhat->mssv : string("?")));

	QuanLyLop lop3;
	khoiTaoQuanLyLop(lop3, 0);
	ktra(!docLop(lop3, "khong_ton_tai.csv", "khong_ton_tai2.csv"), "doc file khong ton tai tra ve false");

	giaiPhongQuanLyLop(lop);
	giaiPhongQuanLyLop(lop2);
	giaiPhongQuanLyLop(lop3);
	remove(fSV.c_str());
	remove(fDD.c_str());
}

// ===========================================================================
// 9. PHAN TICH HIEU NANG: OS-Tree O(log n) so voi cach dem O(n) / sap xep O(n log n)
// ===========================================================================
static void phanTichHieuNang() {
	tieuDe("9. BAO CAO PHAN TICH ORDER-STATISTIC TREE (ghi ra analysis.csv)");
	srand(2);
	ofstream f("analysis.csv");
	f << "n,chieuCao,log2n,rank_cayOS_us,rank_duyet_us,select_cayOS_us,select_sapXep_us\n";
	cout << setw(8) << "n" << setw(8) << "cao" << setw(8) << "log2n"
		<< setw(14) << "rank OST" << setw(14) << "rank duyet"
		<< setw(14) << "select OST" << setw(14) << "select sort" << "   (don vi: micro giay)\n";

	int cacN[3] = { 1000, 10000, 100000 };
	double usRankOST_Lon = 0, usRankDuyet_Lon = 0;
	bool chieuCaoLogN = true;
	for (int t = 0; t < 3; t++) {
		int n = cacN[t];
		SinhVien* ds = new SinhVien[n];
		SinhVien** conTro = new SinhVien * [n];
		CayOS cay;
		for (int i = 0; i < n; i++) {
			ds[i].mssv = "SV" + to_string(1000000 + i);
			ds[i].tongKet = (rand() % 1001) / 100.0;
			conTro[i] = &ds[i];
			themSinhVienOS(cay, &ds[i]);
		}
		int cao = layChieuCaoOS(cay.goc);
		if (cao > (int)(1.45 * log2(n + 2.0))) chieuCaoLogN = false;

		long long chong = 0;
		const int Q = 200, Q2 = 3;
		clock_t t0 = clock();
		for (int q = 0; q < Q; q++) chong += layThuHangSV(cay.goc, &ds[rand() % n]);
		clock_t t1 = clock();
		for (int q = 0; q < Q; q++) chong += hangThuCong(conTro, n, &ds[rand() % n]);
		clock_t t2 = clock();
		for (int q = 0; q < Q; q++) chong += laySinhVienThuK(cay.goc, 1 + rand() % n)->mssv.size();
		clock_t t3 = clock();
		for (int q = 0; q < Q2; q++) {
			SinhVien** banSao = new SinhVien * [n];
			for (int i = 0; i < n; i++) banSao[i] = conTro[i];
			sort(banSao, banSao + n, [](const SinhVien* x, const SinhVien* y) { return dungTruoc(x, y); });
			chong += banSao[rand() % n]->mssv.size();
			delete[] banSao;
		}
		clock_t t4 = clock();

		double usRankOST = 1e6 * (t1 - t0) / CLOCKS_PER_SEC / Q;
		double usRankDuyet = 1e6 * (t2 - t1) / CLOCKS_PER_SEC / Q;
		double usSelOST = 1e6 * (t3 - t2) / CLOCKS_PER_SEC / Q;
		double usSelSort = 1e6 * (t4 - t3) / CLOCKS_PER_SEC / Q2;
		f << n << "," << cao << "," << log2(n) << "," << usRankOST << "," << usRankDuyet << ","
			<< usSelOST << "," << usSelSort << "\n";
		cout << setw(8) << n << setw(8) << cao << setw(8) << fixed << setprecision(1) << log2(n)
			<< setw(14) << setprecision(2) << usRankOST << setw(14) << usRankDuyet
			<< setw(14) << usSelOST << setw(14) << usSelSort << (chong == -1 ? "!" : "") << endl;
		if (t == 2) {
			usRankOST_Lon = usRankOST;
			usRankDuyet_Lon = usRankDuyet;
		}
		giaiPhongCayOS(cay);
		delete[] conTro;
		delete[] ds;
	}
	ktra(chieuCaoLogN, "chieu cao cay OS <= 1.45*log2(n) voi n = 1000, 10000, 100000");
	ktra(usRankOST_Lon * 20 < usRankDuyet_Lon, "n = 100000: Rank bang cay OS nhanh hon dem thu cong > 20 lan");
	cout << "  (da ghi analysis.csv - dung de ve bieu do cho bao cao)" << endl;
}

// ===========================================================================
int main() {
	cout << "################################################################\n";
	cout << "#  KIEM THU DO AN DA-030: DIEM DANH & XEP HANG (AVL + OS-TREE) #\n";
	cout << "################################################################\n";

	kiemThuDanhSachLienKet();
	kiemThuMangDong();
	kiemThuSinhVien();
	kiemThuCayAVL();
	kiemThuCayOS();
	kiemThuKichBanLop();
	kiemThuNgauNhienLop();
	kiemThuFile();
	phanTichHieuNang();

	cout << "\n################################################################\n";
	cout << "TONG KET: " << soDat << "/" << tongKiemThu << " kiem thu dat\n";
	if (soDat == tongKiemThu) {
		cout << "=> DO AN DAT YEU CAU (cac muc [FAIL] se hien o tren neu co loi)\n";
	}
	else {
		cout << "=> CON " << (tongKiemThu - soDat) << " KIEM THU CHUA DAT - xem cac dong [FAIL] o tren\n";
	}
	cout << "################################################################\n";

#ifdef _MSC_VER
	_CrtDumpMemoryLeaks();     // neu co ro ri bo nho se hien trong cua so Output
#endif
	return (soDat == tongKiemThu) ? 0 : 1;
}
