#include"DanhSachLienKet.h"

//kiem tra buoi nay da co trong ds chua
bool daCoBuoi(const DanhSachLienKet& ds, int buoi) {
	BuoiDiemDanh* p = ds.dau;
	while (p != nullptr) {
		if (p->buoi == buoi) {
			return true;
		}
		p = p->next;
	}
	return false;
}

//them 1 buoi vao cuoi danh sach
bool themBuoi(DanhSachLienKet& ds, int buoi, bool coMat) {
	if (daCoBuoi(ds, buoi)) {
		return false;
	}
	BuoiDiemDanh* nodeMoi = new BuoiDiemDanh;
	nodeMoi->buoi = buoi;
	nodeMoi->coMat = coMat;
	nodeMoi->next = nullptr;
	if (ds.dau == nullptr) {
		ds.dau = ds.cuoi = nodeMoi;
	}
	else {
		ds.cuoi->next = nodeMoi;
		ds.cuoi = nodeMoi;
	}
	return true;
}

// cap nhat trang thai vang / co mat cua 1 buoi
bool capNhatBuoi(DanhSachLienKet& ds, int buoi, bool coMatMoi) {
	BuoiDiemDanh* p = ds.dau;
	while (p != nullptr) {
		if (p->buoi == buoi) {
			p->coMat = coMatMoi;
			return true;
		}
		p = p->next;
	}
	return false;
}

//dem tong so buoi va so buoi co mat /vang bang cach duyet ds
int demTongBuoi(const DanhSachLienKet& ds) {
	int dem = 0;
	for (BuoiDiemDanh* p = ds.dau; p != nullptr; p = p->next) {
		dem++;
	}
	return dem;
}

int demSoCoMat(const DanhSachLienKet& ds) {
	int dem = 0;
	for (BuoiDiemDanh* p = ds.dau; p != nullptr; p = p->next) {
		if (p->coMat) {
			dem++;
		}
	}
	return dem;
}

int soBuoiVang(const DanhSachLienKet& ds) {
	return demTongBuoi(ds) - demSoCoMat(ds);
}

// tinh pham tram so buoi sv co mat
double tinhPhanTram(const DanhSachLienKet& ds) {
	int tong = demTongBuoi(ds);
	if (tong == 0) {
		return 0.0;
	}
	return (double)demSoCoMat(ds) * 100.0 / tong;
}

void xoaTatCa(DanhSachLienKet& ds) {
	BuoiDiemDanh* p = ds.dau;
	while (p != nullptr) {
		BuoiDiemDanh* tam = p;
		p = p->next;
		delete tam;
	}
	ds.dau = nullptr;
	ds.cuoi = nullptr;

}
