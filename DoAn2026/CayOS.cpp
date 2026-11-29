#include"CayOS.h"

// Lay chieu cao cua nut trong cay OS (nut rong tra ve 0)
int layChieuCaoOS(const NutOS* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->ChieuCao;
}

// Lay tong so nut trong cay con (nut rong tra ve 0)
int laySoLuongNutOS(const NutOS* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->soLuongNut;
}

// Cap nhat lai chieu cao va tong so nut cho nut hien tai
void capNhatNutOS(NutOS* nut) {
	if (nut == nullptr) {
		return;
	}
	int caoTrai = layChieuCaoOS(nut->trai);
	int caoPhai = layChieuCaoOS(nut->phai);
	nut->ChieuCao = 1 + (caoTrai > caoPhai ? caoTrai : caoPhai);
	nut->soLuongNut = 1 + laySoLuongNutOS(nut->trai) + laySoLuongNutOS(nut->phai);
}

// Tinh he so can bang de kiem tra lech trai/phai
int canBangOS(const NutOS* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return layChieuCaoOS(nut->trai) - layChieuCaoOS(nut->phai);
}

// Xoay phai can bang nut va cap nhat lai chieu cao, so luong nut
NutOS* xoayPhaiOS(NutOS* nut) {
	NutOS* traiCuaNut = nut->trai;
	nut->trai = traiCuaNut->phai;
	traiCuaNut->phai = nut;

	capNhatNutOS(nut);
	capNhatNutOS(traiCuaNut);
	return traiCuaNut;
}

// Xoay trai can bang nut va cap nhat lai chieu cao, so luong nut
NutOS* xoayTraiOS(NutOS* nut) {
	NutOS* phaiCuaNut = nut->phai;
	nut->phai = phaiCuaNut->trai;
	phaiCuaNut->trai = nut;

	capNhatNutOS(nut);
	capNhatNutOS(phaiCuaNut);
	return phaiCuaNut;
}

// Cap nhat nut roi xoay neu lech (LL, RR, LR, RL) - dung chung cho them va xoa
NutOS* canBangLaiOS(NutOS* goc) {
	capNhatNutOS(goc);
	int canBang = canBangOS(goc);

	if (canBang > 1 && canBangOS(goc->trai) >= 0) {
		return xoayPhaiOS(goc);
	}
	if (canBang > 1 && canBangOS(goc->trai) < 0) {
		goc->trai = xoayTraiOS(goc->trai);
		return xoayPhaiOS(goc);
	}
	if (canBang < -1 && canBangOS(goc->phai) <= 0) {
		return xoayTraiOS(goc);
	}
	if (canBang < -1 && canBangOS(goc->phai) > 0) {
		goc->phai = xoayPhaiOS(goc->phai);
		return xoayTraiOS(goc);
	}
	return goc;
}

// Chen sinh vien vao cay OS theo thu tu xep hang (dungTruoc) va tu dong can bang
NutOS* themNutOS(NutOS* goc, SinhVien* sv, bool& daThem) {
	if (goc == nullptr) {
		NutOS* nutMoi = new NutOS;
		nutMoi->sv = sv;
		daThem = true;
		return nutMoi;
	}
	if (goc->sv == sv) {          // da co sinh vien nay trong cay
		daThem = false;
		return goc;
	}
	if (dungTruoc(sv, goc->sv)) {
		goc->trai = themNutOS(goc->trai, sv, daThem);
	}
	else {
		goc->phai = themNutOS(goc->phai, sv, daThem);
	}
	if (!daThem) {
		return goc;
	}
	return canBangLaiOS(goc);
}

// Them sinh vien vao cay OS thong qua struct CayOS
void themSinhVienOS(CayOS& cay, SinhVien* sv) {
	if (sv == nullptr) {
		return;
	}
	bool daThem = false;
	cay.goc = themNutOS(cay.goc, sv, daThem);
}

// Tim nut co thu hang tot nhat (nam ngoai cung ben trai) trong cay con
NutOS* timNutNhoNhatOS(NutOS* goc) {
	NutOS* hienTai = goc;
	while (hienTai != nullptr && hienTai->trai != nullptr) {
		hienTai = hienTai->trai;
	}
	return hienTai;
}

