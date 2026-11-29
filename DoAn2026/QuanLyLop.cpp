#include "QuanLyLop.h"

void khoiTaoQuanLyLop(QuanLyLop& lop, int soBuoi) {
	lop.dsSinhVien.ds = nullptr;
	lop.dsSinhVien.soLuong = 0;
	lop.dsSinhVien.sucChua = 0;
	lop.gocAVL = nullptr;
	lop.cayXepHang.goc = nullptr;
	lop.soBuoi = (soBuoi < 0) ? 0 : soBuoi;
}

// Them sinh vien: moi buoi hoc cua lop mac dinh la VANG, roi moi dua vao cay
bool themSVVaoLop(QuanLyLop& lop, SinhVien* sv) {
	if (sv == nullptr) {
		return false;
	}
	if (timAVL(lop.gocAVL, sv->mssv) != nullptr) {   // trung MSSV (kiem tra bang AVL, O(log n))
		return false;
	}
	if (!themSinhVien(lop.dsSinhVien, sv)) {
		return false;
	}
	lop.gocAVL = themAVL(lop.gocAVL, sv);
	for (int b = 1; b <= lop.soBuoi; b++) {
		themBuoi(sv->lichSu, b, false);   // buoi da co thi bo qua
	}
	capNhatThongKeSV(*sv);
	themSinhVienOS(lop.cayXepHang, sv);
	return true;
}

bool xoaSVKhoiLop(QuanLyLop& lop, const string& mssv) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr) {
		return false;
	}
	xoaSinhVienOS(lop.cayXepHang, sv);     // 1. xoa khoi cay xep hang
	lop.gocAVL = xoaAVL(lop.gocAVL, mssv); // 2. xoa khoi cay AVL
	return xoaSinhVienTheoMSSV(lop.dsSinhVien, mssv, true);   // 3. xoa khoi mang + delete sv
}

SinhVien* timSVTrongLop(const QuanLyLop& lop, const string& mssv) {
	NutAVL* nut = timAVL(lop.gocAVL, mssv);   // tim bang AVL, O(log n)
	if (nut == nullptr) {
		return nullptr;
	}
	return nut->sv;
}

// Diem danh: xoa khoi cay -> sua buoi -> them lai vao cay
bool diemDanhSVTrongLop(QuanLyLop& lop, const string& mssv, int buoi, bool coMat) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr || buoi < 1 || buoi > lop.soBuoi) {
		return false;
	}
	xoaSinhVienOS(lop.cayXepHang, sv);
	bool ketQua = suaDiemDanhSV(*sv, buoi, coMat);   // ben trong da cap nhat thong ke
	themSinhVienOS(lop.cayXepHang, sv);
	return ketQua;
}

bool capNhatDiemSVTrongLop(QuanLyLop& lop, const string& mssv, double diemGK, double diemCK) {
	SinhVien* sv = timSVTrongLop(lop, mssv);
	if (sv == nullptr) {
		return false;
	}
	xoaSinhVienOS(lop.cayXepHang, sv);
	sv->diemGK = diemGK;
	sv->diemCK = diemCK;
	capNhatThongKeSV(*sv);
	themSinhVienOS(lop.cayXepHang, sv);
	return true;
}

void sapXepXepHangLop(QuanLyLop& lop) {
	for (int i = 0; i < lop.dsSinhVien.soLuong - 1; i++) {
		for (int j = i + 1; j < lop.dsSinhVien.soLuong; j++) {
			SinhVien* svI = lop.dsSinhVien.ds[i];
			SinhVien* svJ = lop.dsSinhVien.ds[j];
			if (svI != nullptr && svJ != nullptr && dungTruoc(svJ, svI)) {
				lop.dsSinhVien.ds[i] = svJ;
				lop.dsSinhVien.ds[j] = svI;
			}
		}
	}
}

void inDanhSachLop(const QuanLyLop& lop) {
	cout << "=== DANH SACH LOP (Tong so buoi: " << lop.soBuoi << ", Si so: " << lop.dsSinhVien.soLuong << ") ===\n";
	if (lop.dsSinhVien.soLuong == 0) {
		cout << "Chua co sinh vien nao.\n";
		return;
	}
	for (int i = 0; i < lop.dsSinhVien.soLuong; i++) {
		SinhVien* sv = lop.dsSinhVien.ds[i];
		if (sv != nullptr) {
			cout << (i + 1) << ". " << sv->mssv << " | " << sv->hoTen
				<< " | GK: " << sv->diemGK << " | CK: " << sv->diemCK
				<< " | Co mat: " << sv->soBuoiCoMat << "/" << lop.soBuoi
				<< " | Tong ket: " << sv->tongKet << "\n";
		}
	}
}

void inCayXepHangLop(const QuanLyLop& lop) {
	cout << "=== DUYET CAY XEP HANG (CayOS) ===\n";
	duyetTrungThuTuOS(lop.cayXepHang.goc);
}

void giaiPhongQuanLyLop(QuanLyLop& lop) {
	giaiPhongCayOS(lop.cayXepHang);
	giaiPhongAVL(lop.gocAVL);
	lop.gocAVL = nullptr;
	giaiPhongMangDong(lop.dsSinhVien);
	lop.soBuoi = 0;
}
