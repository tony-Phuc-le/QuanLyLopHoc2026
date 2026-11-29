#include"CayAVL.h"

// Cap phat va khoi tao 1 nut AVL moi chua con tro sinh vien
NutAVL* taoNutAVL(SinhVien* sv) {
	NutAVL* nut = new NutAVL;
	nut->sv = sv;
	nut->trai = nullptr;
	nut->phai = nullptr;
	nut->chieuCao = 1;
	return nut;
}

// Lay chieu cao cua nut (nut rong tra ve 0)
int chieuCaoAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->chieuCao;
}

// Tinh he so can bang: chieu cao nhanh trai tru chieu cao nhanh phai
int canBangAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return chieuCaoAVL(nut->trai) - chieuCaoAVL(nut->phai);
}

// Cap nhat lai chieu cao cho nut sau khi doi lien ket con
void capNhatChieuCaoNut(NutAVL* nut) {
	if (nut == nullptr) {
		return;
	}
	int trai = chieuCaoAVL(nut->trai);
	int phai = chieuCaoAVL(nut->phai);
	nut->chieuCao = 1 + (trai > phai ? trai : phai);
}

// Xoay phai can bang nut khi lech trai
NutAVL* xoayPhaiAVL(NutAVL* nut) {
	NutAVL* traiCuaNut = nut->trai;
	nut->trai = traiCuaNut->phai;
	traiCuaNut->phai = nut;

	capNhatChieuCaoNut(nut);
	capNhatChieuCaoNut(traiCuaNut);
	return traiCuaNut;
}

// Xoay trai can bang nut khi lech phai
NutAVL* xoayTraiAVL(NutAVL* nut) {
	NutAVL* phaiCuaNut = nut->phai;
	nut->phai = phaiCuaNut->trai;
	phaiCuaNut->trai = nut;

	capNhatChieuCaoNut(nut);
	capNhatChieuCaoNut(phaiCuaNut);
	return phaiCuaNut;
}

// Chen sinh vien theo mssv va tu dong xoay can bang (LL, RR, LR, RL)
NutAVL* themAVL(NutAVL* goc, SinhVien* sv) {
	if (sv == nullptr) {
		return goc;
	}
	if (goc == nullptr) {
		return taoNutAVL(sv);
	}
	if (sv->mssv < goc->sv->mssv) {
		goc->trai = themAVL(goc->trai, sv);
	}
	else if (sv->mssv > goc->sv->mssv) {
		goc->phai = themAVL(goc->phai, sv);
	}
	else {
		return goc;
	}

	capNhatChieuCaoNut(goc);
	int canBang = canBangAVL(goc);

	if (canBang > 1 && sv->mssv < goc->trai->sv->mssv) {
		return xoayPhaiAVL(goc);
	}
	if (canBang < -1 && sv->mssv > goc->phai->sv->mssv) {
		return xoayTraiAVL(goc);
	}
	if (canBang > 1 && sv->mssv > goc->trai->sv->mssv) {
		goc->trai = xoayTraiAVL(goc->trai);
		return xoayPhaiAVL(goc);
	}
	if (canBang < -1 && sv->mssv < goc->phai->sv->mssv) {
		goc->phai = xoayPhaiAVL(goc->phai);
		return xoayTraiAVL(goc);
	}
	return goc;
}

// Tim nut co gia tri mssv nho nhat trong cay con
NutAVL* timNutNhoNhat(NutAVL* goc) {
	NutAVL* hienTai = goc;
	while (hienTai != nullptr && hienTai->trai != nullptr) {
		hienTai = hienTai->trai;
	}
	return hienTai;
}

// Xoa nut theo mssv va can bang lai cay AVL
NutAVL* xoaAVL(NutAVL* goc, const string& mssv) {
	if (goc == nullptr) {
		return nullptr;
	}
	if (mssv < goc->sv->mssv) {
		goc->trai = xoaAVL(goc->trai, mssv);
	}
	else if (mssv > goc->sv->mssv) {
		goc->phai = xoaAVL(goc->phai, mssv);
	}
	else {
		if (goc->trai == nullptr || goc->phai == nullptr) {
			NutAVL* con = (goc->trai != nullptr) ? goc->trai : goc->phai;
			delete goc;
			return con;
		}
		else {
			NutAVL* ketTiep = timNutNhoNhat(goc->phai);
			goc->sv = ketTiep->sv;
			goc->phai = xoaAVL(goc->phai, ketTiep->sv->mssv);
		}
	}

	capNhatChieuCaoNut(goc);
	int canBang = canBangAVL(goc);

	if (canBang > 1 && canBangAVL(goc->trai) >= 0) {
		return xoayPhaiAVL(goc);
	}
	if (canBang > 1 && canBangAVL(goc->trai) < 0) {
		goc->trai = xoayTraiAVL(goc->trai);
		return xoayPhaiAVL(goc);
	}
	if (canBang < -1 && canBangAVL(goc->phai) <= 0) {
		return xoayTraiAVL(goc);
	}
	if (canBang < -1 && canBangAVL(goc->phai) > 0) {
		goc->phai = xoayPhaiAVL(goc->phai);
		return xoayTraiAVL(goc);
	}
	return goc;
}

// Tim nut chua sinh vien theo mssv
NutAVL* timAVL(const NutAVL* goc, const string& mssv) {
	if (goc == nullptr) {
		return nullptr;
	}
	if (mssv == goc->sv->mssv) {
		return const_cast<NutAVL*>(goc);
	}
	if (mssv < goc->sv->mssv) {
		return timAVL(goc->trai, mssv);
	}
	return timAVL(goc->phai, mssv);
}

// Duyet trung thu tu de in danh sach sinh vien tang dan theo mssv
void inThuTuAVL(const NutAVL* goc) {
	if (goc == nullptr) {
		return;
	}
	inThuTuAVL(goc->trai);
	if (goc->sv != nullptr) {
		cout << goc->sv->mssv << " - " << goc->sv->hoTen
			<< " | Tong ket: " << goc->sv->tongKet << endl;
	}
	inThuTuAVL(goc->phai);
}

// Giai phong toan bo cac nut cua cay AVL
void giaiPhongAVL(NutAVL* goc) {
	if (goc == nullptr) {
		return;
	}
	giaiPhongAVL(goc->trai);
	giaiPhongAVL(goc->phai);
	delete goc;
}

// Gom tat ca con tro sinh vien tu cay AVL vao mang ds theo thu tu mssv tang dan
void layTatCaSinhVienAVL(const NutAVL* goc, SinhVien* ds[], int& soLuong) {
	if (goc == nullptr) {
		return;
	}
	layTatCaSinhVienAVL(goc->trai, ds, soLuong);
	ds[soLuong] = goc->sv;
	soLuong++;
	layTatCaSinhVienAVL(goc->phai, ds, soLuong);
}