// Xoa nut chua sinh vien sv. LUU Y: phai xoa TRUOC khi doi diem cua sv
NutOS* xoaNutOS(NutOS* goc, SinhVien* sv, bool& daXoa) {
	if (goc == nullptr) {
		daXoa = false;
		return nullptr;
	}
	if (goc->sv == sv) {
		daXoa = true;
		if (goc->trai == nullptr || goc->phai == nullptr) {
			NutOS* con = (goc->trai != nullptr) ? goc->trai : goc->phai;
			delete goc;
			return con;
		}
		else {
			NutOS* keTiep = timNutNhoNhatOS(goc->phai);
			goc->sv = keTiep->sv;
			bool xoaPhu = false;
			goc->phai = xoaNutOS(goc->phai, keTiep->sv, xoaPhu);
		}
	}
	else if (dungTruoc(sv, goc->sv)) {
		goc->trai = xoaNutOS(goc->trai, sv, daXoa);
	}
	else {
		goc->phai = xoaNutOS(goc->phai, sv, daXoa);
	}
	return canBangLaiOS(goc);
}

// Xoa sinh vien khoi cay OS
void xoaSinhVienOS(CayOS& cay, SinhVien* sv) {
	bool daXoa = false;
	cay.goc = xoaNutOS(cay.goc, sv, daXoa);
}

// SELECT(k): lay sinh vien dung thu k (tinh tu 1 = gioi nhat). O(log n)
SinhVien* laySinhVienThuK(const NutOS* goc, int viTriThuK) {
	if (goc == nullptr || viTriThuK <= 0 || viTriThuK > goc->soLuongNut) {
		return nullptr;
	}
	int soNutTrai = laySoLuongNutOS(goc->trai);
	if (viTriThuK <= soNutTrai) {
		return laySinhVienThuK(goc->trai, viTriThuK);
	}
	if (viTriThuK == soNutTrai + 1) {
		return goc->sv;
	}
	return laySinhVienThuK(goc->phai, viTriThuK - soNutTrai - 1);
}

// RANK(x): thu hang (tu 1) cua sinh vien sv, khong co trong cay tra ve -1. O(log n)
int layThuHangSV(const NutOS* goc, const SinhVien* sv) {
	int hang = 0;
	const NutOS* n = goc;
	while (n != nullptr) {
		if (n->sv == sv) {
			return hang + laySoLuongNutOS(n->trai) + 1;
		}
		if (dungTruoc(sv, n->sv)) {
			n = n->trai;
		}
		else {
			hang = hang + laySoLuongNutOS(n->trai) + 1;
			n = n->phai;
		}
	}
	return -1;
}

// Lay K sinh vien dung dau: duyet trung thu tu, dung khi du K nguoi
void layTopKOS(const NutOS* goc, int K, SinhVien* ketQua[], int& daLay) {
	if (goc == nullptr || daLay >= K) {
		return;
	}
	layTopKOS(goc->trai, K, ketQua, daLay);
	if (daLay < K) {
		ketQua[daLay] = goc->sv;
		daLay++;
	}
	layTopKOS(goc->phai, K, ketQua, daLay);
}

// Duyet trung thu tu de in danh sach sinh vien tu cay OS
void duyetTrungThuTuOS(const NutOS* goc) {
	if (goc == nullptr) {
		return;
	}
	duyetTrungThuTuOS(goc->trai);
	if (goc->sv != nullptr) {
		cout << goc->sv->mssv << " - " << goc->sv->hoTen
			<< " | Tong ket: " << goc->sv->tongKet << endl;
	}
	duyetTrungThuTuOS(goc->phai);
}

// Giai phong de quy cac nut cua cay OS (khong delete con tro sv o day de tranh trung lap)
void giaiPhongNutOS(NutOS* nut) {
	if (nut == nullptr) {
		return;
	}
	giaiPhongNutOS(nut->trai);
	giaiPhongNutOS(nut->phai);
	delete nut;
}

// Giai phong toan bo cay OS
void giaiPhongCayOS(CayOS& cay) {
	giaiPhongNutOS(cay.goc);
	cay.goc = nullptr;
}
