#include"MangDong.h"

// Lay con tro sinh vien tai vi tri hop le, sai vi tri tra ve nullptr
SinhVien* laySinhVienTai(const MangDong& md, int viTri) {
	if (viTri < 0 || viTri >= md.soLuong) {
		return nullptr;
	}
	return md.ds[viTri];
}

// Mo rong suc chua mang dong khi can luu them sinh vien
void moRongMangDong(MangDong& md, int sucChuaMoi) {
	if (sucChuaMoi <= md.sucChua) {
		return;
	}
	SinhVien** mangMoi = new SinhVien * [sucChuaMoi];
	for (int i = 0; i < md.soLuong; i++) {
		mangMoi[i] = md.ds[i];
	}
	for (int i = md.soLuong; i < sucChuaMoi; i++) {
		mangMoi[i] = nullptr;
	}
	delete[] md.ds;
	md.ds = mangMoi;
	md.sucChua = sucChuaMoi;
}

// Them 1 con tro sinh vien vao cuoi mang (khong cho trung mssv, day thi tu mo rong)
bool themSinhVien(MangDong& md, SinhVien* sv) {
	if (sv == nullptr) {
		return false;
	}
	if (timViTriTheoMSSV(md, sv->mssv) != -1) {
		return false;
	}
	if (md.soLuong == md.sucChua) {
		int sucChuaTiep = (md.sucChua == 0) ? 4 : md.sucChua * 2;
		moRongMangDong(md, sucChuaTiep);
	}
	md.ds[md.soLuong] = sv;
	md.soLuong++;
	return true;
}

// Tim chi so sinh vien theo mssv, tra ve -1 neu khong tim thay
int timViTriTheoMSSV(const MangDong& md, const string& mssv) {
	for (int i = 0; i < md.soLuong; i++) {
		if (md.ds[i] != nullptr && md.ds[i]->mssv == mssv) {
			return i;
		}
	}
	return -1;
}

// Xoa sinh vien theo mssv, don mang va tuy chon giai phong vung nho
bool xoaSinhVienTheoMSSV(MangDong& md, const string& mssv, bool giaiPhongVungNho) {
	int viTri = timViTriTheoMSSV(md, mssv);
	if (viTri == -1) {
		return false;
	}
	if (giaiPhongVungNho && md.ds[viTri] != nullptr) {
		xoaDuLieuSV(*md.ds[viTri]);
		delete md.ds[viTri];
	}
	for (int i = viTri; i < md.soLuong - 1; i++) {
		md.ds[i] = md.ds[i + 1];
	}
	md.ds[md.soLuong - 1] = nullptr;
	md.soLuong--;
	return true;
}

// Giai phong toan bo vung nho cua tung sinh vien va mang dong
void giaiPhongMangDong(MangDong& md) {
	for (int i = 0; i < md.soLuong; i++) {
		if (md.ds[i] != nullptr) {
			xoaDuLieuSV(*md.ds[i]);
			delete md.ds[i];
			md.ds[i] = nullptr;
		}
	}
	delete[] md.ds;
	md.ds = nullptr;
	md.soLuong = 0;
	md.sucChua = 0;
}